/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOTCACTIONCONTEXT_H
#define PLAYERBOTS_TOTCACTIONCONTEXT_H

#include "Action.h"
#include "NamedObjectContext.h"
#include "TotCActions.h"

class RaidTotCActionContext : public NamedObjectContext<Action>
{
public:
    RaidTotCActionContext()
    {
        creators["totc avoid hazard"] = &RaidTotCActionContext::totc_avoid_hazard;
        creators["totc interrupt"] = &RaidTotCActionContext::totc_interrupt;
        creators["totc offensive dispel"] = &RaidTotCActionContext::totc_offensive_dispel;
        creators["totc gormok taunt"] = &RaidTotCActionContext::totc_gormok_taunt;
        creators["totc attack snobold"] = &RaidTotCActionContext::totc_attack_snobold;
        creators["totc gormok keep range"] = &RaidTotCActionContext::totc_gormok_keep_range;
        creators["totc move to cleanse"] = &RaidTotCActionContext::totc_move_to_cleanse;
        creators["totc bile move away"] = &RaidTotCActionContext::totc_bile_move_away;
        creators["totc worm tank"] = &RaidTotCActionContext::totc_worm_tank;
        creators["totc worm avoid front"] = &RaidTotCActionContext::totc_worm_avoid_front;
        creators["totc attack worm"] = &RaidTotCActionContext::totc_attack_worm;
        creators["totc icehowl dodge"] = &RaidTotCActionContext::totc_icehowl_dodge;
        creators["totc legion flame run"] = &RaidTotCActionContext::totc_legion_flame_run;
        creators["totc heal incinerate"] = &RaidTotCActionContext::totc_heal_incinerate;
        creators["totc attack jaraxxus add"] = &RaidTotCActionContext::totc_attack_jaraxxus_add;
        creators["totc jaraxxus add tank"] = &RaidTotCActionContext::totc_jaraxxus_add_tank;
        creators["totc anub drop sphere"] = &RaidTotCActionContext::totc_anub_drop_sphere;
        creators["totc anub add tank"] = &RaidTotCActionContext::totc_anub_add_tank;
        creators["totc anub move to permafrost"] = &RaidTotCActionContext::totc_anub_move_to_permafrost;
        creators["totc attack burrower"] = &RaidTotCActionContext::totc_attack_burrower;
        creators["totc anub run to permafrost"] = &RaidTotCActionContext::totc_anub_run_to_permafrost;
        creators["totc twins take essence"] = &RaidTotCActionContext::totc_twins_take_essence;
        creators["totc twins tank"] = &RaidTotCActionContext::totc_twins_tank;
        creators["totc twins tank position"] = &RaidTotCActionContext::totc_twins_tank_position;
        creators["totc attack twin"] = &RaidTotCActionContext::totc_attack_twin;
        creators["totc champions pick up"] = &RaidTotCActionContext::totc_champions_pick_up;
        creators["totc champions kite"] = &RaidTotCActionContext::totc_champions_kite;
        creators["totc attack champion"] = &RaidTotCActionContext::totc_attack_champion;
        creators["totc champions spread"] = &RaidTotCActionContext::totc_champions_spread;
    }

private:
    static Action* totc_avoid_hazard(PlayerbotAI* botAI) { return new TotCAvoidHazardAction(botAI); }
    static Action* totc_interrupt(PlayerbotAI* botAI) { return new TotCInterruptAction(botAI); }
    static Action* totc_offensive_dispel(PlayerbotAI* botAI) { return new TotCOffensiveDispelAction(botAI); }
    static Action* totc_gormok_taunt(PlayerbotAI* botAI) { return new TotCGormokTauntAction(botAI); }
    static Action* totc_attack_snobold(PlayerbotAI* botAI) { return new TotCAttackSnoboldAction(botAI); }
    static Action* totc_gormok_keep_range(PlayerbotAI* botAI) { return new TotCGormokKeepRangeAction(botAI); }
    static Action* totc_move_to_cleanse(PlayerbotAI* botAI) { return new TotCMoveToCleanseAction(botAI); }
    static Action* totc_bile_move_away(PlayerbotAI* botAI) { return new TotCBileMoveAwayAction(botAI); }
    static Action* totc_worm_tank(PlayerbotAI* botAI) { return new TotCWormTankAction(botAI); }
    static Action* totc_worm_avoid_front(PlayerbotAI* botAI) { return new TotCWormAvoidFrontAction(botAI); }
    static Action* totc_attack_worm(PlayerbotAI* botAI) { return new TotCAttackWormAction(botAI); }
    static Action* totc_icehowl_dodge(PlayerbotAI* botAI) { return new TotCIcehowlDodgeAction(botAI); }
    static Action* totc_legion_flame_run(PlayerbotAI* botAI) { return new TotCLegionFlameRunAction(botAI); }
    static Action* totc_heal_incinerate(PlayerbotAI* botAI) { return new TotCHealIncinerateAction(botAI); }
    static Action* totc_attack_jaraxxus_add(PlayerbotAI* botAI) { return new TotCAttackJaraxxusAddAction(botAI); }
    static Action* totc_jaraxxus_add_tank(PlayerbotAI* botAI) { return new TotCJaraxxusAddTankAction(botAI); }
    static Action* totc_anub_drop_sphere(PlayerbotAI* botAI) { return new TotCAnubDropSphereAction(botAI); }
    static Action* totc_anub_add_tank(PlayerbotAI* botAI) { return new TotCAnubAddTankAction(botAI); }
    static Action* totc_anub_move_to_permafrost(PlayerbotAI* botAI)
    {
        return new TotCAnubMoveToPermafrostAction(botAI);
    }
    static Action* totc_attack_burrower(PlayerbotAI* botAI) { return new TotCAttackBurrowerAction(botAI); }
    static Action* totc_anub_run_to_permafrost(PlayerbotAI* botAI) { return new TotCAnubRunToPermafrostAction(botAI); }
    static Action* totc_twins_take_essence(PlayerbotAI* botAI) { return new TotCTwinsTakeEssenceAction(botAI); }
    static Action* totc_twins_tank(PlayerbotAI* botAI) { return new TotCTwinsTankAction(botAI); }
    static Action* totc_twins_tank_position(PlayerbotAI* botAI) { return new TotCTwinsTankPositionAction(botAI); }
    static Action* totc_attack_twin(PlayerbotAI* botAI) { return new TotCAttackTwinAction(botAI); }
    static Action* totc_champions_pick_up(PlayerbotAI* botAI) { return new TotCChampionsPickUpAction(botAI); }
    static Action* totc_champions_kite(PlayerbotAI* botAI) { return new TotCChampionsKiteAction(botAI); }
    static Action* totc_attack_champion(PlayerbotAI* botAI) { return new TotCAttackChampionAction(botAI); }
    static Action* totc_champions_spread(PlayerbotAI* botAI) { return new TotCChampionsSpreadAction(botAI); }
};

#endif
