/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOTCSHARED_H
#define PLAYERBOTS_TOTCSHARED_H

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"
#include <cmath>

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace TrialOfTheCrusader
{
// Mirrors trial_of_the_crusader.h and the boss scripts in the core. Spell ids are the 10-man normal ones.
constexpr uint32 DATA_BEASTS = 0;
constexpr uint32 DATA_JARAXXUS = 1;
constexpr uint32 DATA_CHAMPIONS = 2;
constexpr uint32 DATA_TWINS = 3;
constexpr uint32 DATA_ANUBARAK = 4;
constexpr uint32 MAX_ENCOUNTERS = 5;
constexpr int32 ENCOUNTER_NONE = -1;

constexpr uint32 NPC_GORMOK = 34796;
constexpr uint32 NPC_SNOBOLD_VASSAL = 34800;
constexpr uint32 NPC_ACIDMAW = 35144;
constexpr uint32 NPC_DREADSCALE = 34799;
constexpr uint32 NPC_ICEHOWL = 34797;
constexpr uint32 NPC_FURIOUS_CHARGE_STALKER = 35062;
constexpr uint32 NPC_SLIME_POOL = 35176;
constexpr uint32 NPC_JARAXXUS = 34780;
constexpr uint32 NPC_FELFLAME_INFERNAL = 34815;
constexpr uint32 NPC_FJOLA_LIGHTBANE = 34497;
constexpr uint32 NPC_EYDIS_DARKBANE = 34496;
constexpr uint32 NPC_CONCENTRATED_LIGHT = 34630;
constexpr uint32 NPC_CONCENTRATED_DARKNESS = 34628;
constexpr uint32 NPC_NERUBIAN_BURROWER = 34607;
constexpr uint32 NPC_ANUBARAK_SPIKE = 34660;

constexpr uint32 DISPLAY_ACIDMAW_MOBILE = 29816;
constexpr uint32 DISPLAY_DREADSCALE_MOBILE = 24564;
constexpr uint32 DISPLAY_INVISIBLE = 11686;  // an orb that already burst keeps existing for 1.5 s

constexpr uint32 SPELL_IMPALE = 66331;
constexpr uint32 SPELL_PARALYTIC_TOXIN = 66823;
constexpr uint32 SPELL_BURNING_BILE = 66869;
constexpr uint32 SPELL_ACIDIC_SPEW = 66818;
constexpr uint32 SPELL_MOLTEN_SPEW = 66821;
constexpr uint32 SPELL_SUBMERGE_STATIONARY = 66936;
constexpr uint32 SPELL_SUBMERGE_MOBILE = 66948;
constexpr uint32 SPELL_SLIME_POOL_AURA = 66882;
constexpr uint32 SPELL_FEL_FIREBALL = 66532;
constexpr uint32 SPELL_NETHER_POWER = 66228;
constexpr uint32 SPELL_FEL_INFERNO = 66495;
constexpr uint32 SPELL_LIGHT_ESSENCE = 65686;
constexpr uint32 SPELL_DARK_ESSENCE = 65684;
constexpr uint32 SPELL_SHIELD_OF_LIGHTS = 65858;
constexpr uint32 SPELL_SHIELD_OF_DARKNESS = 65874;
constexpr uint32 SPELL_LIGHT_TWINS_PACT = 65876;
constexpr uint32 SPELL_DARK_TWINS_PACT = 65875;
constexpr uint32 SPELL_SHADOW_STRIKE = 66134;
constexpr uint32 SPELL_PURSUED_BY_ANUBARAK = 67574;

constexpr uint32 SPELL_CHAMPION_NOURISH = 66066;
constexpr uint32 SPELL_CHAMPION_REGROWTH = 66067;
constexpr uint32 SPELL_CHAMPION_TRANQUILITY = 66086;
constexpr uint32 SPELL_CHAMPION_HEALING_WAVE = 66055;
constexpr uint32 SPELL_CHAMPION_FLASH_OF_LIGHT = 66113;
constexpr uint32 SPELL_CHAMPION_HOLY_LIGHT = 66112;
constexpr uint32 SPELL_CHAMPION_FLASH_HEAL = 66104;
constexpr uint32 SPELL_CHAMPION_POLYMORPH = 65801;
constexpr uint32 SPELL_CHAMPION_FEAR = 65809;
constexpr uint32 SPELL_CHAMPION_HEX = 66054;
constexpr uint32 SPELL_CHAMPION_CYCLONE = 65859;
constexpr uint32 SPELL_CHAMPION_MANA_BURN = 66100;
constexpr uint32 SPELL_CHAMPION_HELLFIRE = 65816;
constexpr uint32 SPELL_CHAMPION_BLADESTORM = 65947;
constexpr uint32 SPELL_CHAMPION_BLOODLUST = 65980;
constexpr uint32 SPELL_CHAMPION_HEROISM = 65983;
constexpr uint32 SPELL_CHAMPION_HAND_OF_PROTECTION = 66009;
constexpr uint32 SPELL_CHAMPION_AVENGING_WRATH = 66011;
constexpr uint32 SPELL_CHAMPION_HAND_OF_FREEDOM = 68757;
constexpr uint32 SPELL_CHAMPION_POWER_WORD_SHIELD = 66099;
constexpr uint32 SPELL_CHAMPION_EARTH_SHIELD = 66063;

Position const ARENA_CENTER = {563.673f, 139.571f, 393.837f};
constexpr float ARENA_SAFE_RADIUS = 44.0f;  // orbs ride a 47 yd ring; the wall is a little further out
constexpr float ARENA_FLOOR_MIN_Z = 300.0f;  // Anub'arak's cavern lies at z = 142

constexpr uint32 IMPALE_SWAP_STACKS = 3;
constexpr uint32 IMPALE_SWAP_STACKS_HEROIC = 2;
constexpr float GORMOK_STOMP_RANGE = 21.0f;  // Staggering Stomp locks casters out within 20 yd
constexpr float GORMOK_RANGED_DISTANCE = 24.0f;
constexpr float CLEANSE_RANGE = 6.0f;  // a Burning Bile pulse reaches 10 yd
constexpr float CLEANSE_APPROACH = 4.0f;
constexpr float BILE_SPREAD_DISTANCE = 11.0f;
constexpr float WORM_FRONT_RANGE = 22.0f;
constexpr float WORM_FRONT_ARC = static_cast<float>(M_PI) / 2.0f;
constexpr float WORM_FLANK_ANGLE = 2.0f * static_cast<float>(M_PI) / 3.0f;
constexpr float CHARGE_LANE_HALF_WIDTH = 16.0f;  // Trample hits anyone within 12 yd of Icehowl
constexpr float CHARGE_DODGE_DISTANCE = 19.0f;

constexpr float SLIME_POOL_BASE_RADIUS = 30.0f;
constexpr float SLIME_POOL_MARGIN = 3.0f;
constexpr float FEL_INFERNO_RADIUS = 15.0f;
constexpr float FEL_INFERNO_MARGIN = 2.0f;
constexpr float ORB_BURST_RADIUS = 6.0f;
constexpr float ORB_MARGIN = 2.0f;
constexpr float SPIKE_RADIUS = 6.0f;
constexpr float SPIKE_MARGIN = 3.0f;
constexpr float CHAMPION_AOE_RADIUS = 8.0f;
constexpr float CHAMPION_AOE_MARGIN = 3.0f;

constexpr uint32 VALUE_CHECK_INTERVAL = 500;
constexpr uint32 BEASTS_STATE_CHECK_INTERVAL = 250;

struct Hazard
{
    Position position;
    float radius = 0.0f;
    float margin = 0.0f;
};

struct BeastsState
{
    ObjectGuid gormok;
    ObjectGuid acidmaw;
    ObjectGuid dreadscale;
    ObjectGuid icehowl;
    ObjectGuid chargeStalker;
};

// Line Icehowl is about to run along, as a point on it and a unit direction.
struct ChargeLine
{
    float x = 0.0f;
    float y = 0.0f;
    float dirX = 0.0f;
    float dirY = 0.0f;
};

int32 GetActiveEncounter(Player* bot);

uint32 DifficultySpell(Unit const* unit, uint32 spellId);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
bool IsCastingDifficultySpell(Unit const* unit, uint32 spellId);

bool IsHoldingTarget(PlayerbotAI* botAI);
bool HasLiveSkullMark(PlayerbotAI* botAI);

Creature* GetLiveCreature(PlayerbotAI* botAI, ObjectGuid guid);
bool IsWormSubmerged(Unit const* worm);
bool IsWormMobile(Unit const* worm);
Creature* GetAssignedWorm(PlayerbotAI* botAI);
Creature* GetPriorityWorm(PlayerbotAI* botAI);
uint32 GetImpaleStacks(Unit const* unit);
bool GetChargeLine(PlayerbotAI* botAI, ChargeLine& line);
float GetChargeLaneOffset(Player* bot, ChargeLine const& line);

bool CastTaunt(PlayerbotAI* botAI, Unit* target);
bool CastInterrupt(PlayerbotAI* botAI, Unit* target);
bool CastOffensiveDispel(PlayerbotAI* botAI, Unit* target);
}

#endif
