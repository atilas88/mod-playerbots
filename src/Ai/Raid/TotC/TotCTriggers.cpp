/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TotCTriggers.h"
#include "Creature.h"
#include "Playerbots.h"
#include "TotCShared.h"
#include <cmath>
#include <vector>

using namespace TrialOfTheCrusader;

bool TotCInHazardTrigger::IsActive()
{
    std::vector<Hazard> const& hazards = AI_VALUE_REF(std::vector<Hazard>, "totc hazards");
    if (hazards.empty())
        return false;

    // A tank holding a boss only leaves the damaging area itself, so the boss is not dragged around.
    bool const holding = IsHoldingTarget(botAI);
    for (Hazard const& hazard : hazards)
    {
        float const reach = holding ? hazard.radius : hazard.radius + hazard.margin;
        if (bot->GetExactDist2d(hazard.position) < reach)
            return true;
    }

    return false;
}

bool TotCInterruptTargetTrigger::IsActive()
{
    return !AI_VALUE(ObjectGuid, "totc interrupt target").IsEmpty();
}

bool TotCDispelTargetTrigger::IsActive()
{
    // Stacked buffs lose one stack per dispel; healers cannot spare that many global cooldowns.
    if (PlayerbotAI::IsHeal(bot))
        return false;

    return !AI_VALUE(ObjectGuid, "totc dispel target").IsEmpty();
}

namespace
{
BeastsState const& GetBeastsState(PlayerbotAI* botAI)
{
    return botAI->GetAiObjectContext()->GetValue<BeastsState>("totc beasts state")->RefGet();
}

bool IsFarFromCleansePartner(PlayerbotAI* botAI)
{
    ObjectGuid const guid = botAI->GetAiObjectContext()->GetValue<ObjectGuid>("totc cleanse partner")->Get();
    Unit* partner = guid.IsEmpty() ? nullptr : botAI->GetUnit(guid);
    return partner && partner->IsAlive() && botAI->GetBot()->GetExactDist2d(partner) > CLEANSE_RANGE;
}

bool IsFacingBot(Unit* worm, Player* bot)
{
    return bot->GetExactDist2d(worm) < WORM_FRONT_RANGE && worm->HasInArc(WORM_FRONT_ARC, bot);
}
}

bool TotCGormokTankSwapTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Creature* gormok = GetLiveCreature(botAI, GetBeastsState(botAI).gormok);
    if (!gormok)
        return false;

    Unit* victim = gormok->GetVictim();
    if (!victim || victim == bot || !victim->IsPlayer() || GetImpaleStacks(bot))
        return false;

    uint32 const swapStacks = bot->GetMap()->IsHeroic() ? IMPALE_SWAP_STACKS_HEROIC : IMPALE_SWAP_STACKS;
    return GetImpaleStacks(victim) >= swapStacks;
}

bool TotCSnoboldOnPlayerTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    ObjectGuid const snobold = AI_VALUE(ObjectGuid, "totc snobold target");
    if (snobold.IsEmpty() || bot->GetTarget() == snobold)
        return false;

    return !HasLiveSkullMark(botAI);
}

bool TotCGormokRangedRangeTrigger::IsActive()
{
    if (!PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot))
        return false;

    Creature* gormok = GetLiveCreature(botAI, GetBeastsState(botAI).gormok);
    return gormok && bot->GetExactDist2d(gormok) < GORMOK_STOMP_RANGE;
}

bool TotCToxinNeedsBileTrigger::IsActive()
{
    if (!HasDifficultyAura(bot, SPELL_PARALYTIC_TOXIN) || IsHoldingTarget(botAI))
        return false;

    return IsFarFromCleansePartner(botAI);
}

bool TotCBileCanCleanseTrigger::IsActive()
{
    if (!bot->HasAura(SPELL_BURNING_BILE) || HasDifficultyAura(bot, SPELL_PARALYTIC_TOXIN))
        return false;

    return !IsHoldingTarget(botAI) && IsFarFromCleansePartner(botAI);
}

bool TotCBileCrowdedTrigger::IsActive()
{
    return AI_VALUE(bool, "totc bile crowded") && !IsHoldingTarget(botAI);
}

bool TotCWormTankTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Creature* worm = GetAssignedBeast(botAI);
    return worm && !IsWormSubmerged(worm) && worm->GetVictim() != bot;
}

bool TotCWormFrontTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot))
        return false;

    BeastsState const& state = GetBeastsState(botAI);
    bool const melee = PlayerbotAI::IsMelee(bot);
    for (ObjectGuid const guid : {state.acidmaw, state.dreadscale})
    {
        Creature* worm = GetLiveCreature(botAI, guid);
        if (!worm || IsWormSubmerged(worm) || !IsWormMobile(worm) || !IsFacingBot(worm, bot))
            continue;

        // Ranged bots only step aside for the spew itself, or every turn of the worm would move them.
        if (melee || IsCastingDifficultySpell(worm, SPELL_ACIDIC_SPEW) ||
            IsCastingDifficultySpell(worm, SPELL_MOLTEN_SPEW))
            return true;
    }

    return false;
}

bool TotCWormPriorityTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    Creature* worm = GetPriorityWorm(botAI);
    if (!worm || bot->GetTarget() == worm->GetGUID())
        return false;

    return !HasLiveSkullMark(botAI);
}

