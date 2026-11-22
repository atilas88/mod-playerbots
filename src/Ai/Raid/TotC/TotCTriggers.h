/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOTCTRIGGERS_H
#define PLAYERBOTS_TOTCTRIGGERS_H

#include "Trigger.h"

class TotCInHazardTrigger : public Trigger
{
public:
    TotCInHazardTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc in hazard") {}
    bool IsActive() override;
};

class TotCInterruptTargetTrigger : public Trigger
{
public:
    TotCInterruptTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc interrupt target") {}
    bool IsActive() override;
};

class TotCDispelTargetTrigger : public Trigger
{
public:
    TotCDispelTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc dispel target") {}
    bool IsActive() override;
};

class TotCGormokTankSwapTrigger : public Trigger
{
public:
    TotCGormokTankSwapTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc gormok tank swap") {}
    bool IsActive() override;
};

class TotCSnoboldOnPlayerTrigger : public Trigger
{
public:
    TotCSnoboldOnPlayerTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc snobold on player") {}
    bool IsActive() override;
};

class TotCGormokRangedRangeTrigger : public Trigger
{
public:
    TotCGormokRangedRangeTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc gormok ranged range") {}
    bool IsActive() override;
};

class TotCToxinNeedsBileTrigger : public Trigger
{
public:
    TotCToxinNeedsBileTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc toxin needs bile") {}
    bool IsActive() override;
};

class TotCBileCanCleanseTrigger : public Trigger
{
public:
    TotCBileCanCleanseTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc bile can cleanse") {}
    bool IsActive() override;
};

class TotCBileCrowdedTrigger : public Trigger
{
public:
    TotCBileCrowdedTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc bile crowded") {}
    bool IsActive() override;
};

class TotCWormTankTrigger : public Trigger
{
public:
    TotCWormTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc worm tank") {}
    bool IsActive() override;
};

class TotCWormFrontTrigger : public Trigger
{
public:
    TotCWormFrontTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc worm front") {}
    bool IsActive() override;
};

class TotCWormPriorityTrigger : public Trigger
{
public:
    TotCWormPriorityTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc worm priority") {}
    bool IsActive() override;
};

class TotCIcehowlChargeTrigger : public Trigger
{
public:
    TotCIcehowlChargeTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc icehowl charge") {}
    bool IsActive() override;
};

#endif
