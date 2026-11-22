/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TotCMultipliers.h"
#include "Creature.h"
#include "DKActions.h"
#include "DruidBearActions.h"
#include "MovementActions.h"
#include "PaladinActions.h"
#include "Playerbots.h"
#include "TotCActions.h"
#include "TotCShared.h"
#include "WarriorActions.h"

using namespace TrialOfTheCrusader;

float TotCGormokTankSwapMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<CastTauntAction*>(action) && !dynamic_cast<CastDarkCommandAction*>(action) &&
        !dynamic_cast<CastHandOfReckoningAction*>(action) && !dynamic_cast<CastGrowlAction*>(action))
        return 1.0f;

    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return 1.0f;

    // A tank still bleeding from Impale must not take Gormok back.
    return GetImpaleStacks(bot) ? 0.0f : 1.0f;
}

float TotCIcehowlChargeMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) || dynamic_cast<TotCIcehowlDodgeAction*>(action))
        return 1.0f;

    // Chasing Icehowl or returning to a spot would walk the bot back into the lane.
    ChargeLine line;
    return GetChargeLine(botAI, line) ? 0.0f : 1.0f;
}
