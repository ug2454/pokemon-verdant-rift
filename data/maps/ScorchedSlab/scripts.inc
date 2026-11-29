ScorchedSlab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ScorchedSlab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ScorchedSlab_OnFrame
	.byte 0

ScorchedSlab_OnTransition:
	setflag FLAG_LANDMARK_SCORCHED_SLAB
	end

ScorchedSlab_OnFrame:
	map_script_2 VAR_TEMP_0, 0, ScorchedSlab_EventScript_CheckTitan
	.2byte 0

ScorchedSlab_EventScript_CheckTitan::
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_TITAN_4_DEFEATED, ScorchedSlab_EventScript_End
	goto VerdantRift_EventScript_TitanUrsaluna
	end

ScorchedSlab_EventScript_End::
	end

