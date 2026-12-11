#ifndef __MPC_SIE200_DRV_H
#define __MPC_SIE200_DRV_H

#include "seclib.h"

#define MPC_ID_ROM      0x0
#define MPC_ID_XSPI     0x1

void mpc_sie_lock_down(uint32_t id);

psa_status_t mpc_sie_set_region(uint32_t id, uint32_t start, uint32_t end, uint32_t ns);

#endif /* __MPC_SIE200_DRV_H */
