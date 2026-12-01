using UnrealBuildTool;
public class CoyoteX : ModuleRules {
 public CoyoteX(ReadOnlyTargetRules Target) : base(Target) {
 PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
 PublicDependencyModuleNames.AddRange(new string[] {"Core","CoreUObject","Engine","Slate","SlateCore","InputCore","HTTP","Json"});
 }
}