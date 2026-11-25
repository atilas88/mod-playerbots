/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOTCACTIONS_H
#define PLAYERBOTS_TOTCACTIONS_H

#include "Action.h"
#include "AttackAction.h"
#include "MovementActions.h"

class TotCAvoidHazardAction : public MovementAction
{
public:
    TotCAvoidHazardAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc avoid hazard") {}
    bool Execute(Event event) override;
};

class TotCInterruptAction : public Action
{
public:
    TotCInterruptAction(PlayerbotAI* botAI) : Action(botAI, "totc interrupt") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class TotCOffensiveDispelAction : public Action
{
public:
    TotCOffensiveDispelAction(PlayerbotAI* botAI) : Action(botAI, "totc offensive dispel") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class TotCGormokTauntAction : public AttackAction
{
public:
    TotCGormokTauntAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc gormok taunt") {}
    bool Execute(Event event) override;
};

class TotCAttackSnoboldAction : public AttackAction
{
public:
    TotCAttackSnoboldAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc attack snobold") {}
    bool Execute(Event event) override;
};

class TotCGormokKeepRangeAction : public MovementAction
{
public:
    TotCGormokKeepRangeAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc gormok keep range") {}
    bool Execute(Event event) override;
};

class TotCMoveToCleanseAction : public MovementAction
{
public:
    TotCMoveToCleanseAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc move to cleanse") {}
    bool Execute(Event event) override;
};

class TotCBileMoveAwayAction : public MovementAction
{
public:
    TotCBileMoveAwayAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc bile move away") {}
    bool Execute(Event event) override;
};

class TotCWormTankAction : public AttackAction
{
public:
    TotCWormTankAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc worm tank") {}
    bool Execute(Event event) override;
};

class TotCWormAvoidFrontAction : public MovementAction
{
public:
    TotCWormAvoidFrontAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc worm avoid front") {}
    bool Execute(Event event) override;
};

class TotCAttackWormAction : public AttackAction
{
public:
    TotCAttackWormAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc attack worm") {}
    bool Execute(Event event) override;
};

class TotCIcehowlDodgeAction : public MovementAction
{
public:
    TotCIcehowlDodgeAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc icehowl dodge") {}
    bool Execute(Event event) override;
};

class TotCLegionFlameRunAction : public MovementAction
{
public:
    TotCLegionFlameRunAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc legion flame run") {}
    bool Execute(Event event) override;
};

class TotCHealIncinerateAction : public Action
{
public:
    TotCHealIncinerateAction(PlayerbotAI* botAI) : Action(botAI, "totc heal incinerate") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class TotCAttackJaraxxusAddAction : public AttackAction
{
public:
    TotCAttackJaraxxusAddAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc attack jaraxxus add") {}
    bool Execute(Event event) override;
};

class TotCJaraxxusAddTankAction : public AttackAction
{
public:
    TotCJaraxxusAddTankAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc jaraxxus add tank") {}
    bool Execute(Event event) override;
};

class TotCAnubDropSphereAction : public AttackAction
{
public:
    TotCAnubDropSphereAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc anub drop sphere") {}
    bool Execute(Event event) override;
};

class TotCAnubAddTankAction : public AttackAction
{
public:
    TotCAnubAddTankAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc anub add tank") {}
    bool Execute(Event event) override;
};

class TotCAnubMoveToPermafrostAction : public MovementAction
{
public:
    TotCAnubMoveToPermafrostAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc anub move to permafrost") {}
    bool Execute(Event event) override;
};

class TotCAttackBurrowerAction : public AttackAction
{
public:
    TotCAttackBurrowerAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc attack burrower") {}
    bool Execute(Event event) override;
};

class TotCAnubRunToPermafrostAction : public MovementAction
{
public:
    TotCAnubRunToPermafrostAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc anub run to permafrost") {}
    bool Execute(Event event) override;
};

class TotCTwinsTakeEssenceAction : public MovementAction
{
public:
    TotCTwinsTakeEssenceAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc twins take essence") {}
    bool Execute(Event event) override;
};

class TotCTwinsTankAction : public AttackAction
{
public:
    TotCTwinsTankAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc twins tank") {}
    bool Execute(Event event) override;
};

class TotCTwinsTankPositionAction : public MovementAction
{
public:
    TotCTwinsTankPositionAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc twins tank position") {}
    bool Execute(Event event) override;
};

class TotCAttackTwinAction : public AttackAction
{
public:
    TotCAttackTwinAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc attack twin") {}
    bool Execute(Event event) override;
};

class TotCChampionsPickUpAction : public AttackAction
{
public:
    TotCChampionsPickUpAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc champions pick up") {}
    bool Execute(Event event) override;
};

class TotCChampionsKiteAction : public MovementAction
{
public:
    TotCChampionsKiteAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc champions kite") {}
    bool Execute(Event event) override;
};

class TotCAttackChampionAction : public AttackAction
{
public:
    TotCAttackChampionAction(PlayerbotAI* botAI) : AttackAction(botAI, "totc attack champion") {}
    bool Execute(Event event) override;
};

class TotCChampionsSpreadAction : public MovementAction
{
public:
    TotCChampionsSpreadAction(PlayerbotAI* botAI) : MovementAction(botAI, "totc champions spread") {}
    bool Execute(Event event) override;
};

#endif
