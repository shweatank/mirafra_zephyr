/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/ztest.h>
#include "policy.h"
ZTEST(policy,below) { int out=9; zassert_ok(policy_check(30000,29999,&out)); zassert_equal(out,0); }
ZTEST(policy,boundary) { int out=0; zassert_ok(policy_check(30000,30000,&out)); zassert_equal(out,1); }
ZTEST(policy,above) { int out=0; zassert_ok(policy_check(30000,30001,&out)); zassert_equal(out,1); }
ZTEST(policy,invalid) { int out=9; zassert_equal(policy_check(-1,0,&out),-EINVAL); zassert_equal(out,9); }
ZTEST(policy,null) { zassert_equal(policy_check(30000,31000,NULL),-EINVAL); }
ZTEST(policy,recovery) { int out=9; zassert_equal(policy_check(100001,1,&out),-EINVAL); zassert_ok(policy_check(30000,31000,&out)); zassert_equal(out,1); }
ZTEST_SUITE(policy,NULL,NULL,NULL,NULL,NULL);
