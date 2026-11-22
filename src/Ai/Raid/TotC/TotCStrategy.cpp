/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TotCStrategy.h"
#include "TotCMultipliers.h"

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
}

void RaidTotCStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new TotCGormokTankSwapMultiplier(botAI));
    multipliers.push_back(new TotCIcehowlChargeMultiplier(botAI));
}
