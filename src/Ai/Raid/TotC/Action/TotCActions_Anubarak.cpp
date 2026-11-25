/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "Playerbots.h"
#include "TotCActions.h"
#include "TotCShared.h"
#include <cmath>

using namespace TrialOfTheCrusader;

bool TotCAnubDropSphereAction::Execute(Event /*event*/)
{
    Creature* sphere = GetLiveCreature(botAI, AI_VALUE_REF(AnubarakState, "totc anubarak state").sphereToDrop);
    if (!sphere)
        return false;

    return Attack(sphere);
}

bool TotCAnubAddTankAction::Execute(Event /*event*/)
{
    Creature* burrower = GetLiveCreature(botAI, AI_VALUE_REF(AnubarakState, "totc anubarak state").looseBurrower);
    if (!burrower)
        return false;

    bool const taunted = CastTaunt(botAI, burrower);
    if (bot->GetTarget() == burrower->GetGUID())
        return taunted;

    return Attack(burrower) || taunted;
}

bool TotCAnubMoveToPermafrostAction::Execute(Event /*event*/)
{
    AnubarakState const& state = AI_VALUE_REF(AnubarakState, "totc anubarak state");
    Position const* patch = GetNearestPatch(state, bot->GetPosition());
    if (!patch)
        return false;

    return MoveTo(bot->GetMapId(), patch->GetPositionX(), patch->GetPositionY(), patch->GetPositionZ(), false, false,
                  false, false, MovementPriority::MOVEMENT_COMBAT);
}

bool TotCAttackBurrowerAction::Execute(Event /*event*/)
{
    Creature* burrower = GetLiveCreature(botAI, AI_VALUE_REF(AnubarakState, "totc anubarak state").burrower);
    if (!burrower)
        return false;

    return Attack(burrower);
}

bool TotCAnubRunToPermafrostAction::Execute(Event /*event*/)
{
    AnubarakState const& state = AI_VALUE_REF(AnubarakState, "totc anubarak state");
    Unit* spike = state.spike.IsEmpty() ? nullptr : botAI->GetUnit(state.spike);

    float x = 0.0f;
    float y = 0.0f;
    float z = bot->GetPositionZ();
    if (state.patches.empty())
    {
        // Nothing to hide on yet: keep away from the spike until a sphere comes down.
        if (!spike)
            return false;

        float const angle = spike->GetAngle(bot);
        x = bot->GetPositionX() + SPIKE_FLEE_DISTANCE * std::cos(angle);
        y = bot->GetPositionY() + SPIKE_FLEE_DISTANCE * std::sin(angle);
        bot->UpdateAllowedPositionZ(x, y, z);
        if (!bot->IsWithinLOS(x, y, z))
            return false;
    }
    else
    {
        // Heroic has six spheres for the whole fight, so the spike is made to travel as far as possible.
        Position const* patch = nullptr;
        if (spike && bot->GetMap()->IsHeroic())
        {
            for (Position const& candidate : state.patches)
            {
                if (!patch || spike->GetExactDist2d(candidate) > spike->GetExactDist2d(*patch))
                    patch = &candidate;
            }
        }
        else
            patch = GetNearestPatch(state, bot->GetPosition());

        // Stand on the far side of the patch, so the spike has to cross the ice to reach the bot.
        x = patch->GetPositionX();
        y = patch->GetPositionY();
        z = patch->GetPositionZ();
        if (spike && spike->GetExactDist2d(*patch) > PERMAFROST_PURSUED_OFFSET)
        {
            float const angle = spike->GetAngle(patch);
            x += PERMAFROST_PURSUED_OFFSET * std::cos(angle);
            y += PERMAFROST_PURSUED_OFFSET * std::sin(angle);
        }
    }

    if (bot->GetExactDist2d(x, y) < PERMAFROST_ARRIVAL_RANGE)
        return false;

    return MoveTo(bot->GetMapId(), x, y, z, false, false, false, false, MovementPriority::MOVEMENT_FORCED);
}
