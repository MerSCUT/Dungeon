// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Dungeon : ModuleRules
{
	public Dungeon(ReadOnlyTargetRules Target) : base(Target)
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
			"Json",
			"JsonUtilities"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Dungeon",
			"Dungeon/Variant_Platforming",
			"Dungeon/Variant_Platforming/Animation",
			"Dungeon/Variant_Combat",
			"Dungeon/Variant_Combat/AI",
			"Dungeon/Variant_Combat/Animation",
			"Dungeon/Variant_Combat/Gameplay",
			"Dungeon/Variant_Combat/Interfaces",
			"Dungeon/Variant_Combat/UI",
			"Dungeon/Variant_SideScrolling",
			"Dungeon/Variant_SideScrolling/AI",
			"Dungeon/Variant_SideScrolling/Gameplay",
			"Dungeon/Variant_SideScrolling/Interfaces",
			"Dungeon/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
