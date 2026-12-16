#ifndef CHOPPER_H
#define CHOPPER_H

#include "xport.h"

void chopper_aim_reset(void);
void chopper_motion_reset(void);
void chopper_controller_reset(void);
uint32 chopper_generator_height(void);

uintptr chopper_target(uint32 *phase_ret, uint8 *deployed_ret);

#endif
