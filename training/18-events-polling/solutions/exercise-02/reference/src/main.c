/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
K_SEM_DEFINE(data,0,1);
K_SEM_DEFINE(stop,0,1);
int main(void) {
 struct k_poll_event events[2]={
  K_POLL_EVENT_INITIALIZER(K_POLL_TYPE_SEM_AVAILABLE,K_POLL_MODE_NOTIFY_ONLY,&data),
  K_POLL_EVENT_INITIALIZER(K_POLL_TYPE_SEM_AVAILABLE,K_POLL_MODE_NOTIFY_ONLY,&stop)};
 k_sem_give(&stop);
 int rc=k_poll(events,2,K_MSEC(100));
 if (rc) { return rc; }
 if (events[1].state==K_POLL_STATE_SEM_AVAILABLE) { rc=k_sem_take(&stop,K_NO_WAIT); printk("stop received rc=%d\n",rc); }
 return rc;
}
