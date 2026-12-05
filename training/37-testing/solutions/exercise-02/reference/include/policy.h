#pragma once
#include <errno.h>
static inline int policy_check(int threshold,int value,int *alarm)
{
    if (!alarm || threshold<0 || threshold>100000) { return -EINVAL; }
    *alarm=value>=threshold;
    return 0;
}
