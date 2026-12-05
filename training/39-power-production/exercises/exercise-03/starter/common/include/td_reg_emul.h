/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TD_REG_EMUL_H
#define TD_REG_EMUL_H
#include <zephyr/drivers/emul.h>
int td_emul_set_sample(const struct emul *emul, uint8_t value);
int td_emul_fail_next(const struct emul *emul, int error);
#endif
