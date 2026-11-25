/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TotCStrategy.h"
#include "TotCMultipliers.h"
#include "Playerbots.h"
#include "TotCShared.h"

void RaidTotCStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("totc in hazard", {
        NextAction("totc avoid hazard", ACTION_EMERGENCY + 1) }));

    triggers.push_back(new TriggerNode("totc interrupt target", {
        NextAction("totc interrupt", ACTION_RAID + 8) }));

    triggers.push_back(new TriggerNode("totc dispel target", {
        NextAction("totc offensive dispel", ACTION_RAID + 4) }));

    triggers.push_back(new TriggerNode("totc icehowl charge", {
        NextAction("totc icehowl dodge", ACTION_EMERGENCY + 5) }));

    triggers.push_back(new TriggerNode("totc toxin needs bile", {
        NextAction("totc move to cleanse", ACTION_EMERGENCY + 2) }));

    triggers.push_back(new TriggerNode("totc gormok tank swap", {
        NextAction("totc gormok taunt", ACTION_RAID + 7) }));

    triggers.push_back(new TriggerNode("totc bile can cleanse", {
        NextAction("totc move to cleanse", ACTION_RAID + 7) }));

    triggers.push_back(new TriggerNode("totc snobold on player", {
        NextAction("totc attack snobold", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc worm tank", {
        NextAction("totc worm tank", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc bile crowded", {
        NextAction("totc bile move away", ACTION_RAID + 5) }));

    triggers.push_back(new TriggerNode("totc worm front", {
        NextAction("totc worm avoid front", ACTION_RAID + 5) }));

    triggers.push_back(new TriggerNode("totc worm priority", {
        NextAction("totc attack worm", ACTION_RAID + 4) }));

    triggers.push_back(new TriggerNode("totc gormok ranged range", {
        NextAction("totc gormok keep range", ACTION_RAID + 3) }));

    triggers.push_back(new TriggerNode("totc legion flame", {
        NextAction("totc legion flame run", ACTION_EMERGENCY + 4) }));

    triggers.push_back(new TriggerNode("totc incinerate flesh", {
        NextAction("totc heal incinerate", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc jaraxxus add tank", {
        NextAction("totc jaraxxus add tank", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc jaraxxus adds", {
        NextAction("totc attack jaraxxus add", ACTION_RAID + 5) }));

    triggers.push_back(new TriggerNode("totc anub pursued", {
        NextAction("totc anub run to permafrost", ACTION_EMERGENCY + 5) }));

    triggers.push_back(new TriggerNode("totc anub add tank", {
        NextAction("totc anub add tank", ACTION_RAID + 7) }));

    triggers.push_back(new TriggerNode("totc anub sphere needed", {
        NextAction("totc anub drop sphere", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc anub burrower patch", {
        NextAction("totc anub move to permafrost", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc anub burrowers", {
        NextAction("totc attack burrower", ACTION_RAID + 5) }));

    triggers.push_back(new TriggerNode("totc twins wrong essence", {
        NextAction("totc twins take essence", ACTION_EMERGENCY + 4) }));

    triggers.push_back(new TriggerNode("totc twins tank", {
        NextAction("totc twins tank", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc twins target", {
        NextAction("totc attack twin", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc twins camp", {
        NextAction("totc twins tank position", ACTION_RAID + 5) }));

    triggers.push_back(new TriggerNode("totc champions pick up", {
        NextAction("totc champions pick up", ACTION_RAID + 7) }));

    triggers.push_back(new TriggerNode("totc champions kite", {
        NextAction("totc champions kite", ACTION_RAID + 6) }));

    triggers.push_back(new TriggerNode("totc champions focus", {
        NextAction("totc attack champion", ACTION_RAID + 5) }));

    triggers.push_back(new TriggerNode("totc champions spread", {
        NextAction("totc champions spread", ACTION_RAID + 3) }));
}

void RaidTotCStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new TotCGormokTankSwapMultiplier(botAI));
    multipliers.push_back(new TotCIcehowlChargeMultiplier(botAI));
    multipliers.push_back(new TotCLegionFlameMultiplier(botAI));
    multipliers.push_back(new TotCMistressKissMultiplier(botAI));
    multipliers.push_back(new TotCAnubPursuedMultiplier(botAI));
    multipliers.push_back(new TotCAnubTargetMultiplier(botAI));
    multipliers.push_back(new TotCLeechingSwarmMultiplier(botAI));
    multipliers.push_back(new TotCTwinsEssenceMultiplier(botAI));
    multipliers.push_back(new TotCChampionsKiteMultiplier(botAI));
}

void RaidTotCStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType /*type*/)
{
    // Frost Spheres only come down on purpose: heroic has six of them for the whole fight.
    AiObjectContext* context = botAI->GetAiObjectContext();
    GuidVector const& spheres =
        AI_VALUE_REF(TrialOfTheCrusader::AnubarakState, "totc anubarak state").floatingSpheres;
    exclusions.insert(spheres.begin(), spheres.end());

    // Champions being kited are left to their tanks until the rest of the team is dead.
    TrialOfTheCrusader::ChampionsState const& champions =
        AI_VALUE_REF(TrialOfTheCrusader::ChampionsState, "totc champions state");
    if (champions.kiteTarget.IsEmpty())
        exclusions.insert(champions.kited.begin(), champions.kited.end());
}
