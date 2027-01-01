using UnrealBuildTool;

public class ZombieGameTarget : TargetRules
{
    public ZombieGameTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ZombieGame");
    }
}
