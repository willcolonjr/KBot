using UnrealBuildTool;
using System.Collections.Generic;

public class KBotEditorTarget : TargetRules
{
	public KBotEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("KBot");
	}
}
