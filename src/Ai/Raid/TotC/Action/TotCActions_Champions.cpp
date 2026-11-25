/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "Playerbots.h"
#include "TotCActions.h"
#include "TotCShared.h"

using namespace TrialOfTheCrusader;

bool TotCChampionsPickUpAction::Execute(Event /*event*/)
{
    Creature* champion = GetLiveCreature(botAI, AI_VALUE_REF(ChampionsState, "totc champions state").kiteTarget);
    if (!champion)
        return false;

    // Heroic champions ignore taunts; there the tank only wins them by standing closest to them.
    bool const taunted = !bot->GetMap()->IsHeroic() && champion->GetVictim() != bot && CastTaunt(botAI, champion);
    if (bot->GetTarget() == champion->GetGUID())
        return taunted;

    return Attack(champion) || taunted;
}

bool TotCChampionsKiteAction::Execute(Event /*event*/)
{
    ChampionsState const& state = AI_VALUE_REF(ChampionsState, "totc champions state");
    if (state.kiteTarget.IsEmpty())
        return false;

    Position const spot = GetChampionKiteSpot(state.kiteSlot);
    float z = spot.GetPositionZ();
    bot->UpdateAllowedPositionZ(spot.GetPositionX(), spot.GetPositionY(), z);
    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), z, false, false, false, false,
                  MovementPriority::MOVEMENT_COMBAT);
}

bool TotCAttackChampionAction::Execute(Event /*event*/)
{
    Creature* champion = GetLiveCreature(botAI, AI_VALUE_REF(ChampionsState, "totc champions state").focus);
    if (!champion)
        return false;

    return Attack(champion);
}

bool TotCChampionsSpreadAction::Execute(Event /*event*/)
{
    return MoveFromGroup(CHAMPION_SPREAD_DISTANCE);
}
