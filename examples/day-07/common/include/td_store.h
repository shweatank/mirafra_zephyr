/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TD_STORE_H
#define TD_STORE_H
#include "td_logic.h"
int td_store_init(void);
int td_store_load(struct app_cfg *cfg);
int td_store_save(const struct app_cfg *cfg);
#endif
