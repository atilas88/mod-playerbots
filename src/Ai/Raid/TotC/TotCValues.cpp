/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Group.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "TotCShared.h"
#include "TotCValueContext.h"
#include "Unit.h"
#include "Vehicle.h"

using namespace TrialOfTheCrusader;

namespace
{
struct InterruptSpell
{
    uint32 encounter;
    uint32 spellId;
    uint32 shieldAura;  // the cast cannot be interrupted while the caster holds this aura
    uint8 priority;
};

struct DispelAura
{
    uint32 encounter;
    uint32 spellId;
    uint8 priority;
};

constexpr uint8 PRIORITY_LOW = 1;
constexpr uint8 PRIORITY_MEDIUM = 2;
constexpr uint8 PRIORITY_HIGH = 3;

constexpr InterruptSpell INTERRUPT_SPELLS[] = {
    {DATA_JARAXXUS, SPELL_FEL_FIREBALL, 0, PRIORITY_HIGH},
    {DATA_ANUBARAK, SPELL_SHADOW_STRIKE, 0, PRIORITY_HIGH},
    {DATA_TWINS, SPELL_LIGHT_TWINS_PACT, SPELL_SHIELD_OF_LIGHTS, PRIORITY_HIGH},
    {DATA_TWINS, SPELL_DARK_TWINS_PACT, SPELL_SHIELD_OF_DARKNESS, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_TRANQUILITY, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_NOURISH, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_REGROWTH, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HEALING_WAVE, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_FLASH_OF_LIGHT, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HOLY_LIGHT, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_FLASH_HEAL, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_POLYMORPH, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_FEAR, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HEX, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_CYCLONE, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_MANA_BURN, 0, PRIORITY_LOW},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HELLFIRE, 0, PRIORITY_LOW},
};

constexpr DispelAura DISPEL_AURAS[] = {
    {DATA_JARAXXUS, SPELL_NETHER_POWER, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_BLOODLUST, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HEROISM, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HAND_OF_PROTECTION, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_AVENGING_WRATH, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HAND_OF_FREEDOM, PRIORITY_LOW},
    {DATA_CHAMPIONS, SPELL_CHAMPION_POWER_WORD_SHIELD, PRIORITY_LOW},
    {DATA_CHAMPIONS, SPELL_CHAMPION_EARTH_SHIELD, PRIORITY_LOW},
};

uint8 GetInterruptPriority(Unit* unit, uint32 encounter)
{
    if (!unit->HasUnitState(UNIT_STATE_CASTING))
        return 0;

    uint8 best = 0;
    for (InterruptSpell const& entry : INTERRUPT_SPELLS)
    {
        if (entry.encounter != encounter || entry.priority <= best)
            continue;

        if (!IsCastingDifficultySpell(unit, entry.spellId))
            continue;

        if (entry.shieldAura && HasDifficultyAura(unit, entry.shieldAura))
            continue;

        best = entry.priority;
    }

    return best;
}

uint8 GetDispelPriority(Unit* unit, uint32 encounter)
{
    uint8 best = 0;
    for (DispelAura const& entry : DISPEL_AURAS)
    {
        if (entry.encounter == encounter && entry.priority > best && HasDifficultyAura(unit, entry.spellId))
            best = entry.priority;
    }

    return best;
}

float GetSlimePoolRadius(Unit* pool)
{
    Aura const* aura = pool->GetAura(SPELL_SLIME_POOL_AURA);
    if (!aura)
        return 0.0f;

    // The core scales the tick radius with the tick number: ((tick / 60) * 0.9 + 0.1) * 2 / 3 of the base.
    float const ticks = static_cast<float>(aura->GetMaxDuration() - aura->GetDuration()) / IN_MILLISECONDS + 1.0f;
    return SLIME_POOL_BASE_RADIUS * ((ticks / 60.0f) * 0.9f + 0.1f) * 2.0f / 3.0f;
}

bool GetHazard(Player* bot, Unit* unit, uint32 encounter, Hazard& hazard)
{
    switch (encounter)
    {
        case DATA_BEASTS:
            if (unit->GetEntry() != NPC_SLIME_POOL)
                return false;
            hazard.radius = GetSlimePoolRadius(unit);
            hazard.margin = SLIME_POOL_MARGIN;
            break;
        case DATA_JARAXXUS:
            if (unit->GetEntry() != NPC_FELFLAME_INFERNAL || !HasDifficultyAura(unit, SPELL_FEL_INFERNO))
                return false;
            hazard.radius = FEL_INFERNO_RADIUS;
            hazard.margin = FEL_INFERNO_MARGIN;
            break;
        case DATA_CHAMPIONS:
            if (!HasDifficultyAura(unit, SPELL_CHAMPION_BLADESTORM) &&
                !IsCastingDifficultySpell(unit, SPELL_CHAMPION_HELLFIRE))
                return false;
            hazard.radius = CHAMPION_AOE_RADIUS;
            hazard.margin = CHAMPION_AOE_MARGIN;
            break;
        case DATA_TWINS:
        {
            uint32 absorbingEssence = 0;
            if (unit->GetEntry() == NPC_CONCENTRATED_LIGHT)
                absorbingEssence = SPELL_LIGHT_ESSENCE;
            else if (unit->GetEntry() == NPC_CONCENTRATED_DARKNESS)
                absorbingEssence = SPELL_DARK_ESSENCE;
            else
                return false;

            if (unit->GetDisplayId() == DISPLAY_INVISIBLE || HasDifficultyAura(bot, absorbingEssence))
                return false;
            hazard.radius = ORB_BURST_RADIUS;
            hazard.margin = ORB_MARGIN;
            break;
        }
        case DATA_ANUBARAK:
            if (unit->GetEntry() != NPC_ANUBARAK_SPIKE || bot->HasAura(SPELL_PURSUED_BY_ANUBARAK))
                return false;
            hazard.radius = SPIKE_RADIUS;
            hazard.margin = SPIKE_MARGIN;
            break;
        default:
            return false;
    }

    if (hazard.radius <= 0.0f)
        return false;

    hazard.position = unit->GetPosition();
    return true;
}
}

