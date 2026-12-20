// © Skillbox, 2026

using UnrealBuildTool;
using System.Collections.Generic;

public class LabyrinthEditorTarget : TargetRules
{
	public LabyrinthEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;

		ExtraModuleNames.AddRange(new string[] { "Labyrinth" });
	}
}
