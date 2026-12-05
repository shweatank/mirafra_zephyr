"""Small complete teaching applications, pinned to Zephyr v4.2.0 APIs."""
from pathlib import Path
import shutil

BASE_CONF = 'CONFIG_PRINTK=y\nCONFIG_MAIN_STACK_SIZE=2048\nCONFIG_ASSERT=y\n'
BASE_CMAKE = '''# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_topic_lab)
target_sources(app PRIVATE src/main.c)
'''
def write(root, name, data):
    p = Path(root) / name
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(data.strip()+'\n')

def create(root, kind, repo):
    root = Path(root)
    write(root, 'CMakeLists.txt', BASE_CMAKE)
    write(root, 'prj.conf', BASE_CONF)
    includes = '#include <zephyr/kernel.h>\n#include <zephyr/sys/printk.h>\n'
    source = ''
    if kind.startswith('cmake'):
        write(root, 'CMakeLists.txt', BASE_CMAKE + '''
add_library(td_policy STATIC src/td_policy.c)
target_include_directories(td_policy PUBLIC include)
target_include_directories(td_policy PRIVATE internal)
target_link_libraries(td_policy PRIVATE zephyr_interface)
target_link_libraries(app PRIVATE td_policy)
''')
        write(root,'include/td_policy.h','#pragma once\nint td_alarm(int milli_c);')
        write(root,'internal/td_limits.h','#pragma once\n#define TD_LIMIT 30000')
        write(root,'src/td_policy.c','#include "td_policy.h"\n#include "td_limits.h"\nint td_alarm(int milli_c) { return milli_c >= TD_LIMIT; }')
        source=includes+'#include "td_policy.h"\nint main(void) { printk("alarm=%d\\n", td_alarm(31000)); return 0; }'
        if kind.endswith('practical'):
            write(root,'CMakeLists.txt',(root/'CMakeLists.txt').read_text()+'''
add_library(td_units INTERFACE)
target_include_directories(td_units INTERFACE helpers)
target_link_libraries(app PRIVATE td_units)
''')
            write(root,'helpers/td_units.h','#pragma once\nstatic inline int td_c_to_milli(int c) { return c * 1000; }')
            source=includes+'#include "td_policy.h"\n#include "td_units.h"\nint main(void) { int value=td_c_to_milli(31); printk("milli_c=%d alarm=%d\\n", value, td_alarm(value)); return 0; }'
    elif kind.startswith('kconfig'):
        write(root,'Kconfig','''mainmenu "TechDhaba configurable heartbeat"
source "Kconfig.zephyr"
config TD_PERIOD_MS
    int "Heartbeat period in milliseconds"
    range 10 5000
    default 100
    help
      Set the sleep interval between heartbeat reports.
''')
        write(root,'debug.conf','CONFIG_TD_PERIOD_MS=50')
        write(root,'prj.conf',BASE_CONF+'CONFIG_TD_PERIOD_MS=100\n')
        source=includes+'''int main(void)
{
    for (int i=0; i<5; ++i) {
        printk("heartbeat=%d period=%d ms\\n", i, CONFIG_TD_PERIOD_MS);
        k_msleep(CONFIG_TD_PERIOD_MS);
    }
    return 0;
}'''
        if kind.endswith('practical'):
            source=source.replace('k_msleep(CONFIG_TD_PERIOD_MS);','k_msleep(CONFIG_TD_PERIOD_MS);\n        printk("uptime=%lld\\n", (long long)k_uptime_get());')
    elif kind=='dt-minimal':
        write(root,'app.overlay','''/ {
    training_value: training-value {
        compatible = "techdhaba,training-value";
        initial-value = <7>;
        status = "okay";
    };
};''')
        write(root,'dts/bindings/misc/techdhaba,training-value.yaml','''description: Build-time training value, without a runtime driver
compatible: "techdhaba,training-value"
include: base.yaml
properties:
  initial-value:
    type: int
    required: true
''')
        source=includes+'#include <zephyr/devicetree.h>\nint main(void) { printk("DT value=%d\\n", DT_PROP(DT_NODELABEL(training_value), initial_value)); return 0; }'
    elif kind.startswith('schedule'):
        source=includes+'''static void worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    printk("worker starts priority=%d\\n", k_thread_priority_get(k_current_get()));
    k_busy_wait(20000); /* A bounded CPU burst for this scheduling experiment. */
    printk("worker finishes CPU burst\\n");
}
K_THREAD_DEFINE(worker_id, 1024, worker, NULL, NULL, NULL, 5, 0, 10);
int main(void)
{
    for (int i=0; i<5; ++i) {
        printk("main tick=%d at=%lld\\n", i, (long long)k_uptime_get());
        k_msleep(10);
    }
    return 0;
}'''
        if kind.endswith('practical'):
            source=source.replace('NULL, 5, 0, 10','NULL, K_PRIO_COOP(0), 0, 10')
    elif kind=='mutex-minimal':
        source=includes+'''K_MUTEX_DEFINE(config_lock);
static int threshold=30000;
int main(void)
{
    int rc=k_mutex_lock(&config_lock, K_MSEC(100));
    if (rc) { return rc; }
    threshold+=1000;
    int snapshot=threshold;
    k_mutex_unlock(&config_lock);
    printk("threshold=%d\\n", snapshot);
    return 0;
}'''
    elif kind=='sem-minimal':
        source=includes+'''K_SEM_DEFINE(tokens, 0, 1);
int main(void)
{
    k_sem_give(&tokens);
    k_sem_give(&tokens);
    int first=k_sem_take(&tokens, K_NO_WAIT);
    int second=k_sem_take(&tokens, K_NO_WAIT);
    printk("first=%d second=%d available=%u\\n", first, second, k_sem_count_get(&tokens));
    return 0;
}'''
    elif kind=='log-minimal':
        write(root,'prj.conf',BASE_CONF+'CONFIG_LOG=y\nCONFIG_LOG_DEFAULT_LEVEL=4\n')
        source=includes+'''#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(td_lab, LOG_LEVEL_DBG);
int main(void)
{
    LOG_INF("monitor starts");
    LOG_DBG("threshold=%d", 30000);
    LOG_WRN("synthetic sensor unavailable");
    k_msleep(100);
    return 0;
}'''
    elif kind.startswith('i2c'):
        write(root,'prj.conf',BASE_CONF+'CONFIG_I2C=y\n')
        write(root,'boards/stm32f4_disco.overlay','''&i2c1 {
    clock-frequency = <100000>;
    status = "okay";
    td_tmp102: temp@48 {
        compatible = "techdhaba,tmp102-raw";
        reg = <0x48>;
        status = "okay";
    };
};''')
        write(root,'dts/bindings/sensor/techdhaba,tmp102-raw.yaml','''description: TMP102 addressed directly by the teaching application
compatible: "techdhaba,tmp102-raw"
include: i2c-device.yaml
''')
        source=includes+'''#include <zephyr/drivers/i2c.h>
#include <errno.h>
static const struct i2c_dt_spec bus=I2C_DT_SPEC_GET(DT_NODELABEL(td_tmp102));
int main(void)
{
    if (!i2c_is_ready_dt(&bus)) { return -ENODEV; }
    for (int sample=0; sample<1; ++sample) {
        uint8_t reg=0x00, raw[2]={0};
        int rc=i2c_write_read_dt(&bus, &reg, 1, raw, sizeof(raw));
        if (rc) { printk("sample=%d I2C error=%d valid=0\\n", sample, rc); }
        else {
            /* TMP102 normal 12-bit mode. Datasheet: 0.0625 C per count. */
            int16_t signed_raw=(int16_t)(((uint16_t)raw[0]<<8) | raw[1]);
            int milli_c=((int32_t)signed_raw * 1000) / 256;
            printk("sample=%d milli_c=%d valid=1\\n", sample, milli_c);
        }
        k_msleep(100);
    }
    return 0;
}'''
        if kind.endswith('practical'):
            source=source.replace('sample<1','sample<8').replace('int rc=i2c_write_read_dt(&bus, &reg, 1, raw, sizeof(raw));','''int rc=-EIO;
        for (int attempt=0; attempt<3; ++attempt) {
            rc=i2c_write_read_dt(&bus, &reg, 1, raw, sizeof(raw));
            if (!rc) { break; }
            k_msleep(20);
        }''')
    elif kind.startswith('spi'):
        write(root,'prj.conf',BASE_CONF+'CONFIG_SPI=y\n')
        write(root,'boards/stm32f4_disco.overlay','''&adc1 { pinctrl-0 = <&adc1_in1_pa1>; };
&spi2 {
    pinctrl-0 = <&spi2_sck_pb10 &spi2_miso_pc2 &spi2_mosi_pc3>;
    pinctrl-names = "default";
    status = "okay";
    td_loop: loopback@0 {
        compatible = "techdhaba,spi-loopback";
        reg = <0>;
        spi-max-frequency = <1000000>;
        status = "okay";
    };
};''')
        write(root,'dts/bindings/misc/techdhaba,spi-loopback.yaml','''description: Teaching loopback with MOSI physically connected to MISO, no slave device
compatible: "techdhaba,spi-loopback"
include: spi-device.yaml
''')
        source=includes+'''#include <zephyr/drivers/spi.h>
#include <string.h>
#include <errno.h>
static const struct spi_dt_spec bus=SPI_DT_SPEC_GET(DT_NODELABEL(td_loop), SPI_WORD_SET(8) | SPI_TRANSFER_MSB, 0);
int main(void)
{
    if (!spi_is_ready_dt(&bus)) { return -ENODEV; }
    uint8_t tx[]={0x12,0x34,0xA5,0x5A}, rx[sizeof(tx)]={0};
    const struct spi_buf txb={.buf=tx, .len=sizeof(tx)};
    const struct spi_buf rxb={.buf=rx, .len=sizeof(rx)};
    const struct spi_buf_set txs={.buffers=&txb, .count=1};
    const struct spi_buf_set rxs={.buffers=&rxb, .count=1};
    int rc=spi_transceive_dt(&bus,&txs,&rxs);
    printk("SPI rc=%d match=%d bytes=%u\\n",rc,!rc && !memcmp(tx,rx,sizeof(tx)),(unsigned)sizeof(tx));
    return rc;
}'''
        if kind.endswith('practical'):
            source=source.replace('uint8_t tx[]={0x12,0x34,0xA5,0x5A}, rx[sizeof(tx)]={0};','uint8_t tx[64], rx[64]={0};\n    for (size_t i=0;i<sizeof(tx);++i) { tx[i]=(uint8_t)i; }')
            source=source.replace('return rc;','''if (!rc) {
        for (size_t i=0;i<sizeof(tx);++i) {
            if (tx[i]!=rx[i]) { printk("first mismatch=%u\\n", (unsigned)i); return -EIO; }
        }
    }
    return rc;''')
    elif kind.startswith('pwm'):
        write(root,'prj.conf',BASE_CONF+'CONFIG_PWM=y\n')
        write(root,'boards/stm32f4_disco.overlay','''/ { aliases { pwm-led0 = &green_pwm_led; }; };
&timers4 { status = "okay"; };
&pwm4 { status = "okay"; };''')
        source=includes+'''#include <zephyr/drivers/pwm.h>
#include <errno.h>
static const struct pwm_dt_spec led=PWM_DT_SPEC_GET(DT_ALIAS(pwm_led0));
int main(void)
{
    if (!pwm_is_ready_dt(&led)) { return -ENODEV; }
    int rc=pwm_set_dt(&led, PWM_MSEC(1), PWM_USEC(250));
    printk("period_us=1000 pulse_us=250 rc=%d\\n",rc);
    return rc;
}'''
        if kind.endswith('practical'):
            source=source.replace('int rc=pwm_set_dt(&led, PWM_MSEC(1), PWM_USEC(250));','''int rc=0;
    for (int step=0;step<=20;++step) {
        uint32_t pulse_us=(step<=10 ? step : 20-step)*100U;
        rc=pwm_set_dt(&led,PWM_MSEC(1),PWM_USEC(pulse_us));
        if (rc) { return rc; }
        printk("pulse_us=%u\\n",pulse_us);
        k_msleep(50);
    }''').replace('period_us=1000 pulse_us=250 rc=','fade complete rc=')
    elif kind.startswith('adc'):
        write(root,'prj.conf',BASE_CONF+'CONFIG_ADC=y\n')
        write(root,'boards/stm32f4_disco.overlay','''#include <zephyr/dt-bindings/adc/adc.h>
/ { zephyr,user { io-channels = <&adc1 1>; }; };
&adc1 {
    #address-cells = <1>;
    #size-cells = <0>;
    channel@1 {
        reg = <1>;
        zephyr,gain = "ADC_GAIN_1";
        zephyr,reference = "ADC_REF_INTERNAL";
        zephyr,acquisition-time = <ADC_ACQ_TIME_DEFAULT>;
        zephyr,resolution = <12>;
    };
};''')
        source=includes+'''#include <zephyr/drivers/adc.h>
static const struct adc_dt_spec input=ADC_DT_SPEC_GET(DT_PATH(zephyr_user));
int main(void)
{
    if (!adc_is_ready_dt(&input)) { return -1; }
    int rc=adc_channel_setup_dt(&input);
    if (rc) { return rc; }
    int16_t raw=0;
    struct adc_sequence seq={.buffer=&raw,.buffer_size=sizeof(raw)};
    rc=adc_sequence_init_dt(&input,&seq);
    if (rc) { return rc; }
    int32_t total=0;
    for (int i=0;i<1;++i) {
        rc=adc_read_dt(&input,&seq);
        if (rc) { return rc; }
        total+=raw;
    }
    int32_t mv=total/1;
    rc=adc_raw_to_millivolts_dt(&input,&mv);
    printk("raw_average=%d mv=%d conversion_rc=%d\\n",(int)(total/1),(int)mv,rc);
    return 0;
}'''
        if kind.endswith('practical'):
            source=source.replace('i<1','i<8').replace('total/1','total/8')
    elif kind=='nvs-minimal':
        write(root,'prj.conf',BASE_CONF+'''CONFIG_FLASH=y
CONFIG_FLASH_MAP=y
CONFIG_FLASH_PAGE_LAYOUT=y
CONFIG_NVS=y
''')
        source=includes+'''#include <zephyr/device.h>
#include <zephyr/drivers/flash.h>
#include <zephyr/storage/flash_map.h>
#include <zephyr/fs/nvs.h>
#include <errno.h>
static struct nvs_fs fs;
int main(void)
{
    struct flash_pages_info page;
    fs.flash_device=FIXED_PARTITION_DEVICE(storage_partition);
    fs.offset=FIXED_PARTITION_OFFSET(storage_partition);
    if (!device_is_ready(fs.flash_device)) { return -ENODEV; }
    int rc=flash_get_page_info_by_offs(fs.flash_device,fs.offset,&page);
    if (rc) { return rc; }
    fs.sector_size=page.size;
    fs.sector_count=3;
    if ((uint64_t)fs.sector_size*fs.sector_count>FIXED_PARTITION_SIZE(storage_partition)) { return -EINVAL; }
    rc=nvs_mount(&fs);
    if (rc) { return rc; }
    uint32_t count=0;
    ssize_t n=nvs_read(&fs,1,&count,sizeof(count));
    if (n<0 && n!=-ENOENT) { return (int)n; }
    if (n>=0 && n!=sizeof(count)) { return -EINVAL; }
    count++;
    n=nvs_write(&fs,1,&count,sizeof(count));
    printk("stored_boot_count=%u write_rc=%d\\n",count,(int)n);
    return n<0 ? (int)n : 0;
}'''
    elif kind in ('settings-practical','capstone-practical'):
        write(root,'prj.conf',BASE_CONF+'''CONFIG_FLASH=y
CONFIG_FLASH_MAP=y
CONFIG_FLASH_PAGE_LAYOUT=y
CONFIG_NVS=y
CONFIG_SETTINGS=y
CONFIG_SETTINGS_NVS=y
CONFIG_ZBUS=y
''')
        source=includes+'''#include <zephyr/settings/settings.h>
#include <zephyr/zbus/zbus.h>
#include <string.h>
#include <errno.h>
static int32_t threshold=30000;
static int load(const char *name,size_t len,settings_read_cb read_cb,void *arg)
{
    if (strcmp(name,"threshold")!=0) { return -ENOENT; }
    if (len!=sizeof(threshold)) { return -EINVAL; }
    int32_t incoming;
    int n=read_cb(arg,&incoming,sizeof(incoming));
    if (n!=sizeof(incoming)) { return n<0 ? n : -EINVAL; }
    if (incoming<0 || incoming>100000) { return -EINVAL; }
    threshold=incoming;
    return 0;
}
SETTINGS_STATIC_HANDLER_DEFINE(td_settings,"td",NULL,load,NULL,NULL);
int main(void)
{
    int rc=settings_subsys_init();
    if (rc) { return rc; }
    rc=settings_load();
    if (rc) { return rc; }
    printk("loaded_threshold=%d\\n",(int)threshold);
    int32_t updated=31000;
    if (threshold!=updated) {
        rc=settings_save_one("td/threshold",&updated,sizeof(updated));
        if (rc) { return rc; }
        threshold=updated;
        printk("saved_threshold=%d\\n",(int)threshold);
    }
    return 0;
}'''
        if kind=='capstone-practical':
            source=source.replace('int main(void)','''struct reading { uint32_t seq; int32_t milli_c; bool valid; };
K_MSGQ_DEFINE(readings,sizeof(struct reading),4,4);
static atomic_t invalid;
static atomic_t dropped;
static void observe(const struct zbus_channel *chan)
{
    const struct reading *s=zbus_chan_const_msg(chan);
    printk("seq=%u valid=%d alarm=%d\\n",s->seq,s->valid,s->valid && s->milli_c>=threshold);
}
ZBUS_LISTENER_DEFINE(observer,observe);
ZBUS_CHAN_DEFINE(latest,struct reading,NULL,NULL,ZBUS_OBSERVERS(observer),ZBUS_MSG_INIT(0));
static void process(void *a,void *b,void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (;;) {
        struct reading s;
        if (k_msgq_get(&readings,&s,K_FOREVER)) { continue; }
        if (!s.valid) { atomic_inc(&invalid); }
        int rc=zbus_chan_pub(&latest,&s,K_MSEC(20));
        if (rc) { printk("publish error=%d\\n",rc); }
    }
}
K_THREAD_DEFINE(worker,1536,process,NULL,NULL,NULL,5,0,0);
int main(void)''')
            source=source.replace('    return 0;\n}', '''    return 0;
}''')
            pos=source.rfind('    return 0;')
            source=source[:pos]+'''    for (uint32_t i=0;i<8;++i) {
        struct reading s={.seq=i,.milli_c=29000+(int32_t)i*500,.valid=i!=3};
        rc=k_msgq_put(&readings,&s,K_NO_WAIT);
        if (rc) { atomic_inc(&dropped); }
        k_msleep(30);
    }
    k_msleep(100);
    printk("invalid=%ld dropped=%ld\\n",(long)atomic_get(&invalid),(long)atomic_get(&dropped));
'''+source[pos:]
    elif kind=='ble-minimal':
        write(root,'prj.conf',BASE_CONF+'CONFIG_BT=y\nCONFIG_BT_PERIPHERAL=y\nCONFIG_BT_DEVICE_NAME="TechDhaba-Lab"\n')
        source=includes+'''#include <zephyr/bluetooth/bluetooth.h>
static const struct bt_data ad[]={BT_DATA_BYTES(BT_DATA_FLAGS,BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)};
int main(void)
{
    int rc=bt_enable(NULL);
    if (rc) { return rc; }
    rc=bt_le_adv_start(BT_LE_ADV_CONN_NAME,ad,ARRAY_SIZE(ad),NULL,0);
    printk("advertising rc=%d\\n",rc);
    return rc;
}'''
    elif kind in ('udp-minimal','tcp-practical'):
        write(root,'prj.conf',BASE_CONF+'''CONFIG_NETWORKING=y
CONFIG_NET_IPV4=y
CONFIG_NET_IPV6=n
CONFIG_NET_UDP=y
CONFIG_NET_TCP=y
CONFIG_NET_SOCKETS=y
CONFIG_NET_DRIVERS=y
CONFIG_NET_LOOPBACK=y
CONFIG_ETH_DRIVER=n
CONFIG_NET_IF_MAX_IPV4_COUNT=2
CONFIG_NET_CONFIG_SETTINGS=n
CONFIG_TEST_RANDOM_GENERATOR=y
CONFIG_NET_PKT_RX_COUNT=12
CONFIG_NET_PKT_TX_COUNT=12
CONFIG_NET_BUF_RX_COUNT=24
CONFIG_NET_BUF_TX_COUNT=24
''')
        source=includes+'''#include <zephyr/net/socket.h>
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
    if (k_sem_take(&ready,K_SECONDS(2)) || server_error) { printk("server unavailable=%d\\n",server_error); return -1; }
    int fd=zsock_socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    if (fd<0) { return -errno; }
    struct timeval timeout={.tv_sec=2};
    zsock_setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));
    struct sockaddr_in addr=address();
    const char payload[]="TechDhaba";
    int sent=zsock_sendto(fd,payload,sizeof(payload),0,(struct sockaddr *)&addr,sizeof(addr));
    char buf[32]={0}; int n=zsock_recvfrom(fd,buf,sizeof(buf),0,NULL,NULL);
    bool match=n==sizeof(payload) && !memcmp(buf,payload,sizeof(payload));
    printk("UDP sent=%d received=%d match=%d\\n",sent,n,match);
    zsock_close(fd); k_sem_take(&server_done,K_SECONDS(2));
    return match && !server_error ? 0 : -1;
}'''
        if kind=='tcp-practical':
            source=source.replace('SOCK_DGRAM,IPPROTO_UDP','SOCK_STREAM,IPPROTO_TCP')
            source=source.replace('    k_sem_give(&ready);\n    uint8_t buf[32]; struct sockaddr_in peer; socklen_t len=sizeof(peer);','''    if (zsock_listen(fd,1)) { server_error=errno; zsock_close(fd); k_sem_give(&ready); return; }
    k_sem_give(&ready);
    int peer=zsock_accept(fd,NULL,NULL);
    uint8_t buf[32];''')
            start=source.index('    int n=zsock_recvfrom(fd,buf')
            end=source.index('    zsock_close(fd); k_sem_give(&server_done);',start)
            source=source[:start]+'''    if (peer<0) { server_error=errno; }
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
'''+source[end:]
            start=source.index('    int sent=zsock_sendto(fd,payload')
            end=source.index('    return match && !server_error',start)
            source=source[:start]+'''    if (zsock_connect(fd,(struct sockaddr *)&addr,sizeof(addr))) { zsock_close(fd); return -errno; }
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
    printk("TCP sent=%u received=%u match=%d\\n",(unsigned)sent,(unsigned)got,match);
    zsock_close(fd);
    k_sem_take(&server_done,K_SECONDS(2));
'''+source[end:]
    elif kind.startswith('module'):
        module=repo/'examples/comprehensive/modules/td_policy'
        shutil.copytree(module,root/'module',dirs_exist_ok=True)
        write(root,'CMakeLists.txt',BASE_CMAKE.replace('find_package(Zephyr',
            'list(APPEND ZEPHYR_EXTRA_MODULES "${CMAKE_CURRENT_SOURCE_DIR}/module")\nfind_package(Zephyr'))
        source=includes+'''#include <td_policy.h>
int main(void) { printk("module alarm=%d\\n", td_alarm_high(31000,30000)); return 0; }'''
        if kind.endswith('practical'):
            write(root,'west.yml','''manifest:
  version: "0.13"
  projects:
    - name: zephyr
      url: https://github.com/zephyrproject-rtos/zephyr
      revision: v4.2.0
      import: true
  self:
    path: techdhaba-training
''')
    elif kind.startswith('update-'):
        write(root,'sysbuild.conf','SB_CONFIG_BOOTLOADER_MCUBOOT=y')
        write(root,'partitions.dtsi','''&flash0 {
    partitions {
        compatible = "fixed-partitions";
        #address-cells = <1>;
        #size-cells = <1>;
        boot_partition: partition@0 { label = "mcuboot"; reg = <0x00000000 0x00020000>; };
        slot0_partition: partition@20000 { label = "image-0"; reg = <0x00020000 0x00060000>; };
        slot1_partition: partition@80000 { label = "image-1"; reg = <0x00080000 0x00060000>; };
        scratch_partition: partition@e0000 { label = "image-scratch"; reg = <0x000e0000 0x00020000>; };
    };
};''')
        write(root,'boards/stm32f4_disco.overlay','''#include "../partitions.dtsi"
/ { chosen { zephyr,code-partition = &slot0_partition; }; };''')
        write(root,'sysbuild/mcuboot.overlay','''#include "../partitions.dtsi"
/ { chosen { zephyr,code-partition = &boot_partition; }; };''')
        write(root,'sysbuild/mcuboot.conf','''CONFIG_BOOT_SWAP_USING_SCRATCH=y
CONFIG_BOOT_MAX_IMG_SECTORS_AUTO=n
CONFIG_BOOT_MAX_IMG_SECTORS=3
CONFIG_MAIN_STACK_SIZE=10240
''')
        source=includes+'''#include <zephyr/dfu/mcuboot.h>
int main(void)
{
    /* Real products replace this synthetic check with mandatory health criteria. */
    bool healthy=true;
    printk("health=%d confirmed_before=%d\\n",healthy,boot_is_img_confirmed());
    if (!healthy) { return -1; }
    int rc=boot_write_img_confirmed();
    printk("confirmation_rc=%d\\n",rc);
    return rc;
}'''
        if kind.endswith('minimal'):
            source=includes+'''#include <zephyr/dfu/mcuboot.h>
int main(void)
{
    printk("MCUboot application confirmed=%d\\n",boot_is_img_confirmed());
    return 0;
}'''
        write(root,'prj.conf',BASE_CONF+'CONFIG_BOOTLOADER_MCUBOOT=y\nCONFIG_IMG_MANAGER=y\nCONFIG_MCUBOOT_IMG_MANAGER=y\nCONFIG_STREAM_FLASH=y\nCONFIG_FLASH=y\nCONFIG_FLASH_MAP=y\n')
        write(root,'WORKFLOW.md','''# Signed-image workflow (requires MCUboot module and Arm toolchain)
From an initialized Zephyr v4.2.0 workspace, use the STM32F407 Discovery target:

```sh
west build --sysbuild -p always -b stm32f4_disco /absolute/path/to/this/app -d build/update-lab
west flash -d build/update-lab
```

Inspect `build/update-lab/domains.yaml`, each image .config, the resolved flash layout,
and the signed application artifact before running. Obtain MCUboot through the
Zephyr v4.2.0 west manifest. Follow the release's MCUboot sample and board layout.
The default MCUboot development key is for a disposable lab. Create private keys
outside this repository for an explicit signing experiment.

This app demonstrates the health/confirmation boundary. Staging a second image,
test-pending state and rollback require the board-compatible update mode and
transport for this target. Changing healthy=false
only skips confirmation. It does not, by itself, stage an update or cause rollback.

STM32F407 has nonuniform flash sectors. This lab places both 384 KiB slots on
128 KiB sector boundaries and provides a 128 KiB scratch area. The bootloader
occupies the first 128 KiB. Confirm the exact MCU has 1 MiB flash before use.
The app overlay selects slot0, and sysbuild/mcuboot.overlay selects boot_partition.
Inspect both resolved DTS files and check that the images fit before flashing.

For a trial upgrade, use a separately configured compatible upload transport or
debug-probe procedure to place the signed second image in slot1 without erasing
slot0 or the bootloader, mark the test upgrade, reset, and observe MCUboot. Test
confirmation and skipped-confirmation recovery separately. This course provides
the signed boot/application build and confirmation boundary, not a claimed tested
OTA transport. Never write an arbitrary raw image to a slot without its matching
signed header/trailer format and update-state procedure.
''')
    elif kind=='test-practical':
        write(root,'prj.conf','CONFIG_ZTEST=y\nCONFIG_MAIN_STACK_SIZE=2048')
        write(root,'include/policy.h','''#pragma once
#include <errno.h>
static inline int policy_check(int threshold,int value,int *alarm)
{
    if (!alarm || threshold<0 || threshold>100000) { return -EINVAL; }
    *alarm=value>=threshold;
    return 0;
}''')
        write(root,'CMakeLists.txt',BASE_CMAKE+'target_include_directories(app PRIVATE include)\n')
        write(root,'testcase.yaml','''tests:
  techdhaba.policy:
    platform_allow: [native_sim/native/64, qemu_cortex_m3]
    tags: [unit, policy]
    harness: ztest
''')
        source='''#include <zephyr/ztest.h>
#include "policy.h"
ZTEST(policy,below) { int out=9; zassert_ok(policy_check(30000,29999,&out)); zassert_equal(out,0); }
ZTEST(policy,boundary) { int out=0; zassert_ok(policy_check(30000,30000,&out)); zassert_equal(out,1); }
ZTEST(policy,above) { int out=0; zassert_ok(policy_check(30000,30001,&out)); zassert_equal(out,1); }
ZTEST(policy,invalid) { int out=9; zassert_equal(policy_check(-1,0,&out),-EINVAL); zassert_equal(out,9); }
ZTEST(policy,null) { zassert_equal(policy_check(30000,31000,NULL),-EINVAL); }
ZTEST(policy,recovery) { int out=9; zassert_equal(policy_check(100001,1,&out),-EINVAL); zassert_ok(policy_check(30000,31000,&out)); zassert_equal(out,1); }
ZTEST_SUITE(policy,NULL,NULL,NULL,NULL,NULL);'''
    elif kind=='debug-minimal':
        write(root,'prj.conf',BASE_CONF+'CONFIG_DEBUG=y\nCONFIG_DEBUG_OPTIMIZATIONS=y\n')
        source=includes+'''__attribute__((noinline)) static int policy_input(int reading)
{
    return reading>=30000;
}
int main(void)
{
    int reading=31000;
    int alarm=policy_input(reading);
    printk("reading=%d alarm=%d\\n",reading,alarm);
    return 0;
}'''
        write(root,'debug.gdb','''break policy_input
run
info args
backtrace
next
''')
    else:
        raise ValueError(kind)
    write(root,'src/main.c','/* SPDX-License-Identifier: Apache-2.0 */\n'+source)
    return root
