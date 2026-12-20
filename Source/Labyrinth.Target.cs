// © Skillbox, 2026

using UnrealBuildTool;
using System.Collections.Generic;

public class LabyrinthTarget : TargetRules
{
	public LabyrinthTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;

		ExtraModuleNames.AddRange(new string[] { "Labyrinth" });
	}
}
