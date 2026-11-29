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
#include <vector>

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
constexpr uint32 NPC_INFERNAL_VOLCANO = 34813;
constexpr uint32 NPC_NETHER_PORTAL = 34825;
constexpr uint32 NPC_MISTRESS_OF_PAIN = 34826;
constexpr uint32 NPC_FJOLA_LIGHTBANE = 34497;
constexpr uint32 NPC_EYDIS_DARKBANE = 34496;
constexpr uint32 NPC_DARK_ESSENCE = 34567;  // the portals are creatures; talking to one swaps the essence
constexpr uint32 NPC_LIGHT_ESSENCE = 34568;
constexpr uint32 NPC_CONCENTRATED_LIGHT = 34630;
constexpr uint32 NPC_CONCENTRATED_DARKNESS = 34628;
constexpr uint32 NPC_ANUBARAK = 34564;
constexpr uint32 NPC_FROST_SPHERE = 34606;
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
constexpr uint32 SPELL_INCINERATE_FLESH = 66237;
constexpr uint32 SPELL_LEGION_FLAME = 66197;  // 2 s warning
constexpr uint32 SPELL_LEGION_FLAME_PERIODIC = 66199;  // 6 s, drops a flame patch every second
constexpr uint32 SPELL_MISTRESS_KISS_DEBUFF = 66334;
constexpr uint32 SPELL_LIGHT_ESSENCE = 65686;
constexpr uint32 SPELL_DARK_ESSENCE = 65684;
constexpr uint32 SPELL_SHIELD_OF_LIGHTS = 65858;
constexpr uint32 SPELL_SHIELD_OF_DARKNESS = 65874;
constexpr uint32 SPELL_LIGHT_TWINS_PACT = 65876;
constexpr uint32 SPELL_DARK_TWINS_PACT = 65875;
constexpr uint32 SPELL_LIGHT_VORTEX = 66046;
constexpr uint32 SPELL_TOUCH_OF_LIGHT = 65950;  // heroic; leaves when the player takes Light Essence
constexpr uint32 SPELL_TOUCH_OF_DARKNESS = 66001;  // heroic; leaves when the player takes Dark Essence
constexpr uint32 SPELL_SHADOW_STRIKE = 66134;
constexpr uint32 SPELL_PURSUED_BY_ANUBARAK = 67574;
constexpr uint32 SPELL_ANUBARAK_SUBMERGE = 65981;
constexpr uint32 SPELL_LEECHING_SWARM = 66118;
constexpr uint32 SPELL_PENETRATING_COLD = 66013;
constexpr uint32 SPELL_PERMAFROST_VISUAL = 65882;  // on a Frost Sphere that already fell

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
constexpr uint32 SPELL_CHAMPION_DIVINE_SHIELD = 66010;
constexpr uint32 SPELL_CHAMPION_ICE_BLOCK = 65802;
constexpr uint32 SPELL_CHAMPION_DISPERSION = 65544;
constexpr uint32 SPELL_CHAMPION_CLOAK_OF_SHADOWS = 65961;
constexpr uint32 SPELL_CHAMPION_DETERRENCE = 65871;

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
constexpr float WORM_BALANCE_MARGIN = 10.0f;  // health percent Acidmaw may run ahead of Dreadscale in heroic
constexpr float WORM_FRONT_RANGE = 22.0f;
constexpr float WORM_FRONT_ARC = static_cast<float>(M_PI) / 2.0f;
constexpr float WORM_FLANK_ANGLE = 2.0f * static_cast<float>(M_PI) / 3.0f;
constexpr float CHARGE_LANE_HALF_WIDTH = 16.0f;  // Trample hits anyone within 12 yd of Icehowl
constexpr float CHARGE_DODGE_DISTANCE = 19.0f;

constexpr float LEGION_FLAME_WALL_RADIUS = 40.0f;
constexpr float LEGION_FLAME_WALL_REACH = 36.0f;  // from here on the bot runs along the wall
constexpr float LEGION_FLAME_STEP = 12.0f;
constexpr uint32 INCINERATE_SPLIT_HEALERS = 3;  // with this many healers one of them stays on the tanks
constexpr float INCINERATE_TANK_HEALTH_FLOOR = 35.0f;

constexpr uint32 PERMAFROST_PATCHES_GROUND = 2;
constexpr uint32 PERMAFROST_PATCHES_SUBMERGED = 3;
constexpr uint32 PERMAFROST_PATCHES_HEROIC = 1;  // heroic never respawns its six spheres
constexpr float PERMAFROST_HOLD_RANGE = 3.0f;  // the patch is 6 yd wide; Burrowers stand a little off the tank
constexpr float PERMAFROST_PURSUED_OFFSET = 3.0f;
constexpr float PERMAFROST_ARRIVAL_RANGE = 1.5f;
constexpr float SPIKE_FLEE_DISTANCE = 15.0f;
constexpr float LEECHING_SWARM_HEAL_CEILING = 50.0f;
constexpr float LEECHING_SWARM_HEAL_CEILING_HEROIC = 30.0f;
constexpr float LEECHING_SWARM_PRIORITY_CEILING = 70.0f;  // tanks and Penetrating Cold targets

