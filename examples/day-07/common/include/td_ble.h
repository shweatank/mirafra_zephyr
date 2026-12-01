/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TD_BLE_H
#define TD_BLE_H
#include "td_logic.h"
int td_ble_start(void);
int td_ble_publish(const struct reading *r);
#endif
