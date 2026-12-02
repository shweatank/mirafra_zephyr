/* SPDX-License-Identifier: Apache-2.0 */
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include "td_policy.h"
int main(void)
{
    struct td_parser p={0};const uint8_t good[]={0xA5,2,42,7,0x2F};
    for (size_t i=0;i<sizeof(good);i++) assert(td_parser_feed(&p,good[i])==(i==sizeof(good)-1?1:0));
    assert(p.len==2 && p.payload[0]==42 && p.payload[1]==7);
    td_parser_feed(&p,0xA5);assert(td_parser_feed(&p,9)==-EMSGSIZE);
    td_parser_feed(&p,0xA5);td_parser_feed(&p,1);td_parser_feed(&p,42);assert(td_parser_feed(&p,0)==-EBADMSG);
    assert(td_parser_feed(NULL,0)==-EINVAL);
    assert(td_should_retry(-EIO,1,3));assert(!td_should_retry(-EIO,3,3));assert(!td_should_retry(-EINVAL,1,3));
    assert(td_heartbeat_fresh(10,UINT32_MAX-9,20));assert(!td_heartbeat_fresh(10,UINT32_MAX-9,19));
    struct td_settings s={10,255};assert(td_settings_valid(&s));s.threshold=256;assert(!td_settings_valid(&s));
    assert(!td_settings_valid(NULL));puts("PASS: parser bounds/fragments, retry limits, heartbeat wrap and settings ranges");return 0;
}
