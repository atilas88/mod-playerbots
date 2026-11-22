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
};

#endif
