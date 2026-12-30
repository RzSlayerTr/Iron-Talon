using UnrealBuildTool;

public class IronTalonEditorTarget : TargetRules
{
    public IronTalonEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("IronTalon");
    }
}
