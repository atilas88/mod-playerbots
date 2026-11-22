/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOTCMULTIPLIERS_H
#define PLAYERBOTS_TOTCMULTIPLIERS_H

#include "Multiplier.h"

class TotCGormokTankSwapMultiplier : public Multiplier
{
public:
    TotCGormokTankSwapMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc gormok tank swap") {}
    float GetValue(Action* action) override;
};

class TotCIcehowlChargeMultiplier : public Multiplier
{
public:
    TotCIcehowlChargeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc icehowl charge") {}
    float GetValue(Action* action) override;
};

#endif
