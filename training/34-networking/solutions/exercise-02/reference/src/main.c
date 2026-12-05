/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/net/socket.h>
#include <string.h>
#include <errno.h>
K_SEM_DEFINE(ready,0,1);
K_SEM_DEFINE(server_done,0,1);
static int server_error;
static struct sockaddr_in address(void)
{
    struct sockaddr_in a={.sin_family=AF_INET,.sin_port=htons(4242)};
    zsock_inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
    return a;
}
static void server(void *a,void *b,void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    int fd=zsock_socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    if (fd<0) { server_error=errno; k_sem_give(&ready); return; }
    struct sockaddr_in addr=address();
    if (zsock_bind(fd,(struct sockaddr *)&addr,sizeof(addr))) {
        server_error=errno; zsock_close(fd); k_sem_give(&ready); return;
    }
    if (zsock_listen(fd,1)) { server_error=errno; zsock_close(fd); k_sem_give(&ready); return; }
    k_sem_give(&ready);
    int peer=zsock_accept(fd,NULL,NULL);
    uint8_t buf[32];
    if (peer<0) { server_error=errno; }
    else {
        int n=zsock_recv(peer,buf,sizeof(buf),0);
        /* Echo each received range. TCP write and read boundaries need not match. */
        while (n>0) {
            int offset=0;
            while (offset<n) {
                int sent=zsock_send(peer,buf+offset,n-offset,0);
                if (sent<=0) { server_error=EIO; break; }
                offset+=sent;
            }
            if (server_error) { break; }
            n=zsock_recv(peer,buf,sizeof(buf),0);
        }
        if (n<0) { server_error=errno; }
        zsock_close(peer);
    }
    zsock_close(fd); k_sem_give(&server_done);
}
K_THREAD_DEFINE(server_id,2048,server,NULL,NULL,NULL,5,0,0);
int main(void)
{
    if (k_sem_take(&ready,K_SECONDS(2)) || server_error) { printk("server unavailable=%d\n",server_error); return -1; }
    int fd=zsock_socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    if (fd<0) { return -errno; }
    struct timeval timeout={.tv_sec=2};
    zsock_setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));
    struct sockaddr_in addr=address();
    const char payload[]="TechDhaba TCP payload longer than thirty-two bytes to require multiple server reads";
    if (zsock_connect(fd,(struct sockaddr *)&addr,sizeof(addr))) { zsock_close(fd); return -errno; }
    size_t sent=0,got=0;
    while (sent<sizeof(payload)) {
        int n=zsock_send(fd,payload+sent,sizeof(payload)-sent,0);
        if (n<=0) { zsock_close(fd); return -EIO; }
        sent+=(size_t)n;
    }
    char buf[sizeof(payload)];
    while (got<sizeof(buf)) {
        int n=zsock_recv(fd,buf+got,sizeof(buf)-got,0);
        if (n<=0) { zsock_close(fd); return -EIO; }
        got+=(size_t)n;
    }
    bool match=!memcmp(buf,payload,sizeof(payload));
    printk("TCP sent=%u received=%u match=%d\n",(unsigned)sent,(unsigned)got,match);
    zsock_close(fd);
    k_sem_take(&server_done,K_SECONDS(2));
    return match && !server_error ? 0 : -1;
}
