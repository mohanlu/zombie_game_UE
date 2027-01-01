using UnrealBuildTool;

public class ZombieGameEditorTarget : TargetRules
{
    public ZombieGameEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ZombieGame");
    }
}
