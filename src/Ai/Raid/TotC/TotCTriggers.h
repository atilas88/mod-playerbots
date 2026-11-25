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

class TotCLegionFlameTrigger : public Trigger
{
public:
    TotCLegionFlameTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc legion flame") {}
    bool IsActive() override;
};

class TotCIncinerateFleshTrigger : public Trigger
{
public:
    TotCIncinerateFleshTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc incinerate flesh") {}
    bool IsActive() override;
};

class TotCJaraxxusAddsTrigger : public Trigger
{
public:
    TotCJaraxxusAddsTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc jaraxxus adds") {}
    bool IsActive() override;
};

class TotCJaraxxusAddTankTrigger : public Trigger
{
public:
    TotCJaraxxusAddTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc jaraxxus add tank") {}
    bool IsActive() override;
};

class TotCAnubSphereNeededTrigger : public Trigger
{
public:
    TotCAnubSphereNeededTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc anub sphere needed") {}
    bool IsActive() override;
};

class TotCAnubAddTankTrigger : public Trigger
{
public:
    TotCAnubAddTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc anub add tank") {}
    bool IsActive() override;
};

class TotCAnubBurrowerPatchTrigger : public Trigger
{
public:
    TotCAnubBurrowerPatchTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc anub burrower patch") {}
    bool IsActive() override;
};

class TotCAnubBurrowersTrigger : public Trigger
{
public:
    TotCAnubBurrowersTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc anub burrowers") {}
    bool IsActive() override;
};

class TotCAnubPursuedTrigger : public Trigger
{
public:
    TotCAnubPursuedTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc anub pursued") {}
    bool IsActive() override;
};

class TotCTwinsWrongEssenceTrigger : public Trigger
{
public:
    TotCTwinsWrongEssenceTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc twins wrong essence") {}
    bool IsActive() override;
};

class TotCTwinsTankTrigger : public Trigger
{
public:
    TotCTwinsTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc twins tank") {}
    bool IsActive() override;
};

class TotCTwinsCampTrigger : public Trigger
{
public:
    TotCTwinsCampTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc twins camp") {}
    bool IsActive() override;
};

class TotCTwinsTargetTrigger : public Trigger
{
public:
    TotCTwinsTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc twins target") {}
    bool IsActive() override;
};

class TotCChampionsPickUpTrigger : public Trigger
{
public:
    TotCChampionsPickUpTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc champions pick up") {}
    bool IsActive() override;
};

class TotCChampionsKiteTrigger : public Trigger
{
public:
    TotCChampionsKiteTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc champions kite") {}
    bool IsActive() override;
};

class TotCChampionsFocusTrigger : public Trigger
{
public:
    TotCChampionsFocusTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc champions focus") {}
    bool IsActive() override;
};

class TotCChampionsSpreadTrigger : public Trigger
{
public:
    TotCChampionsSpreadTrigger(PlayerbotAI* botAI) : Trigger(botAI, "totc champions spread") {}
    bool IsActive() override;
};

#endif
