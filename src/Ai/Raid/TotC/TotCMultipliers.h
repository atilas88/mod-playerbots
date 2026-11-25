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

class TotCLegionFlameMultiplier : public Multiplier
{
public:
    TotCLegionFlameMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc legion flame") {}
    float GetValue(Action* action) override;
};

class TotCMistressKissMultiplier : public Multiplier
{
public:
    TotCMistressKissMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc mistress kiss") {}
    float GetValue(Action* action) override;
};

class TotCAnubPursuedMultiplier : public Multiplier
{
public:
    TotCAnubPursuedMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc anub pursued") {}
    float GetValue(Action* action) override;
};

class TotCAnubTargetMultiplier : public Multiplier
{
public:
    TotCAnubTargetMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc anub target") {}
    float GetValue(Action* action) override;
};

class TotCLeechingSwarmMultiplier : public Multiplier
{
public:
    TotCLeechingSwarmMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc leeching swarm") {}
    float GetValue(Action* action) override;
};

class TotCTwinsEssenceMultiplier : public Multiplier
{
public:
    TotCTwinsEssenceMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc twins essence") {}
    float GetValue(Action* action) override;
};

class TotCChampionsKiteMultiplier : public Multiplier
{
public:
    TotCChampionsKiteMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "totc champions kite") {}
    float GetValue(Action* action) override;
};

#endif
