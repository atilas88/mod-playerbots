/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Playerbots.h"
#include "TotCActions.h"
#include "TotCShared.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

using namespace TrialOfTheCrusader;

namespace
{
constexpr float ESCAPE_DISTANCES[] = {4.0f, 8.0f, 12.0f, 16.0f, 22.0f, 30.0f};
constexpr uint32 ESCAPE_ANGLES = 16;

// Smallest gap between the point and the edge of any hazard; negative while inside one.
float GetClearance(std::vector<Hazard> const& hazards, float x, float y)
{
    float clearance = std::numeric_limits<float>::max();
    for (Hazard const& hazard : hazards)
        clearance = std::min(clearance, hazard.position.GetExactDist2d(x, y) - hazard.radius - hazard.margin);

    return clearance;
}
}

bool TotCAvoidHazardAction::Execute(Event /*event*/)
{
    std::vector<Hazard> const& hazards = AI_VALUE_REF(std::vector<Hazard>, "totc hazards");
    if (hazards.empty())
        return false;

    bool const inArena = bot->GetPositionZ() > ARENA_FLOOR_MIN_Z;
    for (float const distance : ESCAPE_DISTANCES)
    {
        float bestClearance = 0.0f;
        float bestX = 0.0f;
        float bestY = 0.0f;
        float bestZ = 0.0f;

        for (uint32 step = 0; step < ESCAPE_ANGLES; ++step)
        {
            float const angle = step * 2.0f * static_cast<float>(M_PI) / ESCAPE_ANGLES;
            float const x = bot->GetPositionX() + distance * std::cos(angle);
            float const y = bot->GetPositionY() + distance * std::sin(angle);
            if (inArena && ARENA_CENTER.GetExactDist2d(x, y) > ARENA_SAFE_RADIUS)
                continue;

            float const clearance = GetClearance(hazards, x, y);
            if (clearance <= bestClearance)
                continue;

            float z = bot->GetPositionZ();
            bot->UpdateAllowedPositionZ(x, y, z);
            if (!bot->IsWithinLOS(x, y, z))
                continue;

            bestClearance = clearance;
            bestX = x;
            bestY = y;
            bestZ = z;
        }

        if (bestClearance > 0.0f)
            return MoveTo(bot->GetMapId(), bestX, bestY, bestZ, false, false, false, false,
                          MovementPriority::MOVEMENT_FORCED);
    }

    return false;
}

bool TotCInterruptAction::isUseful()
{
    return !AI_VALUE(ObjectGuid, "totc interrupt target").IsEmpty();
}

bool TotCInterruptAction::Execute(Event /*event*/)
{
    Unit* target = botAI->GetUnit(AI_VALUE(ObjectGuid, "totc interrupt target"));
    if (!target || !target->IsAlive() || !target->HasUnitState(UNIT_STATE_CASTING))
        return false;

    return CastInterrupt(botAI, target);
}

bool TotCOffensiveDispelAction::isUseful()
{
    return !AI_VALUE(ObjectGuid, "totc dispel target").IsEmpty();
}

bool TotCOffensiveDispelAction::Execute(Event /*event*/)
{
    Unit* target = botAI->GetUnit(AI_VALUE(ObjectGuid, "totc dispel target"));
    if (!target || !target->IsAlive())
        return false;

    return CastOffensiveDispel(botAI, target);
}
