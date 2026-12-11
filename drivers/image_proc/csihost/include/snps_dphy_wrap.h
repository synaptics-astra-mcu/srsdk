#ifndef _SNPS_DPHY_WRAP_H_
#define _SNPS_DPHY_WRAP_H_
void csi2_dphy_setclkfreqrange(struct snps_dphy *dev, int cfgclk);
void csi2_dphy_forcerxmode(struct snps_dphy *dev, int rx);
#endif
