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
    int fd=zsock_socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    if (fd<0) { server_error=errno; k_sem_give(&ready); return; }
    struct sockaddr_in addr=address();
    if (zsock_bind(fd,(struct sockaddr *)&addr,sizeof(addr))) {
        server_error=errno; zsock_close(fd); k_sem_give(&ready); return;
    }
    k_sem_give(&ready);
    uint8_t buf[32]; struct sockaddr_in peer; socklen_t len=sizeof(peer);
    int n=zsock_recvfrom(fd,buf,sizeof(buf),0,(struct sockaddr *)&peer,&len);
    if (n>=0) {
        int sent=zsock_sendto(fd,buf,n,0,(struct sockaddr *)&peer,len);
        if (sent!=n) { server_error=EIO; }
    } else { server_error=errno; }
    zsock_close(fd); k_sem_give(&server_done);
}
K_THREAD_DEFINE(server_id,2048,server,NULL,NULL,NULL,5,0,0);
int main(void)
{
    if (k_sem_take(&ready,K_SECONDS(2)) || server_error) { printk("server unavailable=%d\n",server_error); return -1; }
    int fd=zsock_socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    if (fd<0) { return -errno; }
    struct timeval timeout={.tv_sec=2};
    zsock_setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));
    struct sockaddr_in addr=address();
    const char payload[]="TechDhaba";
    int sent=zsock_sendto(fd,payload,sizeof(payload),0,(struct sockaddr *)&addr,sizeof(addr));
    char buf[32]={0}; int n=zsock_recvfrom(fd,buf,sizeof(buf),0,NULL,NULL);
    bool match=n==sizeof(payload) && !memcmp(buf,payload,sizeof(payload));
    printk("UDP sent=%d received=%d match=%d\n",sent,n,match);
    zsock_close(fd); k_sem_take(&server_done,K_SECONDS(2));
    return match && !server_error ? 0 : -1;
}
