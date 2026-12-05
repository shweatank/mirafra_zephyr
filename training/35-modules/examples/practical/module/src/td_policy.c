#include "td_policy.h"
bool td_alarm_high(int milli_c, int threshold)
{
    return milli_c >= threshold;
}
