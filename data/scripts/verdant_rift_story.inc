@ ---------------------------------------------------------------------------=
@ POKEMON VERDANT RIFT: THE SHATTERED MERIDIAN (Non-Linear Story & Side Quests)
@ ---------------------------------------------------------------------------=

@ ----------------------------------------------------------------------------
@ 1. RIFT COMPASS BRIEFING (Granted in Prof. Lyra's Lab upon getting Pokedex)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_GrantRiftCompass::
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_RIFT_COMPASS_UNLOCKED
	setflag FLAG_RIFT_COMPASS_FLY
	setflag FLAG_EXP_SHARE_ENABLED
	setflag FLAG_SYS_B_DASH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_HAS_MATCH_CALL
	giveitem ITEM_EXP_SHARE
	playfanfare MUS_OBTAIN_ITEM
	msgbox VerdantRift_Text_ReceivedRiftCompass, MSGBOX_DEFAULT
	waitfanfare
	msgbox VerdantRift_Text_LyraOpenWorldBriefing, MSGBOX_DEFAULT
	return

VerdantRift_Text_ReceivedRiftCompass:
	.string "{PLAYER} received the RIFT COMPASS\n"
	.string "and the EXP. SHARE from PROF. LYRA!\p"
	.string "All Field Traversal Moves (CUT, SURF,\n"
	.string "ROCK SMASH, STRENGTH, DIVE, FLY) are\l"
	.string "now unlocked without needing HM slots!\p"
	.string "Press R on the Map to FLY anywhere\n"
	.string "you have visited!$"

VerdantRift_Text_LyraOpenWorldBriefing:
	.string "PROF. LYRA: Listen closely, {PLAYER}.\n"
	.string "The SOLARA MERIDIAN is wide open.\p"
	.string "You have THREE intertwined paths you\n"
	.string "can tackle in ANY order:\p"
	.string "1. THE OPEN LEAGUE: All 8 GYMS scale\n"
	.string "dynamically to your badge count!\p"
	.string "2. THE 4 RIFT SHRINES: Visit GRANITE\n"
	.string "CAVE, METEOR FALLS, MT. PYRE, and\l"
	.string "the CAVE OF ORIGIN.\p"
	.string "TEAM PRISM and the MERIDIAN WARDENS\n"
	.string "clash there. Your CHOICES will shape\l"
	.string "which LEGENDARY awakens at the end!\p"
	.string "3. THE 5 RIFT TITANS: Paradox bosses\n"
	.string "lurk in PETALBURG WOODS, the DESERT,\l"
	.string "METEOR FALLS, SCORCHED SLAB, and\l"
	.string "SHOAL CAVE.\p"
	.string "Check my LAB TERMINAL anytime to see\n"
	.string "your Faction Alignment and progress!$"

@ ----------------------------------------------------------------------------
@ 2. LAB RIFT TERMINAL (Live Progress & Faction Alignment Tracker)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_RiftTerminal::
	lock
	msgbox VerdantRift_Text_TerminalHeader, MSGBOX_DEFAULT
	buffernumberstring STR_VAR_1, VAR_SHRINES_CLEARED
	buffernumberstring STR_VAR_2, VAR_TITANS_CLEARED
	msgbox VerdantRift_Text_TerminalCounts, MSGBOX_DEFAULT
	buffernumberstring STR_VAR_1, VAR_PRISM_AFFINITY
	buffernumberstring STR_VAR_2, VAR_WARDEN_AFFINITY
	buffernumberstring STR_VAR_3, VAR_COEXIST_AFFINITY
	msgbox VerdantRift_Text_TerminalAlignment, MSGBOX_DEFAULT
	msgbox VerdantRift_Text_TerminalHints, MSGBOX_DEFAULT
	release
	end

VerdantRift_Text_TerminalHeader:
	.string "--- MERIDIAN RIFT TERMINAL ---\n"
	.string "Scanning {PLAYER}'s RIFT COMPASS...$"

VerdantRift_Text_TerminalCounts:
	.string "Rift Shrines Resolved: {STR_VAR_1} / 4\n"
	.string "Rift Titans Calmed:    {STR_VAR_2} / 5$"

VerdantRift_Text_TerminalAlignment:
	.string "FACTION ALIGNMENT TELEMETRY:\n"
	.string "Team Prism: {STR_VAR_1} / Wardens: {STR_VAR_2}\l"
	.string "Third Path (Coexistence): {STR_VAR_3}$"

VerdantRift_Text_TerminalHints:
	.string "SHRINE SIGNALS:\n"
	.string "- WEST: Granite Cave Deep Room\l"
	.string "- NORTH: Meteor Falls Cavern\p"
	.string "- EAST: Mt. Pyre Summit\n"
	.string "- CLIMAX: Cave of Origin B1F\p"
	.string "TITAN SIGNALS: Scorched Slab,\n"
	.string "Shoal Cave Ice Room, Desert Ruins.$"

@ ----------------------------------------------------------------------------
@ 3. SHARED 3-WAY FACTION CHOICE SUBROUTINE
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_FactionChoice::
	msgbox VerdantRift_Text_AskPrismOrOther, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, VerdantRift_EventScript_ChosePrism
	msgbox VerdantRift_Text_AskWardenOrCoexist, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, VerdantRift_EventScript_ChoseWarden
	addvar VAR_COEXIST_AFFINITY, 1
	msgbox VerdantRift_Text_OutcomeCoexist, MSGBOX_DEFAULT
	return

VerdantRift_EventScript_ChosePrism::
	addvar VAR_PRISM_AFFINITY, 1
	msgbox VerdantRift_Text_OutcomePrism, MSGBOX_DEFAULT
	return

VerdantRift_EventScript_ChoseWarden::
	addvar VAR_WARDEN_AFFINITY, 1
	msgbox VerdantRift_Text_OutcomeWarden, MSGBOX_DEFAULT
	return

VerdantRift_Text_AskPrismOrOther:
	.string "The RIFT SHARD pulses before you.\p"
	.string "Will you channel its power to\n"
	.string "TEAM PRISM's Future Stabilizer?$"

VerdantRift_Text_AskWardenOrCoexist:
	.string "Then will you hand the shard to the\n"
	.string "MERIDIAN WARDENS to seal the rift?\p"
	.string "(Choose NO to harmonize it for the\n"
	.string "THIRD PATH of Coexistence!)$"

VerdantRift_Text_OutcomePrism:
	.string "You routed the shard's energy to\n"
	.string "TEAM PRISM's frequency.\p"
	.string "DIRECTOR VEX's voice crackles over\n"
	.string "the compass: 'Wise choice. The future\l"
	.string "belongs to those bold enough to build it.'$"

VerdantRift_Text_OutcomeWarden:
	.string "You locked the shard with the\n"
	.string "MERIDIAN WARDENS' ancient seal.\p"
	.string "ELDER ORIN nods solemnly: 'Balance\n"
	.string "must be protected, whatever the cost.'$"

VerdantRift_Text_OutcomeCoexist:
	.string "You tuned the shard to a gentle\n"
	.string "harmonic resonance - neither forcing\l"
	.string "the rift open nor erasing its life.\p"
	.string "Your Gen 8/9 POKéMON cry out joyfully!\n"
	.string "The THIRD PATH grows stronger!$"

@ ----------------------------------------------------------------------------
@ 4. WEST RIFT SHRINE (Granite Cave Deep Room)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_WestShrine::
	goto_if_set FLAG_SHRINE_WEST_DONE, VerdantRift_EventScript_WestShrineDone
	msgbox VerdantRift_Text_WestShrineIntro, MSGBOX_DEFAULT
	call VerdantRift_EventScript_FactionChoice
	setflag FLAG_SHRINE_WEST_DONE
	addvar VAR_SHRINES_CLEARED, 1
	giveitem ITEM_ULTRA_BALL, 5
	msgbox VerdantRift_Text_WestShrineCleared, MSGBOX_DEFAULT
	return

VerdantRift_EventScript_WestShrineDone::
	return

VerdantRift_Text_WestShrineIntro:
	.string "A crystalline MERIDIAN RIFT hums\n"
	.string "deep inside GRANITE CAVE!\p"
	.string "This is the WEST RIFT SHRINE.\n"
	.string "Prism scanners and Warden runes\l"
	.string "both surround the glowing crystal.$"

VerdantRift_Text_WestShrineCleared:
	.string "WEST RIFT SHRINE resolved!\n"
	.string "Your RIFT COMPASS recorded your choice.$"

@ ----------------------------------------------------------------------------
@ 5. NORTH RIFT SHRINE (Meteor Falls)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_NorthShrine::
	goto_if_set FLAG_SHRINE_NORTH_DONE, VerdantRift_EventScript_NorthShrineDone
	msgbox VerdantRift_Text_NorthShrineIntro, MSGBOX_DEFAULT
	call VerdantRift_EventScript_FactionChoice
	setflag FLAG_SHRINE_NORTH_DONE
	addvar VAR_SHRINES_CLEARED, 1
	giveitem ITEM_RARE_CANDY, 2
	msgbox VerdantRift_Text_NorthShrineCleared, MSGBOX_DEFAULT
	return

VerdantRift_EventScript_NorthShrineDone::
	return

VerdantRift_Text_NorthShrineIntro:
	.string "In the aftermath of the clash between\n"
	.string "TEAM PRISM and the MERIDIAN WARDENS,\l"
	.string "the NORTH RIFT SHRINE resonates!\p"
	.string "DIRECTOR VEX seeks the Meteorite's\n"
	.string "temporal energy; ELDER ORIN demands\l"
	.string "it be buried forever.$"

VerdantRift_Text_NorthShrineCleared:
	.string "NORTH RIFT SHRINE resolved!\n"
	.string "The caverns quiet down around you.$"

@ ----------------------------------------------------------------------------
@ 6. EAST RIFT SHRINE (Mt. Pyre Summit)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_EastShrine::
	goto_if_set FLAG_SHRINE_EAST_DONE, VerdantRift_EventScript_EastShrineDone
	msgbox VerdantRift_Text_EastShrineIntro, MSGBOX_DEFAULT
	call VerdantRift_EventScript_FactionChoice
	setflag FLAG_SHRINE_EAST_DONE
	addvar VAR_SHRINES_CLEARED, 1
	giveitem ITEM_MAX_REVIVE, 2
	msgbox VerdantRift_Text_EastShrineCleared, MSGBOX_DEFAULT
	return

VerdantRift_EventScript_EastShrineDone::
	return

VerdantRift_Text_EastShrineIntro:
	.string "At MT. PYRE's mist-shrouded peak,\n"
	.string "the EAST RIFT SHRINE flares bright!\p"
	.string "Echoes of both ancient and future\n"
	.string "POKéMON swirl around the altar.$"

VerdantRift_Text_EastShrineCleared:
	.string "EAST RIFT SHRINE resolved!\n"
	.string "The final convergence awaits at the\l"
	.string "CAVE OF ORIGIN (Aether Sanctum).$"

@ ----------------------------------------------------------------------------
@ 7. AETHER SANCTUM CLIMAX (Cave of Origin B1F  -  3 Branching Endings!)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_AetherSanctumClimax::
	lock
	faceplayer
	goto_if_set FLAG_AETHER_SANCTUM_DONE, VerdantRift_EventScript_AetherSanctumAfter
	msgbox VerdantRift_Text_ClimaxIntro, MSGBOX_DEFAULT
	@ Compare affinities: Prism vs Warden vs Coexist
	goto_if_gt VAR_PRISM_AFFINITY, VAR_WARDEN_AFFINITY, VerdantRift_EventScript_CheckPrismVsCoexist
	goto_if_gt VAR_WARDEN_AFFINITY, VAR_COEXIST_AFFINITY, VerdantRift_EventScript_EndingWarden
	goto VerdantRift_EventScript_EndingCoexist

VerdantRift_EventScript_CheckPrismVsCoexist::
	goto_if_gt VAR_PRISM_AFFINITY, VAR_COEXIST_AFFINITY, VerdantRift_EventScript_EndingPrism
	goto VerdantRift_EventScript_EndingCoexist

VerdantRift_EventScript_EndingPrism::
	msgbox VerdantRift_Text_EndingPrism, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_MIRAIDON, 55
	dowildbattle
	setflag FLAG_SHRINE_SOUTH_DONE
	setflag FLAG_AETHER_SANCTUM_DONE
	addvar VAR_SHRINES_CLEARED, 1
	msgbox VerdantRift_Text_EndingPrismAfter, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_EndingWarden::
	msgbox VerdantRift_Text_EndingWarden, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_KORAIDON, 55
	dowildbattle
	setflag FLAG_SHRINE_SOUTH_DONE
	setflag FLAG_AETHER_SANCTUM_DONE
	addvar VAR_SHRINES_CLEARED, 1
	msgbox VerdantRift_Text_EndingWardenAfter, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_EndingCoexist::
	msgbox VerdantRift_Text_EndingCoexist, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_TERAPAGOS, 55
	dowildbattle
	setflag FLAG_SHRINE_SOUTH_DONE
	setflag FLAG_AETHER_SANCTUM_DONE
	addvar VAR_SHRINES_CLEARED, 1
	giveitem ITEM_MASTER_BALL, 1
	msgbox VerdantRift_Text_EndingCoexistAfter, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_AetherSanctumAfter::
	msgbox VerdantRift_Text_ClimaxAlreadyDone, MSGBOX_DEFAULT
	release
	end

VerdantRift_Text_ClimaxIntro:
	.string "Welcome to the AETHER SANCTUM,\n"
	.string "{PLAYER}.\p"
	.string "The heart of the SOLARA MERIDIAN\n"
	.string "responds to the choices you made\l"
	.string "across the region's Rift Shrines!$"

VerdantRift_Text_EndingPrism:
	.string "--- PATH OF TEAM PRISM ---\n"
	.string "The chamber blazes with violet\l"
	.string "futuristic lightning!\p"
	.string "DIRECTOR VEX: 'Behold the apex of\n"
	.string "tomorrow - MIRAIDON! Prove you are\l"
	.string "worthy to command the future!'$"

VerdantRift_Text_EndingPrismAfter:
	.string "The Future Rift stabilizes under\n"
	.string "your command! The SOLARA MERIDIAN\l"
	.string "steps into a bold new era.\p"
	.string "Now conquer the POKéMON LEAGUE to\n"
	.string "cement your legend!$"

VerdantRift_Text_EndingWarden:
	.string "--- PATH OF THE WARDENS ---\n"
	.string "Crimson ancient fire erupts across\l"
	.string "the cavern floor!\p"
	.string "ELDER ORIN: 'The primordial guardian\n"
	.string "KORAIDON answers our call! Face its\l"
	.string "fury and restore the ancient law!'$"

VerdantRift_Text_EndingWardenAfter:
	.string "The Rift Seal holds firm, yet\n"
	.string "KORAIDON's respect stays with you.\p"
	.string "The POKéMON LEAGUE awaits your\n"
	.string "final challenge!$"

VerdantRift_Text_EndingCoexist:
	.string "--- TRUE PATH: VERDANT HARMONY ---\n"
	.string "Prism light and ancient runes merge\l"
	.string "into a serene crystalline aurora!\p"
	.string "PROF. LYRA: 'You did it, {PLAYER}!\n"
	.string "Neither Prism nor the Wardens could\l"
	.string "achieve this balance!\p"
	.string "TERAPAGOS - the crystalline heart of\n"
	.string "the Meridian - appears before you!'$"

VerdantRift_Text_EndingCoexistAfter:
	.string "The Meridian Rifts settle into\n"
	.string "peaceful harmony. Old and new\l"
	.string "POKéMON thrive side by side!\p"
	.string "Take this MASTER BALL and claim\n"
	.string "your crown at the POKéMON LEAGUE!$"

VerdantRift_Text_ClimaxAlreadyDone:
	.string "The AETHER SANCTUM is serene.\n"
	.string "Your choices reshaped the SOLARA\l"
	.string "MERIDIAN forever!$"

@ ----------------------------------------------------------------------------
@ 8. OPTIONAL RIFT TITANS (Paradox & Mythic Encounters)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_TitanUrsaluna::
	lock
	goto_if_set FLAG_TITAN_4_DEFEATED, VerdantRift_EventScript_TitanDone
	msgbox VerdantRift_Text_TitanUrsaluna, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdantRift_EventScript_TitanCancel
	closemessage
	setwildbattle SPECIES_URSALUNA_BLOODMOON, 48
	dowildbattle
	setflag FLAG_TITAN_4_DEFEATED
	addvar VAR_TITANS_CLEARED, 1
	giveitem ITEM_LIFE_ORB, 1
	msgbox VerdantRift_Text_TitanCalmed, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_TitanOgerpon::
	lock
	goto_if_set FLAG_TITAN_5_DEFEATED, VerdantRift_EventScript_TitanDone
	msgbox VerdantRift_Text_TitanOgerpon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdantRift_EventScript_TitanCancel
	closemessage
	setwildbattle SPECIES_OGERPON, 52
	dowildbattle
	setflag FLAG_TITAN_5_DEFEATED
	addvar VAR_TITANS_CLEARED, 1
	giveitem ITEM_LEFTOVERS, 1
	msgbox VerdantRift_Text_TitanCalmed, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_TitanIronValiant::
	lock
	goto_if_set FLAG_TITAN_1_DEFEATED, VerdantRift_EventScript_TitanDone
	msgbox VerdantRift_Text_TitanIronValiant, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdantRift_EventScript_TitanCancel
	closemessage
	setwildbattle SPECIES_IRON_VALIANT, 35
	dowildbattle
	setflag FLAG_TITAN_1_DEFEATED
	addvar VAR_TITANS_CLEARED, 1
	giveitem ITEM_BOOSTER_ENERGY, 1
	msgbox VerdantRift_Text_TitanCalmed, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_TitanGreatTusk::
	lock
	goto_if_set FLAG_TITAN_2_DEFEATED, VerdantRift_EventScript_TitanDone
	msgbox VerdantRift_Text_TitanGreatTusk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdantRift_EventScript_TitanCancel
	closemessage
	setwildbattle SPECIES_GREAT_TUSK, 40
	dowildbattle
	setflag FLAG_TITAN_2_DEFEATED
	addvar VAR_TITANS_CLEARED, 1
	giveitem ITEM_CHOICE_BAND, 1
	msgbox VerdantRift_Text_TitanCalmed, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_TitanRoaringMoon::
	lock
	goto_if_set FLAG_TITAN_3_DEFEATED, VerdantRift_EventScript_TitanDone
	msgbox VerdantRift_Text_TitanRoaringMoon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdantRift_EventScript_TitanCancel
	closemessage
	setwildbattle SPECIES_ROARING_MOON, 45
	dowildbattle
	setflag FLAG_TITAN_3_DEFEATED
	addvar VAR_TITANS_CLEARED, 1
	giveitem ITEM_CHOICE_SCARF, 1
	msgbox VerdantRift_Text_TitanCalmed, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_TitanDone::
	msgbox VerdantRift_Text_TitanAlreadyCalmed, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_TitanCancel::
	release
	end

VerdantRift_Text_TitanIronValiant:
	.string "A shimmering RIFT ANOMALY hums!\n"
	.string "RIFT TITAN: IRON VALIANT (Lv. 35)!\p"
	.string "Challenge this Rift Titan now?$"

VerdantRift_Text_TitanGreatTusk:
	.string "The desert sand trembles violently!\n"
	.string "RIFT TITAN: GREAT TUSK (Lv. 40)!\p"
	.string "Challenge this Rift Titan now?$"

VerdantRift_Text_TitanRoaringMoon:
	.string "Ancient wings shadow the cavern!\n"
	.string "RIFT TITAN: ROARING MOON (Lv. 45)!\p"
	.string "Challenge this Rift Titan now?$"

VerdantRift_Text_TitanUrsaluna:
	.string "A crimson mist fills SCORCHED SLAB!\n"
	.string "RIFT TITAN: URSALUNA BLOODMOON (Lv. 48)!\p"
	.string "Challenge this Rift Titan now?$"

VerdantRift_Text_TitanOgerpon:
	.string "A masked emerald aura dances on ice!\n"
	.string "RIFT TITAN: OGERPON (Lv. 52)!\p"
	.string "Challenge this Rift Titan now?$"

VerdantRift_Text_TitanCalmed:
	.string "The Rift Titan's anomaly stabilized!\n"
	.string "Your RIFT COMPASS logged the victory!$"

VerdantRift_Text_TitanAlreadyCalmed:
	.string "The Rift Anomaly here is completely\n"
	.string "calm now.$"

@ ----------------------------------------------------------------------------
@ 9. SIDE QUESTS (Tinkaton Forge, Gilded Wreck, Lyra's Logs)
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_SideQuestTinkaton::
	lock
	faceplayer
	goto_if_set FLAG_SIDEQUEST_TINKATON, VerdantRift_EventScript_SideQuestDone
	msgbox VerdantRift_Text_SideQuestTinkatonIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdantRift_EventScript_TitanCancel
	givemon SPECIES_TINKATINK, 15
	giveitem ITEM_RARE_CANDY, 3
	setflag FLAG_SIDEQUEST_TINKATON
	playfanfare MUS_OBTAIN_ITEM
	msgbox VerdantRift_Text_SideQuestTinkatonReward, MSGBOX_DEFAULT
	waitfanfare
	release
	end

VerdantRift_EventScript_SideQuestDone::
	msgbox VerdantRift_Text_SideQuestAlreadyDone, MSGBOX_DEFAULT
	release
	end

VerdantRift_Text_SideQuestTinkatonIntro:
	.string "FORGE ARTISAN: A stray TINKATINK\n"
	.string "wandered through a rift into my shop!\p"
	.string "She's already hammering scrap metal\n"
	.string "like a pro. Will you take her with\l"
	.string "you on your journey?$"

VerdantRift_Text_SideQuestTinkatonReward:
	.string "{PLAYER} adopted TINKATINK (Lv. 15)\n"
	.string "and received 3 RARE CANDIES!$"

VerdantRift_Text_SideQuestAlreadyDone:
	.string "Take good care of TINKATINK!\n"
	.string "May her hammer strike true!$"


@ ============================================================================
@ CHAPTER 1: BRAND-NEW OPENING (ZERO EMERALD TRUCK / CLOCK / BIRCH RESCUE!)
@ ============================================================================
VerdantRift_EventScript_Chapter1Opening::
	lockall
	playse SE_THUNDERSTORM_STOP
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox VerdantRift_Text_Ch1Tremor, MSGBOX_DEFAULT
	closemessage
	special ChooseStarter
	waitstate
	special HealPlayerParty
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox VerdantRift_Text_Ch1VexArrival, MSGBOX_DEFAULT
	fadedefaultbgm
	msgbox VerdantRift_Text_Ch1LyraAfterBattle, MSGBOX_DEFAULT
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	call VerdantRift_EventScript_GrantRiftCompass
	giveitem ITEM_POKE_BALL, 10
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	setvar VAR_BIRCH_LAB_STATE, 5
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	setvar VAR_OLDALE_TOWN_STATE, 1
	msgbox VerdantRift_Text_Ch1JourneyBegins, MSGBOX_DEFAULT
	releaseall
	end

VerdantRift_Text_Ch1Tremor:
	.string "PROF. LYRA: {PLAYER}! Look up!\n"
	.string "A MERIDIAN RIFT just tore open right\l"
	.string "over BREEZEVALE PLAZA!\p"
	.string "A wild SHROODLE fell straight out of\n"
	.string "the rift and it's panicking!\p"
	.string "Quick - open my RIFT CASE and pick\n"
	.string "one of the three Gen 9 partners:\l"
	.string "SPRIGATITO, FUECOCO, or QUAXLY!$"

VerdantRift_Text_Ch1VexArrival:
	.string "??? : Well, well... impressive.\p"
	.string "DIRECTOR VEX: I am VEX, Director of\n"
	.string "TEAM PRISM.\p"
	.string "Did you feel the energy pouring from\n"
	.string "that tear in the sky?\p"
	.string "The MERIDIAN WARDENS want to slam\n"
	.string "every rift shut and erase every new\l"
	.string "POKéMON that crossed into SOLARA.\p"
	.string "TEAM PRISM will harness the rifts\n"
	.string "instead. When we meet at the four\l"
	.string "RIFT SHRINES, {PLAYER} - choose wisely.$"

VerdantRift_Text_Ch1LyraAfterBattle:
	.string "PROF. LYRA: Ignore VEX for now.\n"
	.string "Your new partner fought brilliantly\l"
	.string "and already trusts you - keep it!\p"
	.string "I healed your partner and loaded the\n"
	.string "NATIONAL POKéDEX with Gen 8/9 data.\p"
	.string "Take these 10 POKé BALLS and my\n"
	.string "RIFT COMPASS!$"

VerdantRift_Text_Ch1JourneyBegins:
	.string "PROF. LYRA: Head north into SUNPETAL\n"
	.string "WILDS whenever you're ready.\p"
	.string "From SUNPETAL CROSS, the entire\n"
	.string "SOLARA MERIDIAN is open to you in\l"
	.string "any order you choose!$"

@ ----------------------------------------------------------------------------
@ CHAPTER 1: SUNPETAL WILDS (Route 101) - PRISM ANALYST & WARDEN SCOUT
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_SunpetalAnalyst::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_2, VerdantRift_EventScript_SunpetalAnalystDone
	msgbox VerdantRift_Text_SunpetalAnalystIntro, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION, 3
	setflag FLAG_TEMP_2
	msgbox VerdantRift_Text_SunpetalAnalystAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, VerdantRift_EventScript_SunpetalChosePrism
	addvar VAR_COEXIST_AFFINITY, 1
	msgbox VerdantRift_Text_SunpetalAnalystCoexist, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_SunpetalChosePrism::
	addvar VAR_PRISM_AFFINITY, 1
	msgbox VerdantRift_Text_SunpetalAnalystPrism, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_SunpetalAnalystDone::
	msgbox VerdantRift_Text_SunpetalAnalystAfter, MSGBOX_DEFAULT
	release
	end

VerdantRift_EventScript_SunpetalWarden::
	lock
	faceplayer
	msgbox VerdantRift_Text_SunpetalWardenHeal, MSGBOX_DEFAULT
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox VerdantRift_Text_SunpetalWardenWarn, MSGBOX_DEFAULT
	release
	end

VerdantRift_Text_SunpetalAnalystIntro:
	.string "PRISM ANALYST: I'm scanning the\n"
	.string "SUNPETAL OASIS for rift radiation.\p"
	.string "New species like PAWMI, ROOKIDEE,\n"
	.string "and SMOLIV are thriving here!\p"
	.string "Take these SUPER POTIONS on behalf\n"
	.string "of TEAM PRISM.$"

VerdantRift_Text_SunpetalAnalystAsk:
	.string "Tell me, trainer - do you agree\n"
	.string "that we should harness the rifts\l"
	.string "for progress?$"

VerdantRift_Text_SunpetalAnalystPrism:
	.string "PRISM ANALYST: I knew you had vision!\n"
	.string "Director VEX will be glad to hear it.$"

VerdantRift_Text_SunpetalAnalystCoexist:
	.string "PRISM ANALYST: Careful, huh? Wanting\n"
	.string "to protect both worlds without force\l"
	.string "is noble - let's see if it works.$"

VerdantRift_Text_SunpetalAnalystAfter:
	.string "The split trails around SUNPETAL\n"
	.string "OASIS are packed with Gen 8/9 mons!$"

VerdantRift_Text_SunpetalWardenHeal:
	.string "WARDEN SCOUT: You're the kid from\n"
	.string "BREEZEVALE! Let me patch up your\l"
	.string "POKéMON right here.$"

VerdantRift_Text_SunpetalWardenWarn:
	.string "WARDEN SCOUT: Don't trust TEAM PRISM.\n"
	.string "Every time they tap a Rift Shrine,\l"
	.string "wild Paradox Titans go berserk!$"

@ ----------------------------------------------------------------------------
@ CHAPTER 1: SUNPETAL CROSS (Oldale Town) - OPEN CROSSROADS HUB
@ ----------------------------------------------------------------------------
VerdantRift_EventScript_CrossroadsMart::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POTION_OLDALE, VerdantRift_EventScript_CrossroadsMartAfter
	msgbox VerdantRift_Text_CrossroadsMartGive, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 3
	setflag FLAG_RECEIVED_POTION_OLDALE
	release
	end

VerdantRift_EventScript_CrossroadsMartAfter::
	msgbox VerdantRift_Text_CrossroadsMartAfter, MSGBOX_DEFAULT
	release
	end

VerdantRift_Text_CrossroadsMartGive:
	.string "EXPLORER CLERK: Welcome to SUNPETAL\n"
	.string "CROSS! Take 3 GREAT BALLS to help\l"
	.string "you catch the new Gen 8/9 species!$"

VerdantRift_Text_CrossroadsMartAfter:
	.string "Stock up at the MART anytime - the\n"
	.string "road west and north are both open!$"

VerdantRift_Text_CrossroadsResearcher:
	.string "MERIDIAN GUIDE: All 8 GYMS in SOLARA\n"
	.string "scale dynamically to your badges!\p"
	.string "Head WEST through WHISPERING GLADE\n"
	.string "to IRONWOOD GYM (SLATE) or north to\l"
	.string "SYLVANCREST GYM (SYLVIE)!$"
