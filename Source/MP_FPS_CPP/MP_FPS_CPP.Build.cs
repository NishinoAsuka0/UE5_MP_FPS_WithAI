// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MP_FPS_CPP : ModuleRules
{
	public MP_FPS_CPP(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"NetCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"MP_FPS_CPP",
			"MP_FPS_CPP/Variant_Platforming",
			"MP_FPS_CPP/Variant_Platforming/Animation",
			"MP_FPS_CPP/Variant_Combat",
			"MP_FPS_CPP/Variant_Combat/AI",
			"MP_FPS_CPP/Variant_Combat/Animation",
			"MP_FPS_CPP/Variant_Combat/Gameplay",
			"MP_FPS_CPP/Variant_Combat/Interfaces",
			"MP_FPS_CPP/Variant_Combat/UI",
			"MP_FPS_CPP/Variant_SideScrolling",
			"MP_FPS_CPP/Variant_SideScrolling/AI",
			"MP_FPS_CPP/Variant_SideScrolling/Gameplay",
			"MP_FPS_CPP/Variant_SideScrolling/Interfaces",
			"MP_FPS_CPP/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