// Between the two portals next to where the twins land, about 22 yd from each.
Position const TWINS_CAMP_FJOLA = {560.9f, 165.0f, 394.6f};
Position const TWINS_CAMP_EYDIS = {566.9f, 165.0f, 394.6f};
constexpr float TWINS_CAMP_RANGE = 4.0f;
constexpr float ESSENCE_PORTAL_RANGE = 3.0f;

// Champions pick victims by closeness, low health and low armour, not by damage. A tank standing far from
// the raid with a melee champion on top of it keeps that champion; the two spots sit about 20 yd apart.
constexpr float CHAMPION_KITE_RADIUS = 35.0f;
constexpr float CHAMPION_KITE_ANGLE = static_cast<float>(M_PI) / 2.0f;  // north side of the arena
constexpr float CHAMPION_KITE_HALF_SPREAD = 0.3f;
constexpr float CHAMPION_KITE_RANGE = 3.0f;
constexpr uint32 CHAMPION_KITE_SLOTS = 2;  // at most two of Warrior, Retribution Paladin and Death Knight show up
constexpr float CHAMPION_SPREAD_DISTANCE = 10.0f;
constexpr float CHAMPION_CROWD_RANGE = 8.0f;  // most champion bursts need three players this close together
constexpr uint32 CHAMPION_CROWD_SIZE = 2;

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
constexpr uint32 CHAMPIONS_STATE_CHECK_INTERVAL = 1000;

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

struct JaraxxusState
{
    ObjectGuid boss;
    ObjectGuid priority;  // add every damage dealer should be on, empty while only the boss is up
    ObjectGuid looseAdd;  // add that is not hitting a tank
};

struct AnubarakState
{
    ObjectGuid boss;
    ObjectGuid spike;
    ObjectGuid burrower;       // Burrower every damage dealer should be on
    ObjectGuid looseBurrower;  // Burrower that is not hitting a tank
    ObjectGuid sphereToDrop;   // only set for the bots that shoot spheres down
    std::vector<Position> patches;
    GuidVector floatingSpheres;
    bool submerged = false;
    bool phase3 = false;
};

struct TwinsState
{
    ObjectGuid fjola;
    ObjectGuid eydis;
    ObjectGuid portal;         // portal this bot should use for the essence it wants
    ObjectGuid damageTarget;   // twin the damage dealers should be on
    uint32 wantedEssence = 0;  // SPELL_LIGHT_ESSENCE, SPELL_DARK_ESSENCE or nothing
};

struct ChampionsState
{
    ObjectGuid focus;       // champion this bot should kill now
    ObjectGuid kiteTarget;  // dangerous champion this tank drags away from the raid
    GuidVector kited;       // dangerous champions nobody else touches while other champions live
    uint32 kiteSlot = 0;
    bool crowded = false;   // a ranged bot or healer with too many players around it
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
bool IsTwinsPull(Player* bot);

uint32 DifficultySpell(Unit const* unit, uint32 spellId);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
bool IsCastingDifficultySpell(Unit const* unit, uint32 spellId);

bool IsInsideArena(float x, float y);
bool IsHoldingTarget(PlayerbotAI* botAI);
bool HasLiveSkullMark(PlayerbotAI* botAI);

Creature* GetLiveCreature(PlayerbotAI* botAI, ObjectGuid guid);
bool IsWormSubmerged(Unit const* worm);
bool IsWormMobile(Unit const* worm);
Creature* GetAssignedBeast(PlayerbotAI* botAI);
Creature* GetPriorityWorm(PlayerbotAI* botAI);
uint32 GetImpaleStacks(Unit const* unit);
bool GetChargeLine(PlayerbotAI* botAI, ChargeLine& line);
float GetChargeLaneOffset(Player* bot, ChargeLine const& line);

bool HasLegionFlame(Unit const* unit);
Position const* GetNearestPatch(AnubarakState const& state, Position const& from);

bool NeedsEssenceSwap(PlayerbotAI* botAI);
Creature* GetAssignedTwin(PlayerbotAI* botAI);

Position GetChampionKiteSpot(uint32 slot);

bool CastTaunt(PlayerbotAI* botAI, Unit* target);
bool CastInterrupt(PlayerbotAI* botAI, Unit* target);
bool CastOffensiveDispel(PlayerbotAI* botAI, Unit* target);
bool CastDirectHeal(PlayerbotAI* botAI, Unit* target);
}

#endif
