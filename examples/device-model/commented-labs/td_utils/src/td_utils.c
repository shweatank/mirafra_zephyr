#include <td_utils.h> /* Declare the public conversion contract. */
int32_t td_mc_to_cc(int32_t mc) /* Works for positive and negative values. */
{
    return mc / 10; /* Integer division truncates toward zero in C. */
}
