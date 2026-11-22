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

#endif
