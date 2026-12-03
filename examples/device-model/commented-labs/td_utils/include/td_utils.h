#ifndef TD_UTILS_H /* Prevent repeated declarations. */
#define TD_UTILS_H
#include <stdint.h> /* Exact signed integer type. */
/* Convert millidegrees Celsius to centidegrees, truncating toward zero. */
int32_t td_mc_to_cc(int32_t mc);
#endif /* TD_UTILS_H */
