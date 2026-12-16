#ifndef LIS3DSH_H
#define LIS3DSH_H

#include <stdint.h>

int lis3dsh_init(void);

int lis3dsh_read_xyz(int16_t *x, int16_t *y, int16_t *z);

#endif
