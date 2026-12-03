// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AnimationLab : ModuleRules
{
	public AnimationLab(ReadOnlyTargetRules Target) : base(Target)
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
			"NavigationSystem",
			"GameplayTasks"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"AnimationLab",
			"AnimationLab/Variant_Platforming",
			"AnimationLab/Variant_Platforming/Animation",
			"AnimationLab/Variant_Combat",
			"AnimationLab/Variant_Combat/AI",
			"AnimationLab/Variant_Combat/Animation",
			"AnimationLab/Variant_Combat/Gameplay",
			"AnimationLab/Variant_Combat/Interfaces",
			"AnimationLab/Variant_Combat/UI",
			"AnimationLab/Variant_SideScrolling",
			"AnimationLab/Variant_SideScrolling/AI",
			"AnimationLab/Variant_SideScrolling/Gameplay",
			"AnimationLab/Variant_SideScrolling/Interfaces",
			"AnimationLab/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
