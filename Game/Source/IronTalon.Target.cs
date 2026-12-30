using UnrealBuildTool;

public class IronTalonTarget : TargetRules
{
    public IronTalonTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("IronTalon");
    }
}
