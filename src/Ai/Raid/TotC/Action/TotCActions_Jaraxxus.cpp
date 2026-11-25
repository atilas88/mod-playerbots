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

bool TotCLegionFlameRunAction::Execute(Event /*event*/)
{
    // Straight out to the wall first, then along it, so the flame patches end up in a row at the edge.
    float angle = ARENA_CENTER.GetAngle(bot);
    if (bot->GetExactDist2d(ARENA_CENTER) >= LEGION_FLAME_WALL_REACH)
        angle += LEGION_FLAME_STEP / LEGION_FLAME_WALL_RADIUS;

    float const x = ARENA_CENTER.GetPositionX() + LEGION_FLAME_WALL_RADIUS * std::cos(angle);
    float const y = ARENA_CENTER.GetPositionY() + LEGION_FLAME_WALL_RADIUS * std::sin(angle);
    float z = bot->GetPositionZ();
    bot->UpdateAllowedPositionZ(x, y, z);
    return MoveTo(bot->GetMapId(), x, y, z, false, false, false, false, MovementPriority::MOVEMENT_FORCED);
}

bool TotCHealIncinerateAction::isUseful()
{
    return !AI_VALUE(ObjectGuid, "totc incinerate target").IsEmpty();
}

bool TotCHealIncinerateAction::Execute(Event /*event*/)
{
    Unit* target = botAI->GetUnit(AI_VALUE(ObjectGuid, "totc incinerate target"));
    if (!target || !target->IsAlive() || !HasDifficultyAura(target, SPELL_INCINERATE_FLESH))
        return false;

    return CastDirectHeal(botAI, target);
}

bool TotCAttackJaraxxusAddAction::Execute(Event /*event*/)
{
    Creature* add = GetLiveCreature(botAI, AI_VALUE_REF(JaraxxusState, "totc jaraxxus state").priority);
    if (!add)
        return false;

    return Attack(add);
}

bool TotCJaraxxusAddTankAction::Execute(Event /*event*/)
{
    Creature* add = GetLiveCreature(botAI, AI_VALUE_REF(JaraxxusState, "totc jaraxxus state").looseAdd);
    if (!add)
        return false;

    // Fel Streak wipes the infernal's threat list, so adds have to be picked up again and again.
    bool const taunted = CastTaunt(botAI, add);
    if (bot->GetTarget() == add->GetGUID())
        return taunted;

    return Attack(add) || taunted;
}