std::vector<Hazard> TotCHazardsValue::Calculate()
{
    std::vector<Hazard> hazards;
    int32 const encounter = GetActiveEncounter(bot);
    if (encounter == ENCOUNTER_NONE)
        return hazards;

    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        Hazard hazard;
        if (GetHazard(bot, unit, static_cast<uint32>(encounter), hazard))
            hazards.push_back(hazard);
    }

    return hazards;
}

ObjectGuid TotCInterruptTargetValue::Calculate()
{
    int32 const encounter = GetActiveEncounter(bot);
    if (encounter == ENCOUNTER_NONE)
        return ObjectGuid::Empty;

    Unit* best = nullptr;
    uint8 bestPriority = 0;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "possible targets"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        uint8 const priority = GetInterruptPriority(unit, static_cast<uint32>(encounter));
        if (!priority || priority < bestPriority)
            continue;

        if (priority > bestPriority || unit->GetGUID() < best->GetGUID())
        {
            best = unit;
            bestPriority = priority;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

ObjectGuid TotCDispelTargetValue::Calculate()
{
    int32 const encounter = GetActiveEncounter(bot);
    if (encounter != static_cast<int32>(DATA_JARAXXUS) && encounter != static_cast<int32>(DATA_CHAMPIONS))
        return ObjectGuid::Empty;

    Unit* best = nullptr;
    uint8 bestPriority = 0;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "possible targets"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        uint8 const priority = GetDispelPriority(unit, static_cast<uint32>(encounter));
        if (!priority || priority < bestPriority)
            continue;

        if (priority > bestPriority || unit->GetGUID() < best->GetGUID())
        {
            best = unit;
            bestPriority = priority;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

BeastsState TotCBeastsStateValue::Calculate()
{
    BeastsState state;
    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return state;

    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        switch (unit->GetEntry())
        {
            case NPC_GORMOK:
                state.gormok = guid;
                break;
            case NPC_ACIDMAW:
                state.acidmaw = guid;
                break;
            case NPC_DREADSCALE:
                state.dreadscale = guid;
                break;
            case NPC_ICEHOWL:
                state.icehowl = guid;
                break;
            case NPC_FURIOUS_CHARGE_STALKER:
                state.chargeStalker = guid;
                break;
            default:
                break;
        }
    }

    return state;
}

ObjectGuid TotCSnoboldTargetValue::Calculate()
{
    Group* group = bot->GetGroup();
    if (!group || GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return ObjectGuid::Empty;

    Unit* best = nullptr;
    bool bestOnHealer = false;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        // The instance turns every player into a vehicle so a Snobold can ride on their back.
        Vehicle* kit = member->GetVehicleKit();
        if (!kit)
            continue;

        Unit* snobold = kit->GetPassenger(0);
        if (!snobold || !snobold->IsAlive() || snobold->GetEntry() != NPC_SNOBOLD_VASSAL)
            continue;

        bool const onHealer = PlayerbotAI::IsHeal(member);
        if (!best || (onHealer && !bestOnHealer) ||
            (onHealer == bestOnHealer && snobold->GetGUID() < best->GetGUID()))
        {
            best = snobold;
            bestOnHealer = onHealer;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

ObjectGuid TotCCleansePartnerValue::Calculate()
{
    Group* group = bot->GetGroup();
    if (!group || GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return ObjectGuid::Empty;

    bool const hasToxin = HasDifficultyAura(bot, SPELL_PARALYTIC_TOXIN);
    bool const hasBile = bot->HasAura(SPELL_BURNING_BILE);
    if (hasToxin == hasBile)
        return ObjectGuid::Empty;

    Player* best = nullptr;
    float bestScore = 0.0f;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || member == bot || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        float score = 0.0f;
        if (hasToxin)
        {
            if (!member->HasAura(SPELL_BURNING_BILE))
                continue;
            score = bot->GetExactDist2d(member);
        }
        else
        {
            // The toxin paralyses once it has ticked long enough, so the oldest one goes first.
            Aura const* toxin = member->GetAura(DifficultySpell(member, SPELL_PARALYTIC_TOXIN));
            if (!toxin)
                continue;
            score = static_cast<float>(toxin->GetDuration());
        }

        if (!best || score < bestScore)
        {
            best = member;
            bestScore = score;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

bool TotCBileCrowdedValue::Calculate()
{
    Group* group = bot->GetGroup();
    if (!group || !bot->HasAura(SPELL_BURNING_BILE) || HasDifficultyAura(bot, SPELL_PARALYTIC_TOXIN))
        return false;

    if (!AI_VALUE(ObjectGuid, "totc cleanse partner").IsEmpty())
        return false;

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || member == bot || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        if (bot->GetExactDist2d(member) < BILE_SPREAD_DISTANCE)
            return true;
    }

    return false;
}
