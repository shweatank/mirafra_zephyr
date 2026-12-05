#include "td_policy.h"
#include "td_limits.h"
int td_alarm(int milli_c) { return milli_c >= TD_LIMIT; }