bool TotCIcehowlChargeTrigger::IsActive()
{
    ChargeLine line;
    if (!GetChargeLine(botAI, line))
        return false;

    return std::fabs(GetChargeLaneOffset(bot, line)) < CHARGE_LANE_HALF_WIDTH;
}

bool TotCLegionFlameTrigger::IsActive()
{
    return HasLegionFlame(bot);
}

bool TotCIncinerateFleshTrigger::IsActive()
{
    return !AI_VALUE(ObjectGuid, "totc incinerate target").IsEmpty();
}

bool TotCJaraxxusAddsTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    ObjectGuid const priority = AI_VALUE_REF(JaraxxusState, "totc jaraxxus state").priority;
    if (priority.IsEmpty() || bot->GetTarget() == priority)
        return false;

    return !HasLiveSkullMark(botAI);
}

bool TotCJaraxxusAddTankTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    JaraxxusState const& state = AI_VALUE_REF(JaraxxusState, "totc jaraxxus state");
    if (state.looseAdd.IsEmpty())
        return false;

    // Whoever holds Jaraxxus stays on him.
    Creature* boss = GetLiveCreature(botAI, state.boss);
    return !boss || boss->GetVictim() != bot;
}

bool TotCAnubSphereNeededTrigger::IsActive()
{
    ObjectGuid const sphere = AI_VALUE_REF(AnubarakState, "totc anubarak state").sphereToDrop;
    return !sphere.IsEmpty() && bot->GetTarget() != sphere;
}

bool TotCAnubAddTankTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    AnubarakState const& state = AI_VALUE_REF(AnubarakState, "totc anubarak state");
    if (state.looseBurrower.IsEmpty())
        return false;

    // Whoever holds Anub'arak stays on him.
    Creature* boss = GetLiveCreature(botAI, state.boss);
    return !boss || state.submerged || boss->GetVictim() != bot;
}

bool TotCAnubBurrowerPatchTrigger::IsActive()
{
    if (!IsHoldingTarget(botAI))
        return false;

    AnubarakState const& state = AI_VALUE_REF(AnubarakState, "totc anubarak state");
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || target->GetEntry() != NPC_NERUBIAN_BURROWER)
        return false;

    // A Burrower standing on Permafrost cannot dig in and come back at full health.
    Position const* patch = GetNearestPatch(state, bot->GetPosition());
    return patch && bot->GetExactDist2d(*patch) > PERMAFROST_HOLD_RANGE;
}

bool TotCAnubBurrowersTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    AnubarakState const& state = AI_VALUE_REF(AnubarakState, "totc anubarak state");
    if (state.burrower.IsEmpty() || !state.sphereToDrop.IsEmpty() || bot->GetTarget() == state.burrower)
        return false;

    return !HasLiveSkullMark(botAI);
}

bool TotCAnubPursuedTrigger::IsActive()
{
    return bot->HasAura(SPELL_PURSUED_BY_ANUBARAK);
}

bool TotCTwinsWrongEssenceTrigger::IsActive()
{
    return NeedsEssenceSwap(botAI);
}

bool TotCTwinsTankTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Creature* twin = GetAssignedTwin(botAI);
    return twin && twin->IsInCombat() && twin->GetVictim() != bot;
}

bool TotCTwinsCampTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Creature* twin = GetAssignedTwin(botAI);
    if (!twin || twin->GetVictim() != bot)
        return false;

    Position const& camp = twin->GetEntry() == NPC_FJOLA_LIGHTBANE ? TWINS_CAMP_FJOLA : TWINS_CAMP_EYDIS;
    return bot->GetExactDist2d(camp) > TWINS_CAMP_RANGE;
}

bool TotCTwinsTargetTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_TWINS))
        return false;

    ObjectGuid const target = AI_VALUE_REF(TwinsState, "totc twins state").damageTarget;
    if (target.IsEmpty() || bot->GetTarget() == target)
        return false;

    return !HasLiveSkullMark(botAI);
}

bool TotCChampionsPickUpTrigger::IsActive()
{
    ObjectGuid const guid = AI_VALUE_REF(ChampionsState, "totc champions state").kiteTarget;
    Creature* champion = GetLiveCreature(botAI, guid);
    return champion && (bot->GetTarget() != guid || champion->GetVictim() != bot);
}

bool TotCChampionsKiteTrigger::IsActive()
{
    ChampionsState const& state = AI_VALUE_REF(ChampionsState, "totc champions state");
    Creature* champion = GetLiveCreature(botAI, state.kiteTarget);
    if (!champion || champion->GetVictim() != bot)
        return false;

    return bot->GetExactDist2d(GetChampionKiteSpot(state.kiteSlot)) > CHAMPION_KITE_RANGE;
}

bool TotCChampionsFocusTrigger::IsActive()
{
    if (PlayerbotAI::IsHeal(bot))
        return false;

    ChampionsState const& state = AI_VALUE_REF(ChampionsState, "totc champions state");
    if (state.focus.IsEmpty() || !state.kiteTarget.IsEmpty() || bot->GetTarget() == state.focus)
        return false;

    return !HasLiveSkullMark(botAI);
}

bool TotCChampionsSpreadTrigger::IsActive()
{
    return AI_VALUE_REF(ChampionsState, "totc champions state").crowded;
}
