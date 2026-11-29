ShoalCave_LowTideIceRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ShoalCave_LowTideIceRoom_OnFrame
	.byte 0

ShoalCave_LowTideIceRoom_OnFrame:
	map_script_2 VAR_TEMP_0, 0, ShoalCave_LowTideIceRoom_EventScript_CheckTitan
	.2byte 0

ShoalCave_LowTideIceRoom_EventScript_CheckTitan::
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_TITAN_5_DEFEATED, ShoalCave_LowTideIceRoom_EventScript_End
	goto VerdantRift_EventScript_TitanOgerpon
	end

ShoalCave_LowTideIceRoom_EventScript_End::
	end

