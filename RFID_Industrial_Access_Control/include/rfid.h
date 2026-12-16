#ifndef CUSTOM_RFID_H
#define CUSTOM_RFID_H

#include <stdint.h>

#define RFID_UID_SIZE  4
#define RFID_ATQA_SIZE 2

int rfid_init(void);

int rfid_get_version(uint8_t *version);

int rfid_detect_card(uint8_t *atqa);

int rfid_read_uid(uint8_t *uid);

#endif
