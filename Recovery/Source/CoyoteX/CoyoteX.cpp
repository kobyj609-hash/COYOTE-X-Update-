#include "Widgets/SLeafWidget.h"
#include "Rendering/DrawElementTypes.h"
#include <initializer_list>
#include "HAL/PlatformMemory.h"
#include "HAL/PlatformMisc.h"
#include "Styling/SlateTypes.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/Layout/SSpacer.h"
#include "Misc/App.h"
#include "CoreMinimal.h"
#if PLATFORM_WINDOWS
#include "Windows/AllowWindowsPlatformTypes.h"
#include <commdlg.h>
#include "Windows/HideWindowsPlatformTypes.h"
#pragma comment(lib, "Comdlg32.lib")
#endif
#include "Misc/MessageDialog.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Styling/CoreStyle.h"
#include "Modules/ModuleManager.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Widgets/Input/SComboBox.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/GameUserSettings.h"
#include "Containers/Ticker.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Input/SCheckBox.h"
#include "Misc/DefaultValueHelper.h"
#include "HAL/PlatformProcess.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "Async/Async.h"
#include "HTTPModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Widgets/SWidget.h"
#include "Serialization/Archive.h"
#include "HAL/IConsoleManager.h"
#include "Interfaces/IHttpResponse.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"


class SCoyoteMark final : public SLeafWidget {
public:
 SLATE_BEGIN_ARGS(SCoyoteMark) {} SLATE_END_ARGS()
 void Construct(const FArguments&) {}
 virtual FVector2D ComputeDesiredSize(float) const override {return FVector2D(300,300);}
 virtual int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle&,bool) const override {
  const FVector2D Sz=G.GetLocalSize(); const float SX=float(Sz.X)/300.f,SY=float(Sz.Y)/300.f;
  auto Stroke=[&](std::initializer_list<FVector2f> Vertices,const FLinearColor& Color,float Thick){
   TArray<FVector2f> P;for(const auto& V:Vertices)P.Add(FVector2f(V.X*SX,V.Y*SY));
   FSlateDrawElement::MakeLines(Out,Layer,G.ToPaintGeometry(),MoveTemp(P),ESlateDrawEffect::None,Color,true,Thick*FMath::Min(SX,SY));
  };
  const FLinearColor Glow(.58f,.24f,.95f,.38f),Light(.85f,.68f,1.f,1.f),Purple(.48f,.25f,.85f,1.f);
  Stroke({{35,18},{112,76},{150,64},{188,76},{265,18},{247,139},{270,177},{207,224},{150,284},{93,224},{30,177},{53,139},{35,18}},Glow,14.f);
  Stroke({{35,18},{112,76},{150,64},{188,76},{265,18},{247,139},{270,177},{207,224},{150,284},{93,224},{30,177},{53,139},{35,18}},Light,4.f);
  Stroke({{35,18},{53,139},{112,76},{35,18}},Purple,5.f);
  Stroke({{265,18},{247,139},{188,76},{265,18}},Purple,5.f);
  Stroke({{53,139},{93,224},{150,284},{207,224},{247,139}},Purple,5.f);
  Stroke({{62,146},{129,164},{93,178},{62,146}},Light,7.f);
  Stroke({{238,146},{171,164},{207,178},{238,146}},Light,7.f);
  Stroke({{126,216},{150,229},{174,216},{150,246},{126,216}},Light,5.f);
  return Layer+1;
 }
};

// Original COYOTE X decorative vector artwork. No game artwork is embedded.
class SCoyoteNeonArt final : public SLeafWidget {
public:
 SLATE_BEGIN_ARGS(SCoyoteNeonArt){} SLATE_END_ARGS()
 void Construct(const FArguments&){}
 virtual FVector2D ComputeDesiredSize(float) const override {return FVector2D(610,280);}
 virtual int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle&,bool) const override {
  FVector2D Size=G.GetLocalSize();float W=FMath::Max(1.f,float(Size.X)),H=FMath::Max(1.f,float(Size.Y));
  auto Line=[&](float X,float Y,float X2,float Y2,FLinearColor Color,float Thickness) {
   TArray<FVector2f> Points;Points.Add(FVector2f(X*W,Y*H));Points.Add(FVector2f(X2*W,Y2*H));
   FSlateDrawElement::MakeLines(Out,Layer,G.ToPaintGeometry(),MoveTemp(Points),ESlateDrawEffect::None,Color,true,Thickness);
  };
  const FLinearColor V(.68f,.31f,1.f,.29f),C(.13f,.82f,1.f,.21f),Fine(.66f,.43f,.99f,.13f);
  for(int32 I=0;I<13;++I)Line(.5f,.48f,float(I)/12.f,1.f,I%3?Fine:V,1.f);
  for(int32 I=0;I<7;++I){float U=float(I)/6.f,Y=.49f+.50f*U*U;Line(0,Y,1,Y,I%2?Fine:C,1.f);}
  Line(.5f,.48f,.86f,.13f,V,3.f);Line(.5f,.48f,.84f,.14f,C,1.f);
  Line(.70f,.10f,.95f,.10f,V,2.f);Line(.95f,.10f,.95f,.30f,V,2.f);
  return Layer+1;
 }
};
class FCoyoteX : public IModuleInterface {
 TSharedPtr<SEditableTextBox> EnginePath, GamePath, XeniaPath, RpcsPath, KytyPath, KytyPlusPath;
 FString SelectedGameEntry;
 FString PickExe(){ 
#if PLATFORM_WINDOWS
 WCHAR Buffer[32768]={}; OPENFILENAMEW D={}; D.lStructSize=sizeof(D); D.lpstrFilter=L"Executable (*.exe)\0*.exe\0\0"; D.lpstrFile=Buffer; D.nMaxFile=UE_ARRAY_COUNT(Buffer); D.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR; if(::GetOpenFileNameW(&D))return FString(Buffer);
#endif
 return FString();}
 FString PickGameFile(){
 #if PLATFORM_WINDOWS
  WCHAR Buffer[32768]={}; OPENFILENAMEW D={};
  D.lStructSize=sizeof(D);
  D.lpstrFilter=L"Xbox 360 games (*.iso;*.xex)\0*.iso;*.xex\0PC executable (*.exe)\0*.exe\0All files (*.*)\0*.*\0\0";
  D.lpstrFile=Buffer; D.nMaxFile=UE_ARRAY_COUNT(Buffer);
  D.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
  if(::GetOpenFileNameW(&D))return FString(Buffer);
 #endif
  return FString();
 }
 FReply SelectGameFile(){
  const FString P=PickGameFile();
  if(!P.IsEmpty()&&GamePath.IsValid()){GamePath->SetText(FText::FromString(P));SelectedGameEntry=P;}
  return FReply::Handled();
 }



 // PS5 Toolbox V2: thin UI bridge; PowerShell tools are shipped in the verified install ZIP.
 FString KytyPlusPathFile() const {
  return FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"),TEXT("KytyPlusPath.txt"));
 }
 FString DetectKytyPlusExe() const {
  FString P;
  if(FFileHelper::LoadFileToString(P,*KytyPlusPathFile())){
   P.TrimStartAndEndInline();
   if(FPaths::FileExists(P)&&FPaths::GetCleanFilename(P).Equals(TEXT("kyty_launcher.exe"),ESearchCase::IgnoreCase))return P;
  }
  const FString Local=FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA"));
  const FString Candidate=FPaths::Combine(Local,TEXT("COYOTE X"),TEXT("Emulators"),TEXT("KytyPlus"),TEXT("kyty_launcher.exe"));
  return FPaths::FileExists(Candidate)?Candidate:FString();
 }
 FReply OpenKytyPlus(){
  FString P=KytyPlusPath.IsValid()?KytyPlusPath->GetText().ToString():FString();
  P.TrimStartAndEndInline();
  if(!FPaths::FileExists(P))P=DetectKytyPlusExe();
  if(!FPaths::FileExists(P)){
   Say(TEXT("Install KytyPlus with the PS5 Toolbox ZIP before opening."));
   return FReply::Handled();
  }
  if(!FPaths::GetCleanFilename(P).Equals(TEXT("kyty_launcher.exe"),ESearchCase::IgnoreCase)){
   Say(TEXT("Select official kyty_launcher.exe from KytyPlus folder."));
   return FReply::Handled();
  }
  if(KytyPlusPath.IsValid())KytyPlusPath->SetText(FText::FromString(P));
  return OpenEngine(KytyPlusPath);
 }
 FReply RunPs5Tool(const TCHAR* Mode){
#if PLATFORM_WINDOWS
  const FString Local=FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA"));
  const FString Tool=FPaths::Combine(Local,TEXT("COYOTE X"),TEXT("PS5Tools"),TEXT("Coyote-PS5-Tools.ps1"));
  if(!FPaths::FileExists(Tool)){
   Say(TEXT("PS5 Toolbox missing. Install the new COYOTE X PS5 Toolbox ZIP."));
   return FReply::Handled();
  }
  FString P;
  if(IsPs5Entry(SelectedGameEntry))P=EntryPath(SelectedGameEntry);
  else if(GamePath.IsValid())P=GamePath->GetText().ToString();
  P.TrimStartAndEndInline();
  if(!P.IsEmpty()&&!FPaths::FileExists(P))P.Empty();
  const FString ActionName(Mode);
  const bool NeedGame=ActionName.Equals(TEXT("Analyze"),ESearchCase::CaseSensitive)||
   ActionName.Equals(TEXT("Extract"),ESearchCase::CaseSensitive)||
   ActionName.Equals(TEXT("Boot"),ESearchCase::CaseSensitive)||
   ActionName.Equals(TEXT("FirstBoot"),ESearchCase::CaseSensitive);
  if(ActionName.Equals(TEXT("FirstBoot"),ESearchCase::CaseSensitive)&&!FPaths::GetExtension(P).Equals(TEXT("pkg"),ESearchCase::IgnoreCase))P.Empty();
  if(NeedGame&&P.IsEmpty())P=PickPs5File();
  if(NeedGame&&!FPaths::FileExists(P)){Say(TEXT("Select a PS5 .pkg, .zar or eboot.bin file in Library first."));return FReply::Handled();}
  if(P.Contains(TEXT("\""))){Say(TEXT("Invalid path contains a double quote."));return FReply::Handled();}
  const FString Args=FString::Printf(TEXT("-NoProfile -ExecutionPolicy Bypass -File \"%s\" -Action \"%s\" -GameFile \"%s\""),*Tool,Mode,*P);
  auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,false,false,nullptr,0,FPlatformProcess::UserTempDir(),nullptr,nullptr,nullptr);
  if(H.IsValid()){
   FPlatformProcess::CloseProc(H);
   Say(TEXT("PS5 Toolbox started: ")+ActionName+TEXT(". Read the console and the report in %LOCALAPPDATA%/COYOTE X/PS5Reports."));
  }else Say(TEXT("PS5 Toolbox process did not start. Check Windows PowerShell."));
#else
  Say(TEXT("PS5 Toolbox runs on Windows only."));
#endif
  return FReply::Handled();
 }


 // Unified Coyote Engine Hub. Emulators remain independent open-source backends.
 FReply RunEngineHub(const TCHAR* Mode){
#if PLATFORM_WINDOWS
  const FString BaseDir=FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"));
  const FString Tool=FPaths::Combine(BaseDir,TEXT("EngineHub"),TEXT("EngineHub.ps1"));
  if(!FPaths::FileExists(Tool)){
   Say(TEXT("Engine Hub not installed. Run 00-POKRENI-SVE.cmd from COYOTE X Unified update ZIP."));
   return FReply::Handled();
  }
  const FString ActionName(Mode);
  if(ActionName!=TEXT("Install")&&ActionName!=TEXT("Audit")&&ActionName!=TEXT("Reports")&&ActionName!=TEXT("GTA6")){
   Say(TEXT("Unrecognized Engine Hub command."));return FReply::Handled();
  }
  const FString Args=FString::Printf(TEXT("-NoProfile -ExecutionPolicy Bypass -File \"%s\" -Action \"%s\""),*Tool,Mode);
  auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,false,false,nullptr,0,FPlatformProcess::UserTempDir(),nullptr,nullptr,nullptr);
  if(H.IsValid()){
   FPlatformProcess::CloseProc(H);
   Say(TEXT("COYOTE ENGINE HUB: ")+ActionName+TEXT(" started. Reports: %LOCALAPPDATA%/COYOTE X/Diagnostics. Check its CMD window."));
  }else Say(TEXT("COYOTE ENGINE HUB could not start PowerShell."));
#else
  Say(TEXT("COYOTE ENGINE HUB installer and diagnostic are for Windows."));
#endif
  return FReply::Handled();
 }


 // Once per packaged launcher process, run a nonblocking CMD audit.
 // The CMD helper is staged by the update kit, so it is not required for normal startup.
 void StartStartupCmdAudit(){
#if PLATFORM_WINDOWS
  const FString App=FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA"));
  if(App.IsEmpty())return;
  const FString Script=FPaths::Combine(App,TEXT("COYOTE X"),TEXT("EngineHub"),TEXT("Startup-Audit.cmd"));
  if(!FPaths::FileExists(Script)){Say(TEXT("Auto-audit not installed; use COYOTE ENGINE HUB to repair. No audit was run."));return;}
  const FString Args=FString::Printf(TEXT("/D /C \"\"%s\"\""),*Script);
  auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/cmd.exe"),*Args,true,false,false,nullptr,0,*FPaths::GetPath(Script),nullptr,nullptr,nullptr);
  if(H.IsValid()){
   FPlatformProcess::CloseProc(H);
   Say(TEXT("COYOTE X auto-audit started in CMD. Results: %LOCALAPPDATA%/COYOTE X/Diagnostics/LatestReport.txt"));
  }else Say(TEXT("Automatic CMD audit could not be started; use FULL CMD DIAGNOSTICS."));
#endif
 }


 // GameShelf: legally distributable homebrew, verified upstream release files, user-owned game imports.
 FReply RunGameShelf(const TCHAR* Mode){
#if PLATFORM_WINDOWS
  const FString App=FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA"));
  const FString Script=FPaths::Combine(App,TEXT("COYOTE X"),TEXT("GameShelf"),TEXT("GameShelf.ps1"));
  if(!FPaths::FileExists(Script)){
    Say(TEXT("COYOTE GameShelf module not installed. Run the complete 7.1 installer."));
    return FReply::Handled();
  }
  const FString M(Mode);
  if(M!=TEXT("Catalog")&&M!=TEXT("Folder")&&M!=TEXT("Import")&&M!=TEXT("Audit")){
    Say(TEXT("Unknown GameShelf action."));return FReply::Handled();
  }
  const FString Args=FString::Printf(TEXT("-STA -NoProfile -ExecutionPolicy Bypass -File \"%s\" -Action \"%s\""),*Script,Mode);
  auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,false,false,nullptr,0,*FPaths::GetPath(Script),nullptr,nullptr,nullptr);
  if(H.IsValid()){
    FPlatformProcess::CloseProc(H);
    Say(TEXT("COYOTE GameShelf opened. Official-source homebrew only; local game imports stay under your control."));
  }else Say(TEXT("GameShelf could not start. Check PowerShell, staging and diagnostics."));
#else
  Say(TEXT("GameShelf Windows integration only."));
#endif
  return FReply::Handled();
 }


 // Official retailer sales are completed outside COYOTE X.
 // Affiliate attribution is disabled until user supplies authorized partner links.
 FReply RunStore(const TCHAR* Mode){
#if PLATFORM_WINDOWS
  const FString Base=FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"));
  const FString Script=FPaths::Combine(Base,TEXT("Store"),TEXT("Coyote-Store.ps1"));
  if(!FPaths::FileExists(Script)){Say(TEXT("COYOTE STORE tools missing. Install COYOTE X 8.0 all-in-one kit."));return FReply::Handled();}
  const FString M(Mode);
  if(M!=TEXT("Catalog")&&M!=TEXT("Setup")&&M!=TEXT("Earnings")&&M!=TEXT("Audit")){Say(TEXT("Unknown STORE action."));return FReply::Handled();}
  if(Script.Contains(TEXT("\"")))return FReply::Handled();
  const FString Args=FString::Printf(TEXT("-STA -NoProfile -ExecutionPolicy Bypass -File \"%s\" -Action \"%s\""),*Script,Mode);
  auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,false,false,nullptr,0,*FPaths::GetPath(Script),nullptr,nullptr,nullptr);
  if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("COYOTE STORE launched. Purchases use official sites; partner approval required for commissions."));}
  else Say(TEXT("COYOTE STORE did not launch. Inspect Windows PowerShell and diagnostics."));
#else
  Say(TEXT("COYOTE STORE is Windows-only."));
#endif
  return FReply::Handled();
 }


 FReply BuyOfficialGame(const TCHAR* Sku){
#if PLATFORM_WINDOWS
  const FString Base=FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"));
  const FString Script=FPaths::Combine(Base,TEXT("Store"),TEXT("Coyote-Store.ps1"));
  if(!FPaths::FileExists(Script)){Say(TEXT("Store needs 8.0 install."));return FReply::Handled();}
  const FString Id(Sku);
  if(Id!=TEXT("fan-hogwarts-pc")&&Id!=TEXT("fan-gta-v-xbox")&&
     Id!=TEXT("gmg-death-stranding-pc")&&Id!=TEXT("gmg-american-arcadia-pc")){
    Say(TEXT("Unknown retail listing. No checkout opened."));return FReply::Handled();
  }
  const FString Args=FString::Printf(TEXT("-STA -NoProfile -ExecutionPolicy Bypass -File \"%s\" -Action Buy -Sku \"%s\""),*Script,*Id);
  auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,false,false,nullptr,0,*FPaths::GetPath(Script),nullptr,nullptr,nullptr);
  if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("Official purchase handoff opened. Price and availability are confirmed by retailer. No transaction has been recorded."));}
  else Say(TEXT("Store checkout bridge failed to start. No purchase was recorded."));
#endif
  return FReply::Handled();
 }

 FString PickPs5File(){
#if PLATFORM_WINDOWS
  WCHAR Buffer[32768]={}; OPENFILENAMEW D={};
  D.lStructSize=sizeof(D); D.lpstrFilter=L"PS5 files (*.pkg;*.zar;*.bin)\0*.pkg;*.zar;*.bin\0All files (*.*)\0*.*\0\0";
  D.lpstrFile=Buffer; D.nMaxFile=UE_ARRAY_COUNT(Buffer);
  D.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
  if(::GetOpenFileNameW(&D))return FString(Buffer);
#endif
  return FString();
 }
 FString KytyPathFile() const {
  return FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"),TEXT("KytyPath.txt"));
 }
 FString DetectKytyExe() const {
  FString P;
  if(FFileHelper::LoadFileToString(P,*KytyPathFile())){
   P.TrimStartAndEndInline();
   if(FPaths::FileExists(P)&&FPaths::GetCleanFilename(P).Equals(TEXT("kyty_launcher.exe"),ESearchCase::IgnoreCase))return P;
  }
  const FString L=FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA"));
  const FString Candidate=FPaths::Combine(L,TEXT("COYOTE X"),TEXT("Emulators"),TEXT("KytyPS5"),TEXT("kyty_launcher.exe"));
  return FPaths::FileExists(Candidate)?Candidate:FString();
 }
 FReply AddPs5Game(){
  const FString P=PickPs5File();
  if(P.IsEmpty())return FReply::Handled();
  const FString Ext=FPaths::GetExtension(P);
  if(!FPaths::FileExists(P)||!(Ext.Equals(TEXT("pkg"),ESearchCase::IgnoreCase)||
     Ext.Equals(TEXT("zar"),ESearchCase::IgnoreCase)||
     FPaths::GetCleanFilename(P).Equals(TEXT("eboot.bin"),ESearchCase::IgnoreCase))){
   Say(TEXT("Choose a PS5 .pkg, .zar or eboot.bin file. ISO is not directly supported."));return FReply::Handled();
  }
  const FString Entry=TEXT("PS5|")+P;
  if(GamePath.IsValid())GamePath->SetText(FText::FromString(P));
  SelectedGameEntry=Entry;
  Remember(Entry);
  if(Ext.Equals(TEXT("pkg"),ESearchCase::IgnoreCase))
   Say(TEXT("PS5 PKG added for read-only diagnostics. KytyPS5 cannot directly launch a PKG."));
  return FReply::Handled();
 }
 FReply DiagnosePs5(const FString& Entry){
  const FString P=EntryPath(Entry);
  if(!IsPs5Entry(Entry)||!FPaths::FileExists(P)){Say(TEXT("PS5 game file not found."));return FReply::Handled();}
  const FString Ext=FPaths::GetExtension(P).ToLower();
  TArray<FString> Lines;
  Lines.Add(TEXT("COYOTE X | PS5 read-only file report"));
  Lines.Add(TEXT("Path: ")+P);
  Lines.Add(FString::Printf(TEXT("Size: %lld bytes"),static_cast<long long>(IFileManager::Get().FileSize(*P))));
  FString Result;
  if(Ext==TEXT("pkg")){
   uint8 B[4]={0,0,0,0};
   TUniquePtr<FArchive> Reader(IFileManager::Get().CreateFileReader(*P));
   if(Reader.IsValid()&&Reader->TotalSize()>=4)Reader->Serialize(B,4);
   Lines.Add(FString::Printf(TEXT("PKG header: %02X %02X %02X %02X"),B[0],B[1],B[2],B[3]));
   Result=TEXT("PKG can be catalogued, but not directly launched by KytyPS5.");
   if(B[0]!=0x7F||B[1]!=0x43||B[2]!=0x4E||B[3]!=0x54)
    Result+=TEXT(" Unrecognized common PKG header.");
  }else if(Ext==TEXT("zar"))Result=TEXT("ZArchive is a possible KytyPS5 game input; not tested.");
  else if(FPaths::GetCleanFilename(P).Equals(TEXT("eboot.bin"),ESearchCase::IgnoreCase))
   Result=TEXT("Found eboot.bin; extracted game folder may be bootable; not tested.");
  else Result=TEXT("Unsupported input.");
  Lines.Add(TEXT("Result: ")+Result);
  Lines.Add(TEXT("KytyPS5: ")+(DetectKytyExe().IsEmpty()?TEXT("not installed"):DetectKytyExe()));
  Lines.Add(TEXT("No game code executed; no decryption or extraction attempted."));
  const FString Report=FPaths::ProjectSavedDir()/TEXT("CoyotePs5Report.txt");
  if(FFileHelper::SaveStringArrayToFile(Lines,*Report))Say(Result+TEXT("\nReport: ")+Report);
  else Say(Result+TEXT("\nCould not save diagnostics."));
  return FReply::Handled();
 }
 FReply LaunchPs5(const FString& Entry){
  const FString P=EntryPath(Entry);
  if(!IsPs5Entry(Entry)||!FPaths::FileExists(P)){Say(TEXT("PS5 game file not found."));return FReply::Handled();}
  const FString Ext=FPaths::GetExtension(P);
  if(Ext.Equals(TEXT("pkg"),ESearchCase::IgnoreCase))return RunPs5Tool(TEXT("FirstBoot"));
  const bool Zar=Ext.Equals(TEXT("zar"),ESearchCase::IgnoreCase);
  const bool Boot=FPaths::GetCleanFilename(P).Equals(TEXT("eboot.bin"),ESearchCase::IgnoreCase);
  if(!Zar&&!Boot){Say(TEXT("KytyPS5 supports extracted eboot.bin folders or .zar files."));return FReply::Handled();}
  FString Launcher=KytyPath.IsValid()?KytyPath->GetText().ToString():FString();
  Launcher.TrimStartAndEndInline();
  if(!FPaths::FileExists(Launcher))Launcher=DetectKytyExe();
  if(!FPaths::FileExists(Launcher)){Say(TEXT("Install KytyPS5 in Engine Center first."));return FReply::Handled();}
  const FString Emulator=FPaths::Combine(FPaths::GetPath(Launcher),TEXT("kyty_emulator.exe"));
  if(!FPaths::FileExists(Emulator)){Say(TEXT("Missing kyty_emulator.exe beside launcher. Check installation."));return FReply::Handled();}
  const FString G=Boot?FPaths::GetPath(P):P;
  if(G.Contains(TEXT("\""))){Say(TEXT("Invalid game path."));return FReply::Handled();}
  const FString Args=FString::Printf(TEXT("--game \"%s\""),*G);
  auto H=FPlatformProcess::CreateProc(*Emulator,*Args,true,false,false,nullptr,0,*FPaths::GetPath(Emulator),nullptr,nullptr,nullptr);
  if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("PS5 emulator launch requested; game compatibility is not verified. Check emulator logs."));}
  else Say(TEXT("KytyPS5 failed to start. Check Vulkan 1.3, GPU driver and emulator files."));
  return FReply::Handled();
 }
 FReply OpenKyty(){
  FString P=KytyPath.IsValid()?KytyPath->GetText().ToString():FString();
  P.TrimStartAndEndInline();
  if(!FPaths::FileExists(P))P=DetectKytyExe();
  if(!FPaths::FileExists(P)){Say(TEXT("Install KytyPS5 or select kyty_launcher.exe."));return FReply::Handled();}
  if(!FPaths::GetCleanFilename(P).Equals(TEXT("kyty_launcher.exe"),ESearchCase::IgnoreCase)){
   Say(TEXT("Choose kyty_launcher.exe from official KytyPS5 release."));return FReply::Handled();
  }
  if(KytyPath.IsValid())KytyPath->SetText(FText::FromString(P));
  return OpenEngine(KytyPath);
 }
 FReply InstallKyty(){
  // User-initiated, pinned upstream download. A SHA-256 mismatch blocks installation.
  const FString Script=
    TEXT("$ErrorActionPreference='Stop'\r\n")
    TEXT("$work=$null\r\n")
    TEXT("$base=Join-Path $env:LOCALAPPDATA 'COYOTE X'\r\n")
    TEXT("$target=Join-Path (Join-Path $base 'Emulators') 'KytyPS5'\r\n")
    TEXT("$log=Join-Path $base 'KytyInstall.log'\r\n")
    TEXT("try {\r\n")
    TEXT(" [Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12\r\n")
    TEXT(" $url='https://github.com/KytyPS5/KytyPS5/releases/download/KytyPS5-2026-11-30-86a5da1/KytyPS5-2026-11-30-86a5da1-Windows-x64.zip'\r\n")
    TEXT(" $expected='5966e12660199c9d58f7a64de88eb84592f9bc0f869816496655ee1b2f82354b'\r\n")
    TEXT(" $work=Join-Path $env:TEMP ('coyote_kyty_'+[guid]::NewGuid().ToString('N'))\r\n")
    TEXT(" New-Item -ItemType Directory -Path $work -Force | Out-Null\r\n")
    TEXT(" $zip=Join-Path $work 'kyty.zip'\r\n")
    TEXT(" Invoke-WebRequest -Uri $url -OutFile $zip -UseBasicParsing\r\n")
    TEXT(" if((Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash -ne $expected){throw 'SHA256 mismatch: download rejected'}\r\n")
    TEXT(" $folder=Join-Path $work 'unpacked'\r\n")
    TEXT(" Expand-Archive -LiteralPath $zip -DestinationPath $folder -Force\r\n")
    TEXT(" $exe=Get-ChildItem -LiteralPath $folder -Filter 'kyty_launcher.exe' -File -Recurse | Select-Object -First 1\r\n")
    TEXT(" if(!$exe){throw 'kyty_launcher.exe not found in archive'}\r\n")
    TEXT(" $source=Split-Path -Parent $exe.FullName\r\n")
    TEXT(" if(!(Test-Path -LiteralPath (Join-Path $source 'kyty_emulator.exe'))){throw 'kyty_emulator.exe missing'}\r\n")
    TEXT(" New-Item -ItemType Directory -Path $target -Force | Out-Null\r\n")
    TEXT(" Copy-Item -Path (Join-Path $source '*') -Destination $target -Recurse -Force\r\n")
    TEXT(" $installed=Join-Path $target 'kyty_launcher.exe'\r\n")
    TEXT(" [IO.File]::WriteAllText((Join-Path $base 'KytyPath.txt'),$installed)\r\n")
    TEXT(" [IO.File]::WriteAllText($log,('SUCCESS: '+$installed))\r\n")
    TEXT(" Write-Host ('Installed '+$installed)\r\n")
    TEXT("} catch {\r\n")
    TEXT(" [IO.File]::WriteAllText($log,('ERROR: '+$_))\r\n")
    TEXT(" Write-Host ('KytyPS5 installation failed: '+$_)\r\n")
    TEXT(" exit 1\r\n")
    TEXT("} finally {\r\n")
    TEXT(" if($work -and (Test-Path -LiteralPath $work)){Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue}\r\n")
    TEXT("}\r\n");
  const FString ScriptPath=FPaths::Combine(FPlatformProcess::UserTempDir(),TEXT("CoyoteKytyInstall.ps1"));
  if(!FFileHelper::SaveStringToFile(Script,*ScriptPath)){Say(TEXT("Could not stage KytyPS5 installer."));return FReply::Handled();}
#if PLATFORM_WINDOWS
  const FString Args=FString::Printf(TEXT("-NoProfile -ExecutionPolicy Bypass -File \"%s\""),*ScriptPath);
  auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,false,false,nullptr,0,FPlatformProcess::UserTempDir(),nullptr,nullptr,nullptr);
  if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("Official KytyPS5 download started with SHA-256 verification. Check KytyInstall.log in LOCALAPPDATA/COYOTE X, then OPEN KYTYPS5."));}
  else Say(TEXT("PowerShell install did not start. Try the official KytyPS5 Releases page."));
#else
  Say(TEXT("Automatic KytyPS5 installation is Windows-only."));
#endif
  return FReply::Handled();
 }


 // PS4 integration: original COYOTE X UI drives separately licensed shadPS4.
 FString DetectShadExe() const {
  const FString Root=FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"));
  FString Saved;
  if(FFileHelper::LoadFileToString(Saved,*(Root/TEXT("ShadPS4Path.txt")))){
   Saved.TrimStartAndEndInline();if(FPaths::FileExists(Saved))return Saved;
  }
  const FString Dir=Root/TEXT("Emulators")/TEXT("ShadPS4");
  for(const TCHAR* N : {TEXT("shadPS4.exe"),TEXT("shadps4.exe"),TEXT("shadPS4-sdl.exe")}){
   const FString P=Dir/N;
   if(FPaths::FileExists(P))return P;
  }
  return FString();
 }
 FString PickPs4File(){
#if PLATFORM_WINDOWS
  WCHAR B[32768]={};OPENFILENAMEW D={};D.lStructSize=sizeof(D);
  D.lpstrFilter=L"PS4 ELF / EBOOT (*.elf;*.bin)\0*.elf;*.bin\0All files (*.*)\0*.*\0\0";
  D.lpstrFile=B;D.nMaxFile=UE_ARRAY_COUNT(B);
  D.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
  if(::GetOpenFileNameW(&D))return FString(B);
#endif
  return FString();
 }
 FReply AddPs4Game(){
  const FString P=PickPs4File();if(P.IsEmpty())return FReply::Handled();
  if(!FPaths::FileExists(P)||!(FPaths::GetExtension(P).Equals(TEXT("elf"),ESearchCase::IgnoreCase)||
      FPaths::GetCleanFilename(P).Equals(TEXT("eboot.bin"),ESearchCase::IgnoreCase))){
   Say(TEXT("Choose legally dumped PS4 .elf or eboot.bin. Encrypted PS4 PKG cannot be directly booted."));return FReply::Handled();
  }
  const FString Entry=TEXT("PS4|")+P;
  if(GamePath.IsValid())GamePath->SetText(FText::FromString(P));
  SelectedGameEntry=Entry;Remember(Entry);return FReply::Handled();
 }
 FReply LaunchPs4(const FString& Entry){
  const FString Game=EntryPath(Entry);
  if(!IsPs4Entry(Entry)||!FPaths::FileExists(Game)){
   Say(TEXT("PS4 game executable missing."));return FReply::Handled();
  }
  if(!(FPaths::GetExtension(Game).Equals(TEXT("elf"),ESearchCase::IgnoreCase)||
       FPaths::GetCleanFilename(Game).Equals(TEXT("eboot.bin"),ESearchCase::IgnoreCase))||
       Game.Contains(TEXT("\""))){
   Say(TEXT("PS4 game must be ELF/eboot.bin, not a PKG."));return FReply::Handled();
  }
  const FString Exe=DetectShadExe();
  if(!FPaths::FileExists(Exe)){Say(TEXT("shadPS4 missing; use COYOTE ENGINE HUB > INSTALL / REPAIR ALL ENGINES."));return FReply::Handled();}
  const FString Args=FString::Printf(TEXT("\"%s\""),*Game);
  auto H=FPlatformProcess::CreateProc(*Exe,*Args,true,false,false,nullptr,0,*FPaths::GetPath(Exe),nullptr,nullptr,nullptr);
  if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("PS4 launch requested via shadPS4. Compatibility not guaranteed; consult emulator logs."));}
  else Say(TEXT("shadPS4 did not start. Check Engine Hub diagnostics."));
  return FReply::Handled();
 }
 FReply OpenShadPs4(){
  const FString Exe=DetectShadExe();
  if(!FPaths::FileExists(Exe)){Say(TEXT("shadPS4 missing; use INSTALL / REPAIR ALL ENGINES."));return FReply::Handled();}
  auto H=FPlatformProcess::CreateProc(*Exe,TEXT(""),true,false,false,nullptr,0,*FPaths::GetPath(Exe),nullptr,nullptr,nullptr);
  if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("Started shadPS4 core from COYOTE ENGINE HUB."));}
  else Say(TEXT("Cannot launch shadPS4; inspect diagnostics."));
  return FReply::Handled();
 }

 FString PickPs3File(){
 #if PLATFORM_WINDOWS
  WCHAR Buffer[32768]={}; OPENFILENAMEW D={};
  D.lStructSize=sizeof(D);
  D.lpstrFilter=L"PS3 images and EBOOT (*.iso;*.bin)\0*.iso;*.bin\0All files (*.*)\0*.*\0\0";
  D.lpstrFile=Buffer; D.nMaxFile=UE_ARRAY_COUNT(Buffer);
  D.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
  if(::GetOpenFileNameW(&D))return FString(Buffer);
 #endif
  return FString();
 }
 static bool IsPs3Entry(const FString& Entry){return Entry.StartsWith(TEXT("PS3|"),ESearchCase::CaseSensitive);}
 static bool IsPs5Entry(const FString& E){return E.StartsWith(TEXT("PS5|"),ESearchCase::CaseSensitive);}
  static bool IsPs4Entry(const FString& E){return E.StartsWith(TEXT("PS4|"),ESearchCase::CaseSensitive);}
 static FString EntryPath(const FString& E){return (IsPs3Entry(E)||IsPs4Entry(E)||IsPs5Entry(E))?E.Mid(4):E;}
 static FString DisplayPs3Name(const FString& Entry){
  const FString P=EntryPath(Entry);
  if(FPaths::GetCleanFilename(P).Equals(TEXT("EBOOT.BIN"),ESearchCase::IgnoreCase)){
   FString G=FPaths::GetPath(P);
   if(FPaths::GetCleanFilename(G).Equals(TEXT("USRDIR"),ESearchCase::IgnoreCase))G=FPaths::GetPath(G);
   if(FPaths::GetCleanFilename(G).Equals(TEXT("PS3_GAME"),ESearchCase::IgnoreCase))G=FPaths::GetPath(G);
   return FPaths::GetCleanFilename(G);
  }
  return FPaths::GetBaseFilename(P);
 }
 FString Rpcs3PathFile() const {
  return FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"),TEXT("RPCS3Path.txt"));
 }
 FString DetectRpcs3Exe() const {
  FString Saved;
  if(FFileHelper::LoadFileToString(Saved,*Rpcs3PathFile())){
   Saved.TrimStartAndEndInline();
   if(FPaths::FileExists(Saved)&&FPaths::GetExtension(Saved).Equals(TEXT("exe"),ESearchCase::IgnoreCase))return Saved;
  }
  const FString L=FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA"));
  const FString Candidate=FPaths::Combine(L,TEXT("COYOTE X"),TEXT("Emulators"),TEXT("RPCS3"),TEXT("rpcs3.exe"));
  return FPaths::FileExists(Candidate)?Candidate:FString();
 }
 FReply AddPs3Game(){
  const FString P=PickPs3File();
  if(P.IsEmpty())return FReply::Handled();
  if(!FPaths::FileExists(P)){Say(TEXT("PS3 game file not found."));return FReply::Handled();}
  const FString Ext=FPaths::GetExtension(P);
  if(!Ext.Equals(TEXT("iso"),ESearchCase::IgnoreCase)&&!FPaths::GetCleanFilename(P).Equals(TEXT("EBOOT.BIN"),ESearchCase::IgnoreCase)){
   Say(TEXT("Choose a PS3 ISO or an extracted PS3_GAME/USRDIR/EBOOT.BIN."));
   return FReply::Handled();
  }
  const FString Entry=TEXT("PS3|")+P;
  if(GamePath.IsValid())GamePath->SetText(FText::FromString(P));
  SelectedGameEntry=Entry;
  Remember(Entry);
  return FReply::Handled();
 }
 FString XeniaPathFile() const {
  return FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")), TEXT("COYOTE X"), TEXT("XeniaPath.txt"));
 }
 FString DetectXeniaExe() const {
  FString Saved;
  if (FFileHelper::LoadFileToString(Saved, *XeniaPathFile())) {
   Saved.TrimStartAndEndInline();
   if (FPaths::FileExists(Saved) && FPaths::GetExtension(Saved).Equals(TEXT("exe"), ESearchCase::IgnoreCase)) return Saved;
  }
  const FString Local = FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA"));
  if (Local.IsEmpty()) return FString();
  for (const TCHAR* Filename : {TEXT("xenia_canary.exe"), TEXT("xenia.exe")}) {
   const FString Candidate=FPaths::Combine(Local,TEXT("COYOTE X"),TEXT("Emulators"),TEXT("Xenia"),Filename);
   if (FPaths::FileExists(Candidate)) return Candidate;
  }
  return FString();
 }
 FReply SelectExe(TSharedPtr<SEditableTextBox> Field) {
  FString P=PickExe();
  if(!P.IsEmpty()) {
   Field->SetText(FText::FromString(P));
   if(Field==XeniaPath || Field==RpcsPath || Field==KytyPath || Field==KytyPlusPath) {
    const FString Settings=(Field==XeniaPath)?XeniaPathFile():(Field==RpcsPath)?Rpcs3PathFile():(Field==KytyPath)?KytyPathFile():KytyPlusPathFile();
    IFileManager::Get().MakeDirectory(*FPaths::GetPath(Settings),true);
    FFileHelper::SaveStringToFile(P,*Settings);
   }
  }
  return FReply::Handled();
 }
 FReply OpenEngine(TSharedPtr<SEditableTextBox> Field){FString P=Field->GetText().ToString();P.TrimStartAndEndInline();if(!FPaths::FileExists(P)||!FPaths::GetExtension(P).Equals(TEXT("exe"),ESearchCase::IgnoreCase)){Say(TEXT("Select a trusted emulator executable first."));return FReply::Handled();}auto H=FPlatformProcess::CreateProc(*P,TEXT(""),true,false,false,nullptr,0,*FPaths::GetPath(P),nullptr,nullptr,nullptr);if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("Emulator process started."));}else Say(TEXT("Could not start emulator. Check emulator files and Windows logs."));return FReply::Handled();}
 FReply OpenXenia(){
  FString P=XeniaPath.IsValid()?XeniaPath->GetText().ToString():FString();
  P.TrimStartAndEndInline();
  if(!FPaths::FileExists(P))P=DetectXeniaExe();
  if(P.IsEmpty()||!FPaths::FileExists(P)||!FPaths::GetExtension(P).Equals(TEXT("exe"),ESearchCase::IgnoreCase)){
   Say(TEXT("Xenia not found. Install it or choose xenia_canary.exe with BROWSE EXE."));
   return FReply::Handled();
  }
  XeniaPath->SetText(FText::FromString(P));
  return OpenEngine(XeniaPath);
 }
 static bool IsXbox360File(const FString& P){
  const FString Ext=FPaths::GetExtension(P);
  return Ext.Equals(TEXT("iso"),ESearchCase::IgnoreCase)||Ext.Equals(TEXT("xex"),ESearchCase::IgnoreCase);
 }
 static bool IsAllowedLibraryFile(const FString& P){
  return IsXbox360File(P)||FPaths::GetExtension(P).Equals(TEXT("exe"),ESearchCase::IgnoreCase);
 }
 static FString DisplayGameName(const FString& P){
  if(IsPs3Entry(P))return DisplayPs3Name(P);
  if(IsPs4Entry(P))return FPaths::GetCleanFilename(EntryPath(P)).Equals(TEXT("eboot.bin"),ESearchCase::IgnoreCase)?FPaths::GetCleanFilename(FPaths::GetPath(EntryPath(P))):FPaths::GetBaseFilename(EntryPath(P));
  if(IsPs5Entry(P))return FPaths::GetCleanFilename(EntryPath(P)).Equals(TEXT("eboot.bin"),ESearchCase::IgnoreCase)?FPaths::GetCleanFilename(FPaths::GetPath(EntryPath(P))):FPaths::GetBaseFilename(EntryPath(P));
  if(FPaths::GetCleanFilename(P).Equals(TEXT("default.xex"),ESearchCase::IgnoreCase)){
   return FPaths::GetCleanFilename(FPaths::GetPath(P));
  }
  return FPaths::GetBaseFilename(P);
 }
 FReply LaunchXbox360(const FString& Game){
  FString P=Game;P.TrimStartAndEndInline();
  if(!FPaths::FileExists(P)||!IsXbox360File(P)){
   Say(TEXT("Choose a valid Xbox 360 ISO or XEX game file first."));
   return FReply::Handled();
  }
  FString Exe=XeniaPath.IsValid()?XeniaPath->GetText().ToString():FString();
  Exe.TrimStartAndEndInline();
  if(!FPaths::FileExists(Exe))Exe=DetectXeniaExe();
  if(!FPaths::FileExists(Exe)||!FPaths::GetExtension(Exe).Equals(TEXT("exe"),ESearchCase::IgnoreCase)){
   Say(TEXT("Xenia not found. Open Engine Center, choose xenia_canary.exe, and try again."));
   return FReply::Handled();
  }
  if(XeniaPath.IsValid())XeniaPath->SetText(FText::FromString(Exe));
  const FString Args=FString::Printf(TEXT("\"%s\""),*P);
  auto H=FPlatformProcess::CreateProc(*Exe,*Args,true,false,false,nullptr,0,*FPaths::GetPath(Exe),nullptr,nullptr,nullptr);
  if(H.IsValid()){
   FPlatformProcess::CloseProc(H);
   Say(TEXT("Started in Xenia: ")+DisplayGameName(P));
  }else{
   Say(TEXT("Unable to start Xenia with game. Verify file path and emulator installation."));
  }
  return FReply::Handled();
 }
 FReply OpenRpcs3(){
  FString P=RpcsPath.IsValid()?RpcsPath->GetText().ToString():FString();
  P.TrimStartAndEndInline();
  if(!FPaths::FileExists(P))P=DetectRpcs3Exe();
  if(!FPaths::FileExists(P)){
   Say(TEXT("RPCS3 not found. Select rpcs3.exe in Engine Center using BROWSE EXE."));
   return FReply::Handled();
  }
  if(RpcsPath.IsValid())RpcsPath->SetText(FText::FromString(P));
  return OpenEngine(RpcsPath);
 }
 FReply LaunchPs3(const FString& Entry){
  const FString P=EntryPath(Entry);
  if(!IsPs3Entry(Entry)||!FPaths::FileExists(P)){
   Say(TEXT("PS3 game not found; re-add it from its current location."));
   return FReply::Handled();
  }
  FString Exe=RpcsPath.IsValid()?RpcsPath->GetText().ToString():FString();
  Exe.TrimStartAndEndInline();if(!FPaths::FileExists(Exe))Exe=DetectRpcs3Exe();
  if(!FPaths::FileExists(Exe)){
   Say(TEXT("RPCS3 not configured; select rpcs3.exe in Engine Center."));
   return FReply::Handled();
  }
  if(RpcsPath.IsValid())RpcsPath->SetText(FText::FromString(Exe));
  const bool Iso=FPaths::GetExtension(P).Equals(TEXT("iso"),ESearchCase::IgnoreCase);
  const FString Args=Iso?FString():FString::Printf(TEXT("--no-gui \"%s\""),*P);
  auto H=FPlatformProcess::CreateProc(*Exe,*Args,true,false,false,nullptr,0,*FPaths::GetPath(Exe),nullptr,nullptr,nullptr);
  if(H.IsValid()){
   FPlatformProcess::CloseProc(H);
   Say(Iso?TEXT("RPCS3 opened. Use File > Add ISO Games to import PS3 ISO. A disc key may be required."):TEXT("RPCS3 start requested. Check the game window and RPCS3.log."));
  }else Say(TEXT("RPCS3 could not start. Check emulator files and firmware."));
  return FReply::Handled();
 }
 FReply OpenSite(const TCHAR* URL){FPlatformProcess::LaunchURL(URL,nullptr,nullptr);return FReply::Handled();}

 TSharedPtr<STextBlock> Status;
 TSharedPtr<SEditableTextBox> UpdatePath;

 FString OnlineURL, OnlineName;
 FReply Shortcut(){FString R=InstalledRoot();if(R.IsEmpty())return FReply::Handled();
 FString E=R/TEXT("CoyoteX.exe");E.ReplaceInline(TEXT("'"),TEXT("''"));R.ReplaceInline(TEXT("'"),TEXT("''"));
 FString A=FString::Printf(TEXT("-NoProfile -NonInteractive -Command \"$s=New-Object -ComObject WScript.Shell; $l=$s.CreateShortcut([IO.Path]::Combine([Environment]::GetFolderPath('Desktop'),'COYOTE X Cinematic.lnk')); $l.TargetPath='%s'; $l.WorkingDirectory='%s'; $l.IconLocation='%s,0'; $l.Save()\""),*E,*R,*E);
 auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*A,true,true,true,nullptr,0,nullptr,nullptr,nullptr,nullptr);if(H.IsValid())FPlatformProcess::CloseProc(H);return FReply::Handled();}

 bool OnlineBusy=false;
 FReply BuildAndInstall(){
 if(Busy||OnlineBusy)return FReply::Handled();
 FString R=InstalledRoot();
 
 // Resolve redirected Desktop through PowerShell in the worker.
 if(R.IsEmpty()){Say(TEXT("Installed root not found."));return FReply::Handled();}
 FString Safe=R;Safe.ReplaceInline(TEXT("'"),TEXT("''"));
 FString Script=FString::Printf(TEXT("$ErrorActionPreference='Stop'\n$root='%s'\n$desktop=[Environment]::GetFolderPath('Desktop')\n$builder=Join-Path $desktop 'updater/Build-Update.ps1'\n$log=Join-Path $env:LOCALAPPDATA 'CoyoteX-background-update.log'\n$pathFile=Join-Path $env:LOCALAPPDATA 'CoyoteX-background-update.zip-path.txt'\nRemove-Item -LiteralPath $pathFile -ErrorAction SilentlyContinue\ntry {\nif (!(Test-Path -LiteralPath $builder)) { throw 'Builder not found' }\n$v=[version](Get-Content -LiteralPath (Join-Path $root 'CoyoteVersion.txt') -Raw).Trim()\n$next=[version]::new($v.Major,$v.Minor,($v.Build+1))\n$zip=Join-Path $desktop ('COYOTE-X-UPDATE-'+$next+'.zip')\n$started=[DateTime]::UtcNow\n& powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $builder *> $log\nif ($LASTEXITCODE -ne 0) { throw 'Builder failed' }\nif (!(Test-Path -LiteralPath $zip) -or (Get-Item -LiteralPath $zip).LastWriteTimeUtc -lt $started) { throw 'Fresh ZIP not found' }\nSet-Content -LiteralPath $pathFile -Value $zip -Encoding UTF8\n} catch { $_ | Out-File -Append $log; exit 1 }\nexit 0\n"),*Safe);
 FString Temp=FPaths::CreateTempFilename(FPlatformProcess::UserTempDir(),TEXT("CoyoteBuild"),TEXT(".ps1"));
 if(!FFileHelper::SaveStringToFile(Script,*Temp)){Say(TEXT("Cannot stage background builder."));return FReply::Handled();}
 OnlineBusy=true;Say(TEXT("Building signed update in background. See LOCALAPPDATA/CoyoteX-background-update.log."));
 Async(EAsyncExecution::ThreadPool,[this,Temp](){
 FString Args=FString::Printf(TEXT("-NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"%s\""),*Temp);
 auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,true,true,nullptr,0,nullptr,nullptr,nullptr,nullptr);
 int32 Code=-1;if(H.IsValid()){FPlatformProcess::WaitForProc(H);FPlatformProcess::GetProcReturnCode(H,&Code);FPlatformProcess::CloseProc(H);}
 IFileManager::Get().Delete(*Temp);
 AsyncTask(ENamedThreads::GameThread,[this,Code](){OnlineBusy=false;if(Code!=0){Say(TEXT("Build failed. See LOCALAPPDATA/CoyoteX-background-update.log."));return;}
 FString Z;
 FString PathFile=FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("CoyoteX-background-update.zip-path.txt"));
 FFileHelper::LoadFileToString(Z,*PathFile);Z.TrimStartAndEndInline();
 if(Z.IsEmpty()||!FPaths::FileExists(Z)){Say(TEXT("Build complete; signed ZIP path not found. Select local ZIP manually."));return;}
 UpdatePath->SetText(FText::FromString(Z));InstallUpdateInternal(false);
 });});return FReply::Handled();}

 FString InstalledRoot(){FString R=FPaths::ConvertRelativePathToFull(FPlatformProcess::BaseDir());for(int32 I=0;I<7;++I){FPaths::NormalizeDirectoryName(R);if(FPaths::FileExists(R/TEXT("LocalUpdater.ps1"))&&FPaths::FileExists(R/TEXT("CoyoteX.exe")))return R;R=FPaths::GetPath(R);}return FString();}
 FReply CheckOnline(){
 if(Busy||OnlineBusy)return FReply::Handled();
 OnlineURL.Reset();OnlineName.Reset();OnlineBusy=true;Say(TEXT("Checking GitHub releases..."));
 auto Q=FHttpModule::Get().CreateRequest();
 Q->SetURL(TEXT("https://api.github.com/repos/kobyj609-hash/COYOTE-X-Update-/releases/latest"));
 Q->SetHeader(TEXT("User-Agent"),TEXT("COYOTE-X"));Q->SetHeader(TEXT("Accept"),TEXT("application/vnd.github+json"));Q->SetVerb(TEXT("GET"));
 Q->OnProcessRequestComplete().BindLambda([this](FHttpRequestPtr,FHttpResponsePtr P,bool Ok){
 OnlineBusy=false;
 if(!Ok||!P.IsValid()||P->GetResponseCode()!=200){Say(TEXT("GitHub release check failed."));return;}
 TSharedPtr<FJsonObject> J;auto Reader=TJsonReaderFactory<>::Create(P->GetContentAsString());
 if(!FJsonSerializer::Deserialize(Reader,J)||!J.IsValid()){Say(TEXT("Invalid release response."));return;}
 const TArray<TSharedPtr<FJsonValue>>* Assets=nullptr;
 if(!J->TryGetArrayField(TEXT("assets"),Assets)){Say(TEXT("No update assets."));return;}
 FString Local;FFileHelper::LoadFileToString(Local,*(InstalledRoot()/TEXT("CoyoteVersion.txt")));Local.TrimStartAndEndInline();
 for(const auto& A:*Assets){auto O=A->AsObject();if(!O.IsValid())continue;FString N,U;double Bytes=0;
 if(!O->TryGetStringField(TEXT("name"),N)||!O->TryGetStringField(TEXT("browser_download_url"),U)||!O->TryGetNumberField(TEXT("size"),Bytes))continue;
 if(!N.StartsWith(TEXT("COYOTE-X-UPDATE-"))||!N.EndsWith(TEXT(".zip"))||N!=FPaths::GetCleanFilename(N)||Bytes<=0||Bytes>536870912||!U.StartsWith(TEXT("https://github.com/kobyj609-hash/COYOTE-X-Update-/releases/download/")))continue;
 FString V=N.Mid(FCString::Strlen(TEXT("COYOTE-X-UPDATE-")),N.Len()-FCString::Strlen(TEXT("COYOTE-X-UPDATE-"))-4);TArray<FString> Parts,Old;V.ParseIntoArray(Parts,TEXT("."));Local.ParseIntoArray(Old,TEXT("."));
 if(Parts.Num()!=3||Old.Num()!=3)continue;bool Valid=true;for(auto& X:Parts)Valid=Valid&&X.IsNumeric();for(auto& X:Old)Valid=Valid&&X.IsNumeric();if(!Valid)continue;
 int32 C=0;for(int32 I=0;I<3&&C==0;++I){int32 L=FCString::Atoi(*Parts[I]),R=FCString::Atoi(*Old[I]);C=L>R?1:L<R?-1:0;}if(C<=0)continue;
 OnlineURL=U;OnlineName=N;Say(TEXT("Update available: ")+N+TEXT(" | Click Download & install."));return;}
 Say(TEXT("No newer compatible update asset found. Check installed version marker."));});
 if(!Q->ProcessRequest()){OnlineBusy=false;Say(TEXT("Could not start GitHub request."));}return FReply::Handled();}
 FReply DownloadOnline(){
 if(Busy||OnlineBusy||OnlineURL.IsEmpty()){Say(TEXT("Check for updates first."));return FReply::Handled();}
 OnlineBusy=true;Say(TEXT("Downloading update from GitHub..."));
 auto Q=FHttpModule::Get().CreateRequest();Q->SetURL(OnlineURL);Q->SetVerb(TEXT("GET"));Q->SetHeader(TEXT("User-Agent"),TEXT("COYOTE-X"));
 Q->OnProcessRequestComplete().BindLambda([this](FHttpRequestPtr,FHttpResponsePtr P,bool Ok){
 OnlineBusy=false;
 if(!Ok||!P.IsValid()||P->GetResponseCode()!=200||P->GetContent().Num()<4||P->GetContent().Num()>536870912){Say(TEXT("Update download failed."));return;}
 FString D=FPaths::ProjectSavedDir()/TEXT("Updates");IFileManager::Get().MakeDirectory(*D,true);FString Z=D/OnlineName;
 if(!FFileHelper::SaveArrayToFile(P->GetContent(),*Z)){Say(TEXT("Cannot save update ZIP."));return;}
 UpdatePath->SetText(FText::FromString(FPaths::ConvertRelativePathToFull(Z)));Say(TEXT("Downloaded. Local updater will verify signature."));InstallUpdate();});
 if(!Q->ProcessRequest()){OnlineBusy=false;Say(TEXT("Could not start download."));}return FReply::Handled();}
 FReply BrowseUpdate(){
#if PLATFORM_WINDOWS
 WCHAR Buffer[32768]={};
 OPENFILENAMEW Dialog={};
 Dialog.lStructSize=sizeof(Dialog);
 Dialog.lpstrFilter=L"Update ZIP (*.zip)\0*.zip\0\0";
 Dialog.lpstrFile=Buffer;
 Dialog.nMaxFile=UE_ARRAY_COUNT(Buffer);
 Dialog.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
 Dialog.lpstrTitle=L"Select signed COYOTE X update";
 if(::GetOpenFileNameW(&Dialog)){UpdatePath->SetText(FText::FromString(Buffer));Say(TEXT("ZIP selected. Signature will be checked during installation."));}
#endif
 return FReply::Handled();}
 FReply InstallUpdate(){return InstallUpdateInternal(true);}
 FReply InstallUpdateInternal(bool Confirm){
 if(Busy||OnlineBusy)return FReply::Handled();
 FString P=UpdatePath->GetText().ToString(); P.TrimStartAndEndInline(); P=FPaths::ConvertRelativePathToFull(P);
 FString R=InstalledRoot();
 FString Helper=R/TEXT("LocalUpdater.ps1");
 if(GIsEditor||R.IsEmpty()||!FPaths::FileExists(R/TEXT("CoyoteX.exe"))||!FPaths::FileExists(Helper)||!FPaths::FileExists(P)||P.Contains(TEXT("\""))||R.Contains(TEXT("\""))){Say(TEXT("Use packaged app and enter a valid signed update ZIP path."));return FReply::Handled();}
 if(Confirm&&FMessageDialog::Open(EAppMsgType::YesNo,FText::FromString(TEXT("Close launcher and install signed update?")))!=EAppReturnType::Yes)return FReply::Handled();
FString Temp = FPaths::CreateTempFilename(FPlatformProcess::UserTempDir(), TEXT("CoyoteUpdater"), TEXT(".ps1")); 
 if(IFileManager::Get().Copy(*Temp,*Helper)!=COPY_OK){Say(TEXT("Cannot stage updater."));return FReply::Handled();}
 FString Args=FString::Printf(TEXT("-NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"%s\" -Package \"%s\" -Root \"%s\" -LauncherPid %u"),*Temp,*P,*R,FPlatformProcess::GetCurrentProcessId());
auto H = FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"), *Args, true, true, true, nullptr, 0, FPlatformProcess::UserTempDir(), nullptr, nullptr, nullptr);
 if(!H.IsValid()){Say(TEXT("Cannot start updater."));return FReply::Handled();} FPlatformProcess::CloseProc(H); FPlatformMisc::RequestExit(false);return FReply::Handled();}

 TSharedPtr<SBorder> Root;
 TSharedPtr<SVerticalBox> GameCards;
 TSharedPtr<STextBlock> DiagnosticContent;

 void RefreshCards(){
  if(!GameCards)return;
  GameCards->ClearChildren();
  TSharedRef<SHorizontalBox> Row=SNew(SHorizontalBox);
  int32 Index=0;
  for(const auto& Item:Library){
   const FString P=*Item;
   if(Index%3==0){
    Row=SNew(SHorizontalBox);
    GameCards->AddSlot().AutoHeight().Padding(0,0,0,14)[Row];
   }
   auto Tile=SNew(SVerticalBox);
   const FSlateBrush* Poster=IsPs5Entry(P)?static_cast<const FSlateBrush*>(&PS5CoverBrush):
    IsPs4Entry(P)?static_cast<const FSlateBrush*>(&PS4CoverBrush):
    IsPs3Entry(P)?static_cast<const FSlateBrush*>(&PS3CoverBrush):
    IsXbox360File(P)?static_cast<const FSlateBrush*>(&XboxCoverBrush):
    static_cast<const FSlateBrush*>(&ShowcaseBrush);
   Tile->AddSlot().AutoHeight()
    [SNew(SBox).HeightOverride(162)
     [SNew(SBorder).BorderImage(Poster).Padding(12)
      [SNew(SOverlay)
       +SOverlay::Slot()[SNew(SCoyoteNeonArt).Visibility(EVisibility::HitTestInvisible)]
       +SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
        [SNew(SBox).WidthOverride(115).HeightOverride(125)[SNew(SCoyoteMark)]]
       +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top)
        [Text(IsPs5Entry(P)?TEXT("PS5 / EXPERIMENT"):IsPs4Entry(P)?TEXT("PS4 / ENGINE"):IsPs3Entry(P)?TEXT("PS3 / ENGINE"):IsXbox360File(P)?TEXT("XBOX 360"):TEXT("PC GAME"),11,true,FLinearColor(.87f,.80f,1.f,1.f))]]]];
   Tile->AddSlot().AutoHeight().Padding(0,13,0,5)
    [Text(DisplayGameName(P),18,true)];
   Tile->AddSlot().AutoHeight().Padding(0,0,0,12)
    [Text(IsPs5Entry(P)?TEXT("PLAYSTATION 5 / KYTYPS5"):IsPs4Entry(P)?TEXT("PLAYSTATION 4 / SHADPS4"):IsPs3Entry(P)?TEXT("PLAYSTATION 3 / RPCS3"):IsXbox360File(P)?(FPaths::GetExtension(P).Equals(TEXT("iso"),ESearchCase::IgnoreCase)?TEXT("XBOX 360  /  ISO"):TEXT("XBOX 360  /  XEX")):TEXT("LOCAL GAME  /  EXE"),11,true,Muted())];
   Tile->AddSlot().AutoHeight()
    [Action(IsPs5Entry(P)?(FPaths::GetExtension(EntryPath(P)).Equals(TEXT("pkg"),ESearchCase::IgnoreCase)?TEXT("FIRST BOOT PKG"):TEXT("PLAY GAME")):IsPs4Entry(P)?TEXT("PLAY GAME"):IsPs3Entry(P)?TEXT("PLAY GAME"):IsXbox360File(P)?TEXT("PLAY GAME"):TEXT("SELECT GAME"),FOnClicked::CreateLambda([this,P](){
     SelectedGameEntry=P;
     if(GamePath.IsValid())GamePath->SetText(FText::FromString(EntryPath(P)));
     if(IsPs5Entry(P))return LaunchPs5(P);
     if(IsPs4Entry(P))return LaunchPs4(P);
      if(IsPs3Entry(P))return LaunchPs3(P);
     if(IsXbox360File(P))return LaunchXbox360(P);
     Say(TEXT("Selected game: ")+FPaths::GetCleanFilename(P));
     return FReply::Handled();
    }))];
   Row->AddSlot().FillWidth(1).Padding(0,0,10,0)
    [SNew(SBox).HeightOverride(320)[Panel(Tile)]];
   ++Index;
  }
  if(Index%3!=0 && Index>0){
   for(int32 I=Index%3;I<3;++I)Row->AddSlot().FillWidth(1)[SNew(SSpacer)];
  }
  if(Index==0){
   auto Empty=SNew(SHorizontalBox);
   Empty->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0,0,23,0)
    [SNew(SBox).WidthOverride(98).HeightOverride(98)[SNew(SCoyoteMark)]];
   auto EmptyCopy=SNew(SVerticalBox);
   EmptyCopy->AddSlot().AutoHeight()[Heading(TEXT("YOUR COLLECTION STARTS HERE"),21)];
   EmptyCopy->AddSlot().AutoHeight().Padding(0,8,0,12)
    [Text(TEXT("Import your own Xbox 360, PS3, PS4 or PS5 game files. Neon cover art is an original placeholder, not a game screenshot."),14,false,Muted())];
   EmptyCopy->AddSlot().AutoHeight()[Ghost(TEXT("CHOOSE A GAME"),FOnClicked::CreateLambda([this](){return SelectGameFile();}))];
   Empty->AddSlot().FillWidth(1).VAlign(VAlign_Center)[EmptyCopy];
   GameCards->AddSlot().AutoHeight()[Panel(Empty)];
  }
 }

 TArray<TSharedPtr<FString>> Library;
 TSharedPtr<SComboBox<TSharedPtr<FString>>> LibraryBox;
 void Remember(const FString& P){
   for(auto& Item:Library)if(Item.IsValid()&&Item->Equals(P,ESearchCase::IgnoreCase)){Say(TEXT("Game is already in Library."));return;}
   Library.Add(MakeShared<FString>(P));
   TArray<FString> Rows;
   for(auto& Item:Library)if(Item.IsValid())Rows.Add(*Item);
   if(!FFileHelper::SaveStringArrayToFile(Rows,*(FPaths::ProjectSavedDir()/TEXT("CoyoteLibrary.txt")))){
    Library.Pop();Say(TEXT("Could not save Library file; check write permissions."));return;
   }
   if(LibraryBox)LibraryBox->RefreshOptions();
   RefreshCards();
   Say(TEXT("Added to Library: ")+DisplayGameName(P));
  }
 void LoadLibrary(){TArray<FString> Rows; FFileHelper::LoadFileToStringArray(Rows,*(FPaths::ProjectSavedDir()/TEXT("CoyoteLibrary.txt"))); for(auto& P:Rows) if(((IsPs3Entry(P)||IsPs4Entry(P)||IsPs5Entry(P))?FPaths::FileExists(EntryPath(P)):FPaths::FileExists(P)&&IsAllowedLibraryFile(P))) Library.Add(MakeShared<FString>(P));}
 FTSTicker::FDelegateHandle Tick;
 bool Busy=false;
 TSharedPtr<STextBlock> Phase;

 FReply Scan(){if(Busy)return FReply::Handled(); FString Dir=GamePath->GetText().ToString(); if(!FPaths::DirectoryExists(Dir)) Dir=TEXT("D:/Games"); if(!FPaths::DirectoryExists(Dir)){Say(TEXT("Enter a game folder in the title field."));return FReply::Handled();} SetBusy(true); Say(TEXT("Scanning file headers - no execution...")); Async(EAsyncExecution::ThreadPool,[this,Dir](){TArray<FString> Files; IFileManager::Get().FindFilesRecursive(Files,*Dir,TEXT("*"),true,false); TArray<FString> Rows; int32 PE=0, DLL=0, Manifests=0; for(const FString& P:Files){FString Name=FPaths::GetCleanFilename(P); if(Name.Equals(TEXT("appxmanifest.xml"),ESearchCase::IgnoreCase)||Name.Equals(TEXT("MicrosoftGame.Config"),ESearchCase::IgnoreCase)){++Manifests; Rows.Add(TEXT("MANIFEST: ")+P);} TUniquePtr<FArchive> A(IFileManager::Get().CreateFileReader(*P)); if(!A||A->TotalSize()<64)continue; uint16 M=0; *A<<M; if(M!=0x5a4d)continue; A->Seek(60); uint32 Offset=0; *A<<Offset; if(Offset<64||int64(Offset)+24>A->TotalSize())continue; A->Seek(Offset); uint32 Sig=0; uint16 Machine=0; *A<<Sig; *A<<Machine; if(Sig!=0x4550)continue; A->Seek(int64(Offset)+22); uint16 Flags=0; *A<<Flags; if(Flags&0x2000){++DLL;continue;} ++PE; Rows.Add(FString::Printf(TEXT("PE candidate machine=%04x: %s"),Machine,*P));} FString Summary=FString::Printf(TEXT("Scanned %d files | %d executable PE candidates | %d DLLs | %d manifests. No code executed."),Files.Num(),PE,DLL,Manifests); Rows.Insert(Summary,0); FString Report=FPaths::ProjectSavedDir()/TEXT("CoyoteScan.txt"); FFileHelper::SaveStringArrayToFile(Rows,*Report); AsyncTask(ENamedThreads::GameThread,[this,Summary,Report](){SetBusy(false);Say(Summary+TEXT("\n")+Report);});});return FReply::Handled();}
 FReply Browse(){
   if(!GamePath.IsValid()){Say(TEXT("Game field is unavailable."));return FReply::Handled();}
   FString P=GamePath->GetText().ToString();P.TrimStartAndEndInline();
   if(FPaths::FileExists(P)&&IsAllowedLibraryFile(P)){SelectedGameEntry=P;Remember(P);}
   else Say(TEXT("Choose a local .iso, .xex or .exe file before ADD GAME."));
   return FReply::Handled();
  }
 void SetBusy(bool B){Busy=B; if(Phase) Phase->SetText(FText::FromString(B?TEXT("ENGINE SESSION ACTIVE"):TEXT("READY"))); if(auto* V=IConsoleManager::Get().FindConsoleVariable(TEXT("t.MaxFPS"))) V->Set(B?15.f:60.f,ECVF_SetByCode);}

 FString Base() const {return FPaths::ConvertRelativePathToFull(FPaths::ProjectDir());}
 void Say(const FString& S){if(Status) Status->SetText(FText::FromString(S));}
 FReply Full(){if(GEngine && GEngine->GetGameUserSettings()){auto* U=GEngine->GetGameUserSettings(); U->SetFullscreenMode(U->GetFullscreenMode()==EWindowMode::WindowedFullscreen?EWindowMode::Windowed:EWindowMode::WindowedFullscreen); U->ApplySettings(false);}return FReply::Handled();}
 FReply Cloud(){auto R=FHttpModule::Get().CreateRequest(); R->SetURL(TEXT("https://zxrokgzdgydeimmouiwn.supabase.co/functions/v1/update-manifest")); R->SetVerb(TEXT("GET")); R->OnProcessRequestComplete().BindLambda([this](FHttpRequestPtr,FHttpResponsePtr P,bool Ok){Say(Ok&&P.IsValid()&&P->GetResponseCode()==200?TEXT("Cloud reachable. Updates not installed by this build."):TEXT("Cloud unavailable."));});R->ProcessRequest();return FReply::Handled();}
 FReply Run(bool Probe,bool Execute){
   if(!Probe&&IsPs4Entry(SelectedGameEntry)&&GamePath.IsValid()&&EntryPath(SelectedGameEntry).Equals(GamePath->GetText().ToString(),ESearchCase::IgnoreCase)){
    if(Execute)return LaunchPs4(SelectedGameEntry);
    Say(TEXT("PS4 routed to shadPS4. File presence is not a playability test."));return FReply::Handled();
   }
   if(!Probe&&IsPs5Entry(SelectedGameEntry)&&GamePath.IsValid()&&EntryPath(SelectedGameEntry).Equals(GamePath->GetText().ToString(),ESearchCase::IgnoreCase)){
    return Execute?LaunchPs5(SelectedGameEntry):DiagnosePs5(SelectedGameEntry);
   }
   if(!Probe&&IsPs3Entry(SelectedGameEntry)&&GamePath.IsValid()&&EntryPath(SelectedGameEntry).Equals(GamePath->GetText().ToString(),ESearchCase::IgnoreCase)){
    if(Execute)return LaunchPs3(SelectedGameEntry);
    Say(TEXT("PS3 compatibility is checked in RPCS3. Choose OPEN IN RPCS3."));return FReply::Handled();
   }
   if(!Probe&&GamePath.IsValid()&&IsXbox360File(GamePath->GetText().ToString())){
    if(Execute)return LaunchXbox360(GamePath->GetText().ToString());
    Say(TEXT("Xbox 360 ISO/XEX imports are checked inside Xenia. Choose PLAY GAME."));
    return FReply::Handled();
   }
   if(Busy)return FReply::Handled(); FString E=EnginePath->GetText().ToString(), G=Probe?Base()/TEXT("Probe/CoyoteProbe.exe"):GamePath->GetText().ToString(); FPaths::NormalizeFilename(E);FPaths::NormalizeFilename(G); if(!FPaths::FileExists(E)||!FPaths::FileExists(G)||E.Contains(TEXT("\""))||G.Contains(TEXT("\""))){Say(TEXT("Select valid engine and title files."));return FReply::Handled();} SetBusy(true);Say(TEXT("Checking Xbox imports...")); FString Report=FPaths::ProjectSavedDir()/TEXT("CoyoteReports")/FDateTime::UtcNow().ToString(); IFileManager::Get().MakeDirectory(*Report,true);
 Async(EAsyncExecution::ThreadPool,[this,E,G,Report,Probe,Execute](){auto Invoke=[&](bool Exec,FString& Out){void* Read=nullptr;void* Write=nullptr; if(!FPlatformProcess::CreatePipe(Read,Write))return -1; FString Args=TEXT("run --console series-s --unimplemented trap ")+(Exec?FString(TEXT("--execute ")):FString())+TEXT("\"")+G+TEXT("\""); auto H=FPlatformProcess::CreateProc(*E,*Args,false,true,true,nullptr,0,*FPaths::GetPath(E),Write,nullptr,nullptr); int32 Code=-1; if(H.IsValid()){double Start=FPlatformTime::Seconds();while(FPlatformProcess::IsProcRunning(H)&&FPlatformTime::Seconds()-Start<60){{ FString Chunk=FPlatformProcess::ReadPipe(Read); if(Out.Len()<2000000) Out+=Chunk.Left(2000000-Out.Len()); }FPlatformProcess::Sleep(.05f);}if(FPlatformProcess::IsProcRunning(H)){Out+=TEXT("\nCOYOTE_TIMEOUT\n"); FPlatformProcess::TerminateProc(H,true);FPlatformProcess::WaitForProc(H);}else FPlatformProcess::GetProcReturnCode(H,&Code);{ FString Chunk=FPlatformProcess::ReadPipe(Read); if(Out.Len()<2000000) Out+=Chunk.Left(2000000-Out.Len()); }FPlatformProcess::CloseProc(H);}FPlatformProcess::ClosePipe(Read,Write);return Code;}; FString Bind,Output; int32 B=Invoke(false,Bind); FFileHelper::SaveStringToFile(Bind,*(Report/TEXT("bind.txt"))); TArray<FString> Lines;Bind.ParseIntoArrayLines(Lines);bool Ready=B==0&&Lines.Contains(TEXT("COYOTE_BIND missing_total=0"))&&Bind.Contains(TEXT("not executing"))&&!Bind.Contains(TEXT("missing dlls"))&&!Bind.Contains(TEXT("COYOTE_TIMEOUT")); FString Result=Ready?TEXT("Bind passed; execution not requested."):TEXT("Bind failed; execution blocked.");if(Ready&&Execute){int32 C=Invoke(true,Output);FFileHelper::SaveStringToFile(Output,*(Report/TEXT("runtime.txt")));bool Pass=C==0&&Output.Contains(TEXT("COYOTE: entry reached"))&&Output.Contains(TEXT("COYOTE: runtime init PASS"))&&Output.Contains(TEXT("COYOTE: CPU PASS"));Result=Probe?(Pass?TEXT("Synthetic first boot PASS"):TEXT("Synthetic first boot NOT VERIFIED")):FString::Printf(TEXT("Session exit %d; inspect logs; compatibility unverified"),C);}AsyncTask(ENamedThreads::GameThread,[this,Result,Report](){SetBusy(false);Say(Result+TEXT("\n")+Report);});});return FReply::Handled();}
 virtual void StartupModule() override {Tick=FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([this](float){if(!GEngine||!GEngine->GameViewport)return true; if(Root)return false; if(auto* W=GEngine->GameViewport->GetWorld()){if(auto* PC=W->GetFirstPlayerController()){PC->bShowMouseCursor=true; FInputModeUIOnly Mode; Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock); PC->SetInputMode(Mode);}} if(auto* U=GEngine->GetGameUserSettings()){U->SetFullscreenMode(EWindowMode::Windowed);U->SetScreenResolution(FIntPoint(1280,800));U->ApplySettings(false);} LoadLibrary(); GEngine->GameViewport->AddViewportWidgetContent(BuildDashboard());if(!GIsEditor){StartStartupCmdAudit();Shortcut();}return false;}));}
 int32 Page=0;
 TSharedPtr<SWidgetSwitcher> Pages;

 static FLinearColor Ink(){return FLinearColor(.96f,.96f,1.f,1.f);}
 static FLinearColor Muted(){return FLinearColor(.64f,.66f,.80f,1.f);}
 static FLinearColor Purple(){return FLinearColor(.72f,.36f,1.f,1.f);}
 FButtonStyle CinematicButton,QuietButton,NavButton;
 FSlateRoundedBoxBrush CardBrush{FLinearColor(.062f,.051f,.119f,1.f),20.f};
 FSlateRoundedBoxBrush HeroBrush{FLinearColor(.105f,.065f,.211f,1.f),26.f};
 FSlateRoundedBoxBrush BackBrush{FLinearColor(.024f,.029f,.068f,1.f),0.f};
 FSlateRoundedBoxBrush SidebarBrush{FLinearColor(.035f,.030f,.080f,1.f),0.f};
 FSlateRoundedBoxBrush TopBrush{FLinearColor(.052f,.045f,.104f,1.f),0.f};
 FSlateRoundedBoxBrush NavBrush{FLinearColor::White,10.f};
 FSlateRoundedBoxBrush ShowcaseBrush{FLinearColor(.16f,.075f,.33f,1.f),19.f};
 FSlateRoundedBoxBrush XboxCoverBrush{FLinearColor(.045f,.18f,.20f,1.f),18.f};
 FSlateRoundedBoxBrush PS3CoverBrush{FLinearColor(.15f,.07f,.36f,1.f),18.f};
 FSlateRoundedBoxBrush PS4CoverBrush{FLinearColor(.065f,.14f,.31f,1.f),18.f};
 FSlateRoundedBoxBrush PS5CoverBrush{FLinearColor(.24f,.08f,.29f,1.f),18.f};
 FSlateRoundedBoxBrush EmeraldBrush{FLinearColor(.046f,.14f,.17f,1.f),16.f};
 TSharedRef<SWidget> Text(const FString& S,int32 Size=15,bool Bold=false,FLinearColor Color=Ink()){
  return SNew(STextBlock).Text(FText::FromString(S)).Font(FCoreStyle::GetDefaultFontStyle(Bold?TEXT("Bold"):TEXT("Regular"),Size)).ColorAndOpacity(Color).AutoWrapText(true);
 }
 TSharedRef<SWidget> Heading(const TCHAR* Name,int32 Size=28){return Text(FString(Name),Size,true);}
 TSharedRef<SWidget> Label(const TCHAR* Name){return Text(FString(Name),12,true,FLinearColor(.78f,.57f,1.f,1.f));}
 TSharedRef<SWidget> Action(const TCHAR* Name,FOnClicked Click){
  return SNew(SButton).ButtonStyle(&CinematicButton).ContentPadding(FMargin(18,11)).OnClicked(Click)
   [SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",13)).ColorAndOpacity(Ink()).Text(FText::FromString(Name))];
 }
 TSharedRef<SWidget> Ghost(const TCHAR* Name,FOnClicked Click){
  return SNew(SButton).ButtonStyle(&QuietButton).ContentPadding(FMargin(16,10)).OnClicked(Click)
   [SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",13)).ColorAndOpacity(Ink()).Text(FText::FromString(Name))];
 }
 TSharedRef<SWidget> Panel(TSharedRef<SWidget> Body){return SNew(SBorder).BorderImage(&CardBrush).Padding(FMargin(20))[Body];}
 TSharedRef<SWidget> Brand(){
  auto Wordmark=SNew(SVerticalBox);
  Wordmark->AddSlot().AutoHeight()[Heading(TEXT("COYOTE X"),22)];
  Wordmark->AddSlot().AutoHeight().Padding(0,4)[Text(TEXT("N E O N   E D I T I O N"),10,true,FLinearColor(.24f,.82f,1.f,1.f))];
  return SNew(SHorizontalBox)+SHorizontalBox::Slot().AutoWidth().Padding(0,0,9,0).VAlign(VAlign_Center)
   [SNew(SBox).WidthOverride(63).HeightOverride(63)[SNew(SCoyoteMark)]]
   +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Center)[Wordmark];
 }
 void SetPage(int32 I){if(Pages.IsValid()&&I>=0&&I<12){Page=I;Pages->SetActiveWidgetIndex(I);}}
 TSharedRef<SWidget> NavItem(const TCHAR* Name,int32 I){
  return SNew(SBorder).BorderImage(&NavBrush)
   .BorderBackgroundColor_Lambda([this,I](){return FSlateColor(Page==I?FLinearColor(.25f,.12f,.46f,1.f):FLinearColor(.035f,.030f,.080f,1.f));})
   [SNew(SButton).ButtonStyle(&NavButton).ContentPadding(FMargin(12,10))
    .OnClicked_Lambda([this,I](){SetPage(I);return FReply::Handled();})
    [SNew(SHorizontalBox)
     +SHorizontalBox::Slot().AutoWidth().Padding(0,0,12,0)[SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("%02d"),I+1))).Font(FCoreStyle::GetDefaultFontStyle("Bold",11)).ColorAndOpacity(Purple())]
     +SHorizontalBox::Slot().FillWidth(1)[SNew(STextBlock).Text(FText::FromString(Name)).Font(FCoreStyle::GetDefaultFontStyle("Bold",13)).ColorAndOpacity_Lambda([this,I](){return FSlateColor(Page==I?Ink():Muted());})]]];
 }
 TSharedRef<SWidget> PageHeader(const TCHAR* Title,const TCHAR* Subtitle){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[Heading(Title,32)];
  V->AddSlot().AutoHeight().Padding(0,7,0,21)[Text(Subtitle,14,false,Muted())];
  return V;
 }
 TSharedRef<SWidget> Metric(const TCHAR* Title,TSharedRef<SWidget> Value,const TCHAR* Detail){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[Label(Title)];
  V->AddSlot().AutoHeight().Padding(0,11,0,8)[Value];
  V->AddSlot().AutoHeight()[Text(Detail,12,false,Muted())];
  return Panel(V);
 }
 FString ReadInstalledVersion(){
  FString V,R=InstalledRoot();if(!R.IsEmpty())FFileHelper::LoadFileToString(V,*(R/TEXT("CoyoteVersion.txt")));
  V.TrimStartAndEndInline();return V.IsEmpty()?TEXT("Unknown"):V;
 }

 TSharedRef<SWidget> DashboardPage(const FString& Version){
  auto Home=SNew(SVerticalBox);
  Home->AddSlot().AutoHeight().Padding(0,0,0,7)[Label(TEXT("NEON EDITION  /  COMMAND DECK"))];
  Home->AddSlot().AutoHeight().Padding(0,0,0,17)[Heading(TEXT("Welcome to your universe"),31)];

  auto Tabs=SNew(SHorizontalBox);
  Tabs->AddSlot().AutoWidth().Padding(0,0,9,0)[Action(TEXT("DISCOVER"),FOnClicked::CreateLambda([this](){SetPage(0);return FReply::Handled();}))];
  Tabs->AddSlot().AutoWidth().Padding(0,0,9,0)[Ghost(TEXT("MY LIBRARY"),FOnClicked::CreateLambda([this](){SetPage(1);return FReply::Handled();}))];
  Tabs->AddSlot().AutoWidth()[Ghost(TEXT("SYSTEM"),FOnClicked::CreateLambda([this](){SetPage(3);return FReply::Handled();}))];
  Tabs->AddSlot().AutoWidth().Padding(9,0,0,0)[Ghost(TEXT("GTA 6 LAB"),FOnClicked::CreateLambda([this](){SetPage(7);return FReply::Handled();}))];
  Tabs->AddSlot().AutoWidth().Padding(9,0,0,0)[Ghost(TEXT("STORE"),FOnClicked::CreateLambda([this](){SetPage(9);return FReply::Handled();}))];
  Home->AddSlot().AutoHeight().Padding(0,0,0,19)[Tabs];

  auto HeroCopy=SNew(SVerticalBox);
  HeroCopy->AddSlot().AutoHeight().Padding(0,0,0,14)[Label(TEXT("FEATURED  /  COYOTE NEON CONTROL"))];
  HeroCopy->AddSlot().AutoHeight()[Heading(TEXT("ALL GAMES."),38)];
  HeroCopy->AddSlot().AutoHeight()[Text(TEXT("ONE UNIVERSE."),37,true,FLinearColor(.22f,.83f,1.f,1.f))];
  HeroCopy->AddSlot().AutoHeight().Padding(0,12,0,19)
   [Text(TEXT("Your local games, console backends, diagnostics and experimental GTA 6 PS5 lab — in one original UI."),14,false,FLinearColor(.84f,.81f,.95f,1.f))];
  auto HeroActions=SNew(SHorizontalBox);
  HeroActions->AddSlot().AutoWidth().Padding(0,0,10,0)
   [Action(TEXT("OPEN MY LIBRARY"),FOnClicked::CreateLambda([this](){SetPage(1);return FReply::Handled();}))];
  HeroActions->AddSlot().AutoWidth()
   [Ghost(TEXT("ENGINE CENTER"),FOnClicked::CreateLambda([this](){SetPage(2);return FReply::Handled();}))];
  HeroActions->AddSlot().AutoWidth().Padding(9,0,0,0)[Ghost(TEXT("GTA 6 LAB"),FOnClicked::CreateLambda([this](){SetPage(7);return FReply::Handled();}))];
  HeroCopy->AddSlot().AutoHeight()[HeroActions];

  auto HeroDecoration=SNew(SVerticalBox);
  HeroDecoration->AddSlot().AutoHeight().HAlign(HAlign_Right)
   [Text(TEXT("NEON  //  7.0"),13,true,FLinearColor(.22f,.83f,1.f,1.f))];
  HeroDecoration->AddSlot().FillHeight(1).HAlign(HAlign_Right)
   [SNew(SBox).WidthOverride(265).HeightOverride(234)[SNew(SCoyoteMark)]];
  HeroDecoration->AddSlot().AutoHeight().HAlign(HAlign_Right)
   [Text(TEXT("ORIGINAL UI  /  LOCAL ENGINES"),10,true,Muted())];
  auto HeroRow=SNew(SHorizontalBox);
  HeroRow->AddSlot().FillWidth(1.55f).VAlign(VAlign_Center)[HeroCopy];
  HeroRow->AddSlot().FillWidth(1).VAlign(VAlign_Center)[HeroDecoration];
  Home->AddSlot().AutoHeight()
   [SNew(SBox).HeightOverride(312)[SNew(SBorder).BorderImage(&HeroBrush).Padding(FMargin(28))
    [SNew(SOverlay)
      +SOverlay::Slot()[SNew(SCoyoteNeonArt).Visibility(EVisibility::HitTestInvisible)]
      +SOverlay::Slot()[HeroRow]]]];

  auto Headline=SNew(SHorizontalBox);
  Headline->AddSlot().FillWidth(1)[Heading(TEXT("QUICK ACCESS"),19)];
  Headline->AddSlot().AutoWidth().VAlign(VAlign_Center)[Text(TEXT("REAL ACTIONS  /  NO DEMO BUTTONS"),11,true,Muted())];
  Home->AddSlot().AutoHeight().Padding(0,24,0,13)[Headline];

  auto Cards=SNew(SHorizontalBox);
  auto LibraryCard=SNew(SVerticalBox);
  LibraryCard->AddSlot().AutoHeight()[Label(TEXT("MY COLLECTION"))];
  LibraryCard->AddSlot().AutoHeight().Padding(0,10,0,3)
   [SNew(STextBlock).Text_Lambda([this](){return FText::FromString(FString::Printf(TEXT("%d SAVED"),Library.Num()));})
    .Font(FCoreStyle::GetDefaultFontStyle("Bold",23)).ColorAndOpacity(Ink())];
  LibraryCard->AddSlot().AutoHeight().Padding(0,0,0,15)[Text(TEXT("Trusted local game executables"),12,false,Muted())];
  LibraryCard->AddSlot().AutoHeight()[Ghost(TEXT("BROWSE GAMES"),FOnClicked::CreateLambda([this](){SetPage(1);return FReply::Handled();}))];
  Cards->AddSlot().FillWidth(1).Padding(0,0,11,0)[Panel(LibraryCard)];

  auto EngineCard=SNew(SVerticalBox);
  EngineCard->AddSlot().AutoHeight()[Label(TEXT("ENGINE CONTROL"))];
  EngineCard->AddSlot().AutoHeight().Padding(0,10,0,3)[Heading(TEXT("5 ENGINES"),23)];
  EngineCard->AddSlot().AutoHeight().Padding(0,0,0,15)[Text(TEXT("PS3, PS4, PS5 and Xbox 360"),12,false,Muted())];
  EngineCard->AddSlot().AutoHeight()[Ghost(TEXT("MANAGE ENGINES"),FOnClicked::CreateLambda([this](){SetPage(2);return FReply::Handled();}))];
  Cards->AddSlot().FillWidth(1).Padding(0,0,11,0)[Panel(EngineCard)];

  auto UpdateCard=SNew(SVerticalBox);
  UpdateCard->AddSlot().AutoHeight()[Label(TEXT("SIGNED UPDATER"))];
  UpdateCard->AddSlot().AutoHeight().Padding(0,10,0,3)[Text(Version,23,true,Ink())];
  UpdateCard->AddSlot().AutoHeight().Padding(0,0,0,15)[Text(TEXT("Installed version • RSA verification"),12,false,Muted())];
  UpdateCard->AddSlot().AutoHeight()[Ghost(TEXT("OPEN UPDATER"),FOnClicked::CreateLambda([this](){SetPage(5);return FReply::Handled();}))];
  Cards->AddSlot().FillWidth(1)[Panel(UpdateCard)];
  auto GTACard=SNew(SVerticalBox);
  GTACard->AddSlot().AutoHeight()[Label(TEXT("PS5 EXPERIMENT LAB"))];
  GTACard->AddSlot().AutoHeight().Padding(0,10,0,3)[Heading(TEXT("GTA 6"),23)];
  GTACard->AddSlot().AutoHeight().Padding(0,0,0,15)[Text(TEXT("Preflight  /  opt-in first boot"),12,false,Muted())];
  GTACard->AddSlot().AutoHeight()[Ghost(TEXT("OPEN PS5 LAB"),FOnClicked::CreateLambda([this](){SetPage(7);return FReply::Handled();}))];
  Cards->AddSlot().FillWidth(1).Padding(11,0,0,0)[Panel(GTACard)];
  Home->AddSlot().AutoHeight()[Cards];

  auto StatusRow=SNew(SHorizontalBox);
  auto SystemLabel=SNew(SVerticalBox);
  SystemLabel->AddSlot().AutoHeight()[Text(TEXT("●   SYSTEM ONLINE  /  CMD AUDIT READY"),12,true,FLinearColor(.23f,.85f,1.f,1.f))];
  SystemLabel->AddSlot().AutoHeight().Padding(0,7)[Text(TEXT("Automatic CMD health checks run when the packaged launcher starts."),12,false,Muted())];
  StatusRow->AddSlot().FillWidth(1).VAlign(VAlign_Center)[SystemLabel];
  StatusRow->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(9,0,14,0)
   [SNew(STextBlock).Text_Lambda([](){auto M=FPlatformMemory::GetStats();return FText::FromString(FString::Printf(TEXT("%.1f GB free"),double(M.AvailablePhysical)/1073741824.0));})
    .Font(FCoreStyle::GetDefaultFontStyle("Bold",16)).ColorAndOpacity(Ink())];
  StatusRow->AddSlot().AutoWidth().VAlign(VAlign_Center)
   [Ghost(TEXT("VIEW DIAGNOSTICS"),FOnClicked::CreateLambda([this](){SetPage(8);return FReply::Handled();}))];
  Home->AddSlot().AutoHeight().Padding(0,18,0,13)
   [SNew(SBorder).BorderImage(&EmeraldBrush).Padding(FMargin(17))[StatusRow]];
  return Home;
 }
 TSharedRef<SWidget> LibraryPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("NEON GAME LIBRARY"),TEXT("Your own titles. Distinct platform colors, original cover art, one-click game actions."))];
  auto LibraryBar=SNew(SHorizontalBox);
  LibraryBar->AddSlot().AutoWidth().Padding(0,0,10,0)[Ghost(TEXT("ALL GAMES"),FOnClicked::CreateLambda([this](){Say(TEXT("Showing your saved local games."));return FReply::Handled();}))];
  LibraryBar->AddSlot().AutoWidth().Padding(0,0,10,0)[Ghost(TEXT("ENGINE CENTER"),FOnClicked::CreateLambda([this](){SetPage(2);return FReply::Handled();}))];
  LibraryBar->AddSlot().FillWidth(1).VAlign(VAlign_Center)
   [SNew(STextBlock).Text_Lambda([this](){return FText::FromString(FString::Printf(TEXT("%d LOCAL TITLES"),Library.Num()));}).Font(FCoreStyle::GetDefaultFontStyle("Bold",12)).ColorAndOpacity(Muted())];
  V->AddSlot().AutoHeight().Padding(0,0,0,17)[LibraryBar];
  auto Inputs=SNew(SVerticalBox);
  Inputs->AddSlot().AutoHeight().Padding(0,0,0,9)[Label(TEXT("GAME FILE (ISO / XEX / EXE) OR DIRECTORY"))];
  Inputs->AddSlot().AutoHeight()[SAssignNew(GamePath,SEditableTextBox).HintText(FText::FromString(TEXT("Choose Xbox 360 ISO/XEX, local EXE, or directory to scan")))];
  auto Buttons=SNew(SHorizontalBox);
  Buttons->AddSlot().AutoWidth().Padding(0,12,9,0)[Action(TEXT("BROWSE GAME"),FOnClicked::CreateLambda([this](){return SelectGameFile();}))];
  Buttons->AddSlot().AutoWidth().Padding(0,12,9,0)[Ghost(TEXT("ADD GAME"),FOnClicked::CreateRaw(this,&FCoyoteX::Browse))];
  Buttons->AddSlot().AutoWidth().Padding(0,12,9,0)[Ghost(TEXT("GAME CATALOG"),FOnClicked::CreateLambda([this](){return RunGameShelf(TEXT("Catalog"));}))];
  Buttons->AddSlot().AutoWidth().Padding(0,12,9,0)[Ghost(TEXT("STORE"),FOnClicked::CreateLambda([this](){SetPage(9);return FReply::Handled();}))];
   Buttons->AddSlot().AutoWidth().Padding(0,12,9,0)[Ghost(TEXT("ADD PS3 GAME"),FOnClicked::CreateLambda([this](){return AddPs3Game();}))];
  Buttons->AddSlot().AutoWidth().Padding(0,12,9,0)[Ghost(TEXT("SCAN FOLDER"),FOnClicked::CreateRaw(this,&FCoyoteX::Scan))];
  Inputs->AddSlot().AutoHeight()[Buttons];
  Inputs->AddSlot().AutoHeight().Padding(0,9,0,7)[Ghost(TEXT("ADD PS4 ELF / EBOOT"),FOnClicked::CreateRaw(this,&FCoyoteX::AddPs4Game))];
  Inputs->AddSlot().AutoHeight().Padding(0,9,0,0)[Ghost(TEXT("ADD PS5 PKG / GAME"),FOnClicked::CreateRaw(this,&FCoyoteX::AddPs5Game))];
  auto Ps5Tools=SNew(SHorizontalBox);
  Ps5Tools->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("PKG READER 2.0"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("Analyze"));}))];
  Ps5Tools->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("PFS INSTALL / EXTRACT"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("Extract"));}))];
  Ps5Tools->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("PS5 BIG TEST"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("BigTest"));}))];
  Ps5Tools->AddSlot().AutoWidth().Padding(0,9,0,0)[Ghost(TEXT("OPEN PS5 REPORTS"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("Logs"));}))];
  Inputs->AddSlot().AutoHeight()[Ps5Tools];
  auto RealTestRow=SNew(SHorizontalBox);
  RealTestRow->AddSlot().AutoWidth().Padding(0,9,8,0)[Action(TEXT("FIRST BOOT GTA 6 / PS5"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("FirstBoot"));}))];
  RealTestRow->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("FULL SYSTEM AUDIT"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Audit"));}))];
  RealTestRow->AddSlot().FillWidth(1).VAlign(VAlign_Center)[Text(TEXT("Choose PKG, install with KytyPlus PFS, find eboot, then confirm diagnostic boot. Errors are logged."),12,false,Muted())];
  Inputs->AddSlot().AutoHeight()[RealTestRow];
  Inputs->AddSlot().AutoHeight().Padding(0,10,0,0)[Action(TEXT("PREPARE GTA 6 PS5"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("GTA6"));}))];
  Inputs->AddSlot().AutoHeight().Padding(0,9,0,0)[Ghost(TEXT("PS5 DEBUG BOOT (ZAR / EBOOT)"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("Boot"));}))];
  V->AddSlot().AutoHeight()[Panel(Inputs)];
  V->AddSlot().AutoHeight().Padding(0,19,0,7)[Label(TEXT("SAVED TITLES"))];
  V->AddSlot().AutoHeight()[SAssignNew(LibraryBox,SComboBox<TSharedPtr<FString>>).OptionsSource(&Library)
   .OnGenerateWidget_Lambda([](TSharedPtr<FString> It){return SNew(STextBlock).Text(FText::FromString(It.IsValid()?DisplayGameName(*It):TEXT("Unknown")));})
   .OnSelectionChanged_Lambda([this](TSharedPtr<FString> It,ESelectInfo::Type){if(It.IsValid()){SelectedGameEntry=*It;GamePath->SetText(FText::FromString(EntryPath(*It)));}})
   [Text(TEXT("Choose a saved game"),15)]];
  auto Tests=SNew(SHorizontalBox);
  Tests->AddSlot().AutoWidth().Padding(0,12,9,0)[Ghost(TEXT("CHECK IMPORTS"),FOnClicked::CreateLambda([this](){return Run(false,false);}))];
  Tests->AddSlot().AutoWidth().Padding(0,12,9,0)[Ghost(TEXT("PLAY GAME / TEST"),FOnClicked::CreateLambda([this](){return Run(false,true);}))];
  V->AddSlot().AutoHeight()[Tests];
  V->AddSlot().AutoHeight().Padding(0,24,0,11)[Heading(TEXT("GAME VAULT  /  YOUR COLLECTION"),20)];
  V->AddSlot().AutoHeight()[SAssignNew(GameCards,SVerticalBox)];RefreshCards();

  return V;
 }
 TSharedRef<SWidget> EnginesPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("COYOTE ENGINE HUB"),TEXT("Unified game control. Emulator backends are managed inside COYOTE X, and their identities remain transparent."))];
  auto Hub=SNew(SVerticalBox);
  Hub->AddSlot().AutoHeight()[Label(TEXT("ALL-IN-ONE CONTROL"))];
  Hub->AddSlot().AutoHeight().Padding(0,8,0,8)[Heading(TEXT("COYOTE X GAME ENGINE"),25)];
  Hub->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(TEXT("Manage Xbox 360, PS3, PS4 and experimental PS5 backends. COYOTE X is our interface; emulator authors and licenses are credited."),13,false,Muted())];
  auto HubButtons=SNew(SHorizontalBox);
  HubButtons->AddSlot().AutoWidth().Padding(0,9,9,0)[Action(TEXT("INSTALL / REPAIR ALL ENGINES"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Install"));}))];
  HubButtons->AddSlot().AutoWidth().Padding(0,9,9,0)[Ghost(TEXT("FULL CMD DIAGNOSTICS"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Audit"));}))];
  HubButtons->AddSlot().AutoWidth().Padding(0,9,9,0)[Ghost(TEXT("OPEN DIAGNOSTICS"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Reports"));}))];
  Hub->AddSlot().AutoHeight()[HubButtons];
  Hub->AddSlot().AutoHeight().Padding(0,10,0,0)[Action(TEXT("PREPARE GTA 6 PS5"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("GTA6"));}))];
  V->AddSlot().AutoHeight().Padding(0,0,0,16)[Panel(Hub)];
  auto Row=SNew(SHorizontalBox);
  auto Victory=SNew(SVerticalBox);
  Victory->AddSlot().AutoHeight()[Label(TEXT("XBOX RESEARCH RUNTIME"))];
  Victory->AddSlot().AutoHeight().Padding(0,9,0,13)[Heading(TEXT("VICTORY"),25)];
  Victory->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(TEXT("Local console compatibility research runtime."),13,false,Muted())];
  Victory->AddSlot().AutoHeight()[SAssignNew(EnginePath,SEditableTextBox).Text(FText::FromString(Base()/TEXT("EngineSource/target/release/victory.exe")))];
  Victory->AddSlot().AutoHeight().Padding(0,10)[Ghost(TEXT("BROWSE EXE"),FOnClicked::CreateLambda([this](){return SelectExe(EnginePath);}))];
  Victory->AddSlot().AutoHeight()[Action(TEXT("SYNTHETIC FIRST BOOT"),FOnClicked::CreateLambda([this](){return Run(true,true);}))];
  Row->AddSlot().FillWidth(1).Padding(0,0,10,0)[Panel(Victory)];
  auto Xenia=SNew(SVerticalBox);
  Xenia->AddSlot().AutoHeight()[Label(TEXT("XBOX 360 EMULATOR"))];
  Xenia->AddSlot().AutoHeight().Padding(0,9,0,13)[Heading(TEXT("XENIA"),25)];
  Xenia->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(TEXT("Connect your local Xenia installation."),13,false,Muted())];
  Xenia->AddSlot().AutoHeight()[SAssignNew(XeniaPath,SEditableTextBox).Text(FText::FromString(DetectXeniaExe())).HintText(FText::FromString(TEXT("Local Xenia EXE")))];
  Xenia->AddSlot().AutoHeight().Padding(0,10)[Ghost(TEXT("BROWSE EXE"),FOnClicked::CreateLambda([this](){return SelectExe(XeniaPath);}))];
  Xenia->AddSlot().AutoHeight()[Action(TEXT("OPEN XENIA"),FOnClicked::CreateLambda([this](){return OpenXenia();}))];
  Row->AddSlot().FillWidth(1).Padding(0,0,10,0)[Panel(Xenia)];
  auto RPCS=SNew(SVerticalBox);
  RPCS->AddSlot().AutoHeight()[Label(TEXT("PLAYSTATION 3 EMULATOR"))];
  RPCS->AddSlot().AutoHeight().Padding(0,9,0,13)[Heading(TEXT("RPCS3"),25)];
  RPCS->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(TEXT("Connect your local RPCS3 installation."),13,false,Muted())];
  RPCS->AddSlot().AutoHeight()[SAssignNew(RpcsPath,SEditableTextBox).Text(FText::FromString(DetectRpcs3Exe())).HintText(FText::FromString(TEXT("Local RPCS3 EXE")))];
  RPCS->AddSlot().AutoHeight().Padding(0,10)[Ghost(TEXT("BROWSE EXE"),FOnClicked::CreateLambda([this](){return SelectExe(RpcsPath);}))];
  RPCS->AddSlot().AutoHeight()[Action(TEXT("OPEN RPCS3"),FOnClicked::CreateLambda([this](){return OpenRpcs3();}))];
  Row->AddSlot().FillWidth(1)[Panel(RPCS)];
  V->AddSlot().AutoHeight()[Row];
  auto PS4=SNew(SVerticalBox);
  PS4->AddSlot().AutoHeight()[Label(TEXT("PLAYSTATION 4 / SHADPS4"))];
  PS4->AddSlot().AutoHeight().Padding(0,9,0,9)[Heading(TEXT("PS4 ENGINE"),25)];
  PS4->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(TEXT("Uses the separately licensed shadPS4 emulator (GPL-2.0-or-later). Launch a legal PS4 ELF or eboot.bin; compatibility varies."),13,false,Muted())];
  auto PS4Buttons=SNew(SHorizontalBox);
  PS4Buttons->AddSlot().AutoWidth().Padding(0,9,8,0)[Action(TEXT("OPEN PS4 ENGINE"),FOnClicked::CreateRaw(this,&FCoyoteX::OpenShadPs4))];
  PS4Buttons->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("ADD PS4 ELF"),FOnClicked::CreateRaw(this,&FCoyoteX::AddPs4Game))];
  PS4Buttons->AddSlot().AutoWidth().Padding(0,9,0,0)[Ghost(TEXT("SOURCE / LICENSE"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://github.com/shadps4-emu/shadPS4"));}))];
  PS4->AddSlot().AutoHeight()[PS4Buttons];
  V->AddSlot().AutoHeight().Padding(0,16,0,0)[Panel(PS4)];
  auto PS5=SNew(SVerticalBox);
  PS5->AddSlot().AutoHeight()[Label(TEXT("PLAYSTATION 5 / EXPERIMENTAL"))];
  PS5->AddSlot().AutoHeight().Padding(0,9,0,9)[Heading(TEXT("KYTYPS5"),25)];
  PS5->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(TEXT("Official KytyPS5 launcher with checksum-verified installation. PKG supports inspection only; extracted eboot.bin and .zar are possible test candidates."),13,false,Muted())];
  PS5->AddSlot().AutoHeight()[SAssignNew(KytyPath,SEditableTextBox).Text(FText::FromString(DetectKytyExe())).HintText(FText::FromString(TEXT("kyty_launcher.exe")))];
  auto PS5Buttons=SNew(SHorizontalBox);
  PS5Buttons->AddSlot().AutoWidth().Padding(0,9,8,0)[Action(TEXT("INSTALL KYTYPS5"),FOnClicked::CreateRaw(this,&FCoyoteX::InstallKyty))];
  PS5Buttons->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("BROWSE EXE"),FOnClicked::CreateLambda([this](){return SelectExe(KytyPath);}))];
  PS5Buttons->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("OPEN KYTYPS5"),FOnClicked::CreateRaw(this,&FCoyoteX::OpenKyty))];
  PS5Buttons->AddSlot().AutoWidth().Padding(0,9,0,0)[Ghost(TEXT("RELEASES"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://github.com/KytyPS5/KytyPS5/releases"));}))];
  PS5->AddSlot().AutoHeight()[PS5Buttons];
  V->AddSlot().AutoHeight().Padding(0,16,0,0)[Panel(PS5)];
  auto PS5Plus=SNew(SVerticalBox);
  PS5Plus->AddSlot().AutoHeight()[Label(TEXT("PKG / PFS / PS5 DIAGNOSTICS"))];
  PS5Plus->AddSlot().AutoHeight().Padding(0,9,0,9)[Heading(TEXT("KYTYPLUS  +  PS5 TOOLBOX"),23)];
  PS5Plus->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(TEXT("Independent KytyPlus PKG/PFS parser; encryption remains unsupported. Install from official release with checksum verification using the ZIP kit."),13,false,Muted())];
  PS5Plus->AddSlot().AutoHeight()[SAssignNew(KytyPlusPath,SEditableTextBox).Text(FText::FromString(DetectKytyPlusExe())).HintText(FText::FromString(TEXT("kyty_launcher.exe (KytyPlus v5.8)")))];
  auto PlusButtons=SNew(SHorizontalBox);
  PlusButtons->AddSlot().AutoWidth().Padding(0,9,8,0)[Action(TEXT("OPEN KYTYPLUS"),FOnClicked::CreateRaw(this,&FCoyoteX::OpenKytyPlus))];
  PlusButtons->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("BROWSE EXE"),FOnClicked::CreateLambda([this](){return SelectExe(KytyPlusPath);}))];
  PlusButtons->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("PS5 BIG TEST"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("BigTest"));}))];
  PlusButtons->AddSlot().AutoWidth().Padding(0,9,8,0)[Action(TEXT("FIRST BOOT PKG"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("FirstBoot"));}))];
  PlusButtons->AddSlot().AutoWidth().Padding(0,9,8,0)[Ghost(TEXT("FULL SYSTEM AUDIT"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("Audit"));}))];
  PlusButtons->AddSlot().AutoWidth().Padding(0,9,0,0)[Ghost(TEXT("OFFICIAL KYTYPLUS"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://github.com/Coder787-source/KytyPlus/releases"));}))];
  PS5Plus->AddSlot().AutoHeight()[PlusButtons];
  V->AddSlot().AutoHeight().Padding(0,16,0,0)[Panel(PS5Plus)];
  V->AddSlot().AutoHeight().Padding(0,19)[Panel(Text(TEXT("Xbox 360: Xenia | PS3: RPCS3 | PS4: shadPS4 | PS5 experimental: KytyPS5/KytyPlus. Upstream credits and licenses retained."),14,false,Muted()))];
  return V;
 }

 TSharedRef<SWidget> PerformancePage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("SYSTEM MONITOR"),TEXT("Live PC information and launcher performance. Inspired by unified graphics control panels."))];
  auto Selectors=SNew(SHorizontalBox);
  Selectors->AddSlot().AutoWidth().Padding(0,0,10,0)
   [Action(TEXT("OVERVIEW"),FOnClicked::CreateLambda([this](){SetPage(3);return FReply::Handled();}))];
  Selectors->AddSlot().AutoWidth().Padding(0,0,10,0)
   [Ghost(TEXT("MY ENGINES"),FOnClicked::CreateLambda([this](){SetPage(2);return FReply::Handled();}))];
  Selectors->AddSlot().AutoWidth()
   [Ghost(TEXT("GET NVIDIA APP"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://www.nvidia.com/en-us/software/nvidia-app/"));}))];
  V->AddSlot().AutoHeight().Padding(0,0,0,19)[Selectors];

  auto Row=SNew(SHorizontalBox);
  Row->AddSlot().FillWidth(1).Padding(0,0,11,0)[Metric(TEXT("LAUNCHER FPS"),
   SNew(STextBlock).Text_Lambda([](){return FText::FromString(FString::Printf(TEXT("%.0f FPS"),1.0/FMath::Max(FApp::GetDeltaTime(),.0001)));}).Font(FCoreStyle::GetDefaultFontStyle("Bold",29)).ColorAndOpacity(Ink()),
   TEXT("Live Unreal viewport FPS, not game FPS"))];
  Row->AddSlot().FillWidth(1).Padding(0,0,11,0)[Metric(TEXT("AVAILABLE SYSTEM MEMORY"),
   SNew(STextBlock).Text_Lambda([](){auto M=FPlatformMemory::GetStats();return FText::FromString(FString::Printf(TEXT("%.1f GB"),double(M.AvailablePhysical)/1073741824.0));}).Font(FCoreStyle::GetDefaultFontStyle("Bold",29)).ColorAndOpacity(Ink()),
   TEXT("Available physical RAM, measured live"))];
  Row->AddSlot().FillWidth(1)[Metric(TEXT("INSTALLED SYSTEM MEMORY"),
   SNew(STextBlock).Text_Lambda([](){auto M=FPlatformMemory::GetStats();return FText::FromString(FString::Printf(TEXT("%.1f GB"),double(M.TotalPhysical)/1073741824.0));}).Font(FCoreStyle::GetDefaultFontStyle("Bold",29)).ColorAndOpacity(Ink()),
   TEXT("Reported physical RAM capacity"))];
  V->AddSlot().AutoHeight()[Row];

  auto DetailRow=SNew(SHorizontalBox);
  auto Device=SNew(SVerticalBox);
  Device->AddSlot().AutoHeight().Padding(0,0,0,9)[Label(TEXT("DEVICE STATUS"))];
  Device->AddSlot().AutoHeight().Padding(0,0,0,17)[Heading(TEXT("YOUR PC"),23)];
  Device->AddSlot().AutoHeight().Padding(0,0,0,7)
   [Text(TEXT("●   LAUNCHER RENDERING"),13,true,FLinearColor(.45f,.88f,.70f,1.f))];
  Device->AddSlot().AutoHeight().Padding(0,0,0,12)
   [Text(TEXT("The numbers above are read from the running application and Windows memory statistics."),13,false,Muted())];
  Device->AddSlot().AutoHeight().Padding(0,0,0,7)[Label(TEXT("DETECTED GRAPHICS ADAPTER"))];
  Device->AddSlot().AutoHeight().Padding(0,0,0,13)
   [Text(FPlatformMisc::GetPrimaryGPUBrand(),16,true,Ink())];
  Device->AddSlot().AutoHeight().Padding(0,0,0,11)[Label(TEXT("GPU UTILIZATION / TEMPERATURE / VRAM"))];
  Device->AddSlot().AutoHeight().Padding(0,0,0,20)
   [Text(TEXT("NOT CONNECTED  —  telemetry provider required"),14,true,Ink())];
  Device->AddSlot().AutoHeight()
   [Ghost(TEXT("MANAGE ENGINE PATHS"),FOnClicked::CreateLambda([this](){SetPage(2);return FReply::Handled();}))];
  DetailRow->AddSlot().FillWidth(1.45f).Padding(0,0,13,0)[Panel(Device)];

  auto Tuning=SNew(SVerticalBox);
  Tuning->AddSlot().AutoHeight().Padding(0,0,0,9)[Label(TEXT("GRAPHICS CONTROL"))];
  Tuning->AddSlot().AutoHeight().Padding(0,0,0,17)[Heading(TEXT("SAFE BY DEFAULT"),21)];
  Tuning->AddSlot().AutoHeight().Padding(0,0,0,9)
   [Text(TEXT("No fabricated GPU readings, fake overclock sliders, or unverified driver changes."),13,false,Muted())];
  Tuning->AddSlot().AutoHeight().Padding(0,0,0,18)
   [Text(TEXT("For real driver control and GPU monitoring, use the official NVIDIA app on a supported PC."),13,false,Muted())];
  Tuning->AddSlot().AutoHeight()
   [Ghost(TEXT("OPEN OFFICIAL NVIDIA APP"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://www.nvidia.com/en-us/software/nvidia-app/"));}))];
  DetailRow->AddSlot().FillWidth(1)[Panel(Tuning)];
  V->AddSlot().AutoHeight().Padding(0,17,0,0)[DetailRow];

  V->AddSlot().AutoHeight().Padding(0,17,0,0)
   [SNew(SBorder).BorderImage(&EmeraldBrush).Padding(14)
    [Text(TEXT("LOCAL MONITORING ONLY  •  GAME COMPATIBILITY, GPU LOAD AND IN-GAME FPS ARE NOT VERIFIED"),12,true,
      FLinearColor(.69f,.92f,.81f,1.f))]];
  return V;
 }
 TSharedRef<SWidget> DownloadsPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("DOWNLOADS"),TEXT("Official emulator sources, no simulated download queue."))];
  auto X=SNew(SHorizontalBox);
  auto XS=SNew(SVerticalBox);
  XS->AddSlot().AutoHeight()[Heading(TEXT("XENIA"),24)];
  XS->AddSlot().AutoHeight().Padding(0,9)[Text(TEXT("Official Xbox 360 emulator downloads."),14,false,Muted())];
  X->AddSlot().FillWidth(1)[XS];
  X->AddSlot().AutoWidth().VAlign(VAlign_Center)[Action(TEXT("OFFICIAL WEBSITE"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://xenia.jp/download/"));}))];
  V->AddSlot().AutoHeight()[Panel(X)];
  V->AddSlot().AutoHeight().Padding(0,0,0,14)[Action(TEXT("OFFICIAL GAME STORE"),FOnClicked::CreateLambda([this](){SetPage(9);return FReply::Handled();}))];
  auto Shelf=SNew(SVerticalBox);
  Shelf->AddSlot().AutoHeight()[Label(TEXT("COYOTE GAME SHELF  /  VERIFIED HOMEBREW"))];
  Shelf->AddSlot().AutoHeight().Padding(0,9,0,8)[Heading(TEXT("DISCOVER & DOWNLOAD"),26)];
  Shelf->AddSlot().AutoHeight().Padding(0,0,0,13)[Text(TEXT("Browse legally redistributable homebrew releases from upstream authors. Verified SHA-256 download + local file import; not a BlueRoms commercial ROM mirror."),13,false,Muted())];
  auto ShelfBtns=SNew(SHorizontalBox);
  ShelfBtns->AddSlot().AutoWidth().Padding(0,0,9,0)[Action(TEXT("OPEN HOMEBREW CATALOG"),FOnClicked::CreateLambda([this](){return RunGameShelf(TEXT("Catalog"));}))];
  ShelfBtns->AddSlot().AutoWidth().Padding(0,0,9,0)[Ghost(TEXT("MY DOWNLOADS"),FOnClicked::CreateLambda([this](){return RunGameShelf(TEXT("Folder"));}))];
  ShelfBtns->AddSlot().AutoWidth()[Ghost(TEXT("IMPORT OWN GAME"),FOnClicked::CreateLambda([this](){return RunGameShelf(TEXT("Import"));}))];
  Shelf->AddSlot().AutoHeight()[ShelfBtns];
  V->AddSlot().AutoHeight().Padding(0,0,0,16)[Panel(Shelf)];
  auto R=SNew(SHorizontalBox);
  auto RS=SNew(SVerticalBox);
  RS->AddSlot().AutoHeight()[Heading(TEXT("RPCS3"),24)];
  RS->AddSlot().AutoHeight().Padding(0,9)[Text(TEXT("Official PlayStation 3 emulator downloads."),14,false,Muted())];
  R->AddSlot().FillWidth(1)[RS];
  R->AddSlot().AutoWidth().VAlign(VAlign_Center)[Action(TEXT("OFFICIAL WEBSITE"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://rpcs3.net/download"));}))];
  V->AddSlot().AutoHeight().Padding(0,12)[Panel(R)];
  V->AddSlot().AutoHeight().Padding(0,16)[Ghost(TEXT("CONFIGURE ENGINE PATHS"),FOnClicked::CreateLambda([this](){SetPage(2);return FReply::Handled();}))];
  return V;
 }
 TSharedRef<SWidget> UpdatesPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("UPDATE CENTER"),TEXT("Build, sign, verify and install without bypassing RSA signatures."))];
  auto Main=SNew(SVerticalBox);
  Main->AddSlot().AutoHeight()[Label(TEXT("SECURE UPDATE ENGINE"))];
  Main->AddSlot().AutoHeight().Padding(0,11,0,9)[Heading(TEXT("SIGNED LOCAL UPDATES"),25)];
  Main->AddSlot().AutoHeight().Padding(0,2,0,14)[Text(TEXT("SOURCE  >  BUILD  >  PACKAGE  >  SIGN  >  VERIFY  >  INSTALL"),14,true,Purple())];
  Main->AddSlot().AutoHeight().Padding(0,0,0,14)[Text(TEXT("Private signing material stays on your computer. Use the existing verified helper."),13,false,Muted())];
  Main->AddSlot().AutoHeight()[Action(TEXT("BUILD & INSTALL IN BACKGROUND"),FOnClicked::CreateRaw(this,&FCoyoteX::BuildAndInstall))];
  V->AddSlot().AutoHeight()[SNew(SBorder).BorderImage(&HeroBrush).Padding(24)[Main]];
  auto Row=SNew(SHorizontalBox);
  auto Web=SNew(SVerticalBox);
  Web->AddSlot().AutoHeight()[Heading(TEXT("GITHUB RELEASES"),19)];
  Web->AddSlot().AutoHeight().Padding(0,9,0,14)[Text(TEXT("Look for a newer signed release."),13,false,Muted())];
  Web->AddSlot().AutoHeight().Padding(0,0,0,9)[Ghost(TEXT("CHECK FOR UPDATES"),FOnClicked::CreateRaw(this,&FCoyoteX::CheckOnline))];
  Web->AddSlot().AutoHeight()[Ghost(TEXT("DOWNLOAD & INSTALL"),FOnClicked::CreateRaw(this,&FCoyoteX::DownloadOnline))];
  Row->AddSlot().FillWidth(1).Padding(0,0,12,0)[Panel(Web)];
  auto Zip=SNew(SVerticalBox);
  Zip->AddSlot().AutoHeight()[Heading(TEXT("SIGNED ZIP PACKAGE"),19)];
  Zip->AddSlot().AutoHeight().Padding(0,9,0,12)[Text(TEXT("Browse a local update. Signature checked before file changes."),13,false,Muted())];
  Zip->AddSlot().AutoHeight().Padding(0,0,0,9)[SAssignNew(UpdatePath,SEditableTextBox).HintText(FText::FromString(TEXT("Local signed ZIP path")))];
  Zip->AddSlot().AutoHeight().Padding(0,0,0,9)[Ghost(TEXT("BROWSE ZIP"),FOnClicked::CreateRaw(this,&FCoyoteX::BrowseUpdate))];
  Zip->AddSlot().AutoHeight()[Action(TEXT("INSTALL SIGNED UPDATE"),FOnClicked::CreateRaw(this,&FCoyoteX::InstallUpdate))];
  Row->AddSlot().FillWidth(1)[Panel(Zip)];
  V->AddSlot().AutoHeight().Padding(0,13)[Row];
  return V;
 }
 TSharedRef<SWidget> SettingsPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("SETTINGS"),TEXT("Appearance, Windows shortcut and safe launcher controls."))];
  auto A=SNew(SVerticalBox);
  A->AddSlot().AutoHeight()[Heading(TEXT("APPEARANCE"),21)];
  A->AddSlot().AutoHeight().Padding(0,9,0,14)[Text(TEXT("Original Coyote X neon-purple Cinematic interface."),14,false,Muted())];
  A->AddSlot().AutoHeight()[Ghost(TEXT("FULLSCREEN / WINDOWED"),FOnClicked::CreateRaw(this,&FCoyoteX::Full))];
  V->AddSlot().AutoHeight()[Panel(A)];
  auto B=SNew(SVerticalBox);
  B->AddSlot().AutoHeight()[Heading(TEXT("DESKTOP SHORTCUT"),21)];
  B->AddSlot().AutoHeight().Padding(0,9,0,14)[Text(TEXT("Create a Windows shortcut to the current packaged launcher."),14,false,Muted())];
  B->AddSlot().AutoHeight()[Action(TEXT("CREATE SHORTCUT"),FOnClicked::CreateRaw(this,&FCoyoteX::Shortcut))];
  V->AddSlot().AutoHeight().Padding(0,13)[Panel(B)];
  return V;
 }
 
 FString DiagnosticOverview() const {
  const FString Dir=FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"),TEXT("Diagnostics"));
  FString Report,Errors;
  if(!FFileHelper::LoadFileToString(Report,*(Dir/TEXT("LatestReport.txt"))))
   return TEXT("No audit report yet. Startup CMD audit begins after launch.\nRun CMD AUDIT, then REFRESH RESULTS.\n\nReports: ")+Dir;
  FFileHelper::LoadFileToString(Errors,*(Dir/TEXT("LatestErrors.txt")));
  TArray<FString> Lines;Report.ParseIntoArrayLines(Lines);
  FString Preview=TEXT("LATEST SYSTEM REPORT\n");
  for(int32 I=0;I<FMath::Min(Lines.Num(),15);++I)Preview+=Lines[I]+TEXT("\n");
  Preview+=TEXT("\nWARNINGS / ERRORS\n");
  Preview+=Errors.IsEmpty()?TEXT("No separate error log yet."):Errors.Left(1800);
  Preview+=TEXT("\n\nFull logs: ")+Dir;
  return Preview;
 }
 FReply RefreshDiagnosticOverview(){
  if(DiagnosticContent.IsValid())DiagnosticContent->SetText(FText::FromString(DiagnosticOverview()));
  Say(TEXT("Real CMD audit results reloaded."));
  return FReply::Handled();
 }
 TSharedRef<SWidget> DiagnosticPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("DIAGNOSTICS"),TEXT("Automatic CMD checks, real report files and errors. No game execution in audits."))];
  auto Actions=SNew(SHorizontalBox);
  Actions->AddSlot().AutoWidth().Padding(0,0,9,0)[Action(TEXT("RUN CMD AUDIT"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Audit"));}))];
  Actions->AddSlot().AutoWidth().Padding(0,0,9,0)[Ghost(TEXT("REFRESH RESULTS"),FOnClicked::CreateRaw(this,&FCoyoteX::RefreshDiagnosticOverview))];
  Actions->AddSlot().AutoWidth().Padding(0,0,9,0)[Ghost(TEXT("OPEN REPORTS"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Reports"));}))];
  Actions->AddSlot().AutoWidth()[Ghost(TEXT("REPAIR ENGINES"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Install"));}))];
  V->AddSlot().AutoHeight().Padding(0,0,0,18)[Actions];
  auto Log=SNew(SVerticalBox);
  Log->AddSlot().AutoHeight()[Label(TEXT("AUTO AUDIT  /  LATEST REPORT"))];
  Log->AddSlot().AutoHeight().Padding(0,13,0,0)
   [SAssignNew(DiagnosticContent,STextBlock).Text(FText::FromString(DiagnosticOverview()))
    .AutoWrapText(true).Font(FCoreStyle::GetDefaultFontStyle("Regular",13)).ColorAndOpacity(Ink())];
  V->AddSlot().AutoHeight()[Panel(Log)];
  V->AddSlot().AutoHeight().Padding(0,15,0,0)[Text(TEXT("A PASS confirms only that specific health check, not game compatibility."),13,false,Muted())];
  return V;
 }
 FString LastGtaPkg() const {
  FString P;
  const FString File=FPaths::Combine(FPlatformMisc::GetEnvironmentVariable(TEXT("LOCALAPPDATA")),TEXT("COYOTE X"),TEXT("GTA6LastPkg.txt"));
  if(FFileHelper::LoadFileToString(P,*File)){P.TrimStartAndEndInline();if(!P.IsEmpty())return P;}
  return TEXT("No GTA 6 PS5 package selected. Choose one using PREPARE.");
 }
 TSharedRef<SWidget> Gta6LabPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("GTA 6  /  PS5 LAB"),TEXT("Experimental preflight and user-confirmed first boot. Game compatibility is not established."))];
  auto H=SNew(SVerticalBox);
  H->AddSlot().AutoHeight()[Label(TEXT("PS5 LAB  /  CONTROL CENTER"))];
  H->AddSlot().AutoHeight().Padding(0,10,0,8)[Heading(TEXT("PREPARE THE FIRST BOOT"),29)];
  H->AddSlot().AutoHeight().Padding(0,0,0,15)[Text(TEXT("Choose a complete, legitimately obtained PS5 PKG. Check package header, space, hardware and experimental emulators before any extraction."),14,false,Muted())];
  H->AddSlot().AutoHeight().Padding(0,0,0,15)[Text(LastGtaPkg(),12,true,FLinearColor(.55f,.79f,1.f,1.f))];
  auto Buttons=SNew(SHorizontalBox);
  Buttons->AddSlot().AutoWidth().Padding(0,0,10,0)[Action(TEXT("01  PREPARE GTA 6"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("GTA6"));}))];
  Buttons->AddSlot().AutoWidth().Padding(0,0,10,0)[Ghost(TEXT("02  FIRST BOOT PKG"),FOnClicked::CreateLambda([this](){return RunPs5Tool(TEXT("FirstBoot"));}))];
  Buttons->AddSlot().AutoWidth()[Ghost(TEXT("GTA REPORTS"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Reports"));}))];
  H->AddSlot().AutoHeight()[Buttons];
  V->AddSlot().AutoHeight()[SNew(SBorder).BorderImage(&HeroBrush).Padding(24)[H]];
  auto Steps=SNew(SHorizontalBox);
  auto One=SNew(SVerticalBox);
  One->AddSlot().AutoHeight()[Label(TEXT("01 / PKG INSPECTION"))];
  One->AddSlot().AutoHeight().Padding(0,10)[Heading(TEXT("READ ONLY"),19)];
  One->AddSlot().AutoHeight()[Text(TEXT("Header and disk checks do not establish authenticity, completeness or decryptability."),12,false,Muted())];
  Steps->AddSlot().FillWidth(1).Padding(0,0,10,0)[Panel(One)];
  auto Two=SNew(SVerticalBox);
  Two->AddSlot().AutoHeight()[Label(TEXT("02 / PS5 ENGINE"))];
  Two->AddSlot().AutoHeight().Padding(0,10)[Heading(TEXT("KYTYPLUS"),19)];
  Two->AddSlot().AutoHeight()[Text(TEXT("Separate experimental parser. Encrypted or unsupported PKG content will stop the test."),12,false,Muted())];
  Steps->AddSlot().FillWidth(1).Padding(0,0,10,0)[Panel(Two)];
  auto Three=SNew(SVerticalBox);
  Three->AddSlot().AutoHeight()[Label(TEXT("03 / DIAGNOSTIC BOOT"))];
  Three->AddSlot().AutoHeight().Padding(0,10)[Heading(TEXT("OPT-IN"),19)];
  Three->AddSlot().AutoHeight()[Text(TEXT("Extraction and boot require explicit confirmation and may be incompatible."),12,false,Muted())];
  Steps->AddSlot().FillWidth(1)[Panel(Three)];
  V->AddSlot().AutoHeight().Padding(0,17,0,12)[Steps];
  V->AddSlot().AutoHeight()[Ghost(TEXT("RUN FULL SYSTEM AUDIT"),FOnClicked::CreateLambda([this](){return RunEngineHub(TEXT("Audit"));}))];
  return V;
 }

 
 TSharedRef<SWidget> StorePage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("COYOTE X STORE"),TEXT("Original digital games. Buy on official retailer sites. Affiliate commissions require approved partnerships."))];
  auto Hero=SNew(SVerticalBox);
  Hero->AddSlot().AutoHeight()[Label(TEXT("LEGITIMATE DIGITAL GAME STORES  /  PC & XBOX"))];
  Hero->AddSlot().AutoHeight().Padding(0,10,0,9)[Heading(TEXT("DISCOVER. BUY. PLAY."),29)];
  Hero->AddSlot().AutoHeight().Padding(0,0,0,13)[Text(TEXT("Browse actual Fanatical and Green Man Gaming product pages. Prices and availability are shown by the retailer, not invented by COYOTE X. Checkout occurs in the external browser."),13,false,Muted())];
  auto Buttons=SNew(SHorizontalBox);
  Buttons->AddSlot().AutoWidth().Padding(0,0,9,0)[Action(TEXT("BROWSE GAMES"),FOnClicked::CreateLambda([this](){return RunStore(TEXT("Catalog"));}))];
  Buttons->AddSlot().AutoWidth().Padding(0,0,9,0)[Ghost(TEXT("PARTNER SETUP"),FOnClicked::CreateLambda([this](){return RunStore(TEXT("Setup"));}))];
  Buttons->AddSlot().AutoWidth()[Ghost(TEXT("EARNINGS"),FOnClicked::CreateLambda([this](){return RunStore(TEXT("Earnings"));}))];
  Hero->AddSlot().AutoHeight()[Buttons];
  V->AddSlot().AutoHeight()[SNew(SBorder).BorderImage(&HeroBrush).Padding(24)[Hero]];
  auto Stores=SNew(SHorizontalBox);
  auto Fan=SNew(SVerticalBox);
  Fan->AddSlot().AutoHeight()[Label(TEXT("OFFICIAL RETAILER"))];
  Fan->AddSlot().AutoHeight().Padding(0,9,0,9)[Heading(TEXT("FANATICAL"),25)];
  Fan->AddSlot().AutoHeight().Padding(0,0,0,13)[Text(TEXT("PC and Xbox listings. Fanatical's affiliate program uses Awin and requires acceptance."),13,false,Muted())];
  Fan->AddSlot().AutoHeight()[Ghost(TEXT("VIEW FANATICAL GAMES"),FOnClicked::CreateLambda([this](){return RunStore(TEXT("Catalog"));}))];
  Stores->AddSlot().FillWidth(1).Padding(0,0,10,0)[Panel(Fan)];
  auto GMG=SNew(SVerticalBox);
  GMG->AddSlot().AutoHeight()[Label(TEXT("OFFICIAL RETAILER"))];
  GMG->AddSlot().AutoHeight().Padding(0,9,0,9)[Heading(TEXT("GREEN MAN GAMING"),24)];
  GMG->AddSlot().AutoHeight().Padding(0,0,0,13)[Text(TEXT("Official PC game storefront. Live catalog API access is subject to business affiliate approval."),13,false,Muted())];
  GMG->AddSlot().AutoHeight()[Ghost(TEXT("VIEW PC GAMES"),FOnClicked::CreateLambda([this](){return RunStore(TEXT("Catalog"));}))];
  Stores->AddSlot().FillWidth(1)[Panel(GMG)];
  V->AddSlot().AutoHeight().Padding(0,17,0,0)[Stores];
  auto Featured=SNew(SVerticalBox);
  Featured->AddSlot().AutoHeight()[Label(TEXT("VERIFIED PRODUCT PAGES / PRICE AT RETAILER"))];
  auto Grid=SNew(SHorizontalBox);
  auto P1=SNew(SVerticalBox);
  P1->AddSlot().AutoHeight()[Heading(TEXT("HOGWARTS LEGACY"),17)];
  P1->AddSlot().AutoHeight().Padding(0,8,0,12)[Text(TEXT("PC / STEAM / FANATICAL"),11,true,Muted())];
  P1->AddSlot().AutoHeight()[Action(TEXT("VIEW & BUY"),FOnClicked::CreateLambda([this](){return BuyOfficialGame(TEXT("fan-hogwarts-pc"));}))];
  Grid->AddSlot().FillWidth(1).Padding(0,0,8,0)[Panel(P1)];
  auto P2=SNew(SVerticalBox);
  P2->AddSlot().AutoHeight()[Heading(TEXT("GTA V"),17)];
  P2->AddSlot().AutoHeight().Padding(0,8,0,12)[Text(TEXT("XBOX SERIES X/S / FANATICAL"),11,true,Muted())];
  P2->AddSlot().AutoHeight()[Action(TEXT("VIEW & BUY"),FOnClicked::CreateLambda([this](){return BuyOfficialGame(TEXT("fan-gta-v-xbox"));}))];
  Grid->AddSlot().FillWidth(1).Padding(0,0,8,0)[Panel(P2)];
  auto P3=SNew(SVerticalBox);
  P3->AddSlot().AutoHeight()[Heading(TEXT("DEATH STRANDING"),17)];
  P3->AddSlot().AutoHeight().Padding(0,8,0,12)[Text(TEXT("PC / GREEN MAN GAMING"),11,true,Muted())];
  P3->AddSlot().AutoHeight()[Action(TEXT("VIEW & BUY"),FOnClicked::CreateLambda([this](){return BuyOfficialGame(TEXT("gmg-death-stranding-pc"));}))];
  Grid->AddSlot().FillWidth(1)[Panel(P3)];
  Featured->AddSlot().AutoHeight().Padding(0,10,0,0)[Grid];
  V->AddSlot().AutoHeight().Padding(0,17,0,0)[Featured];
  auto Dis=SNew(SVerticalBox);
  Dis->AddSlot().AutoHeight()[Label(TEXT("CHECKOUT & PRIVACY"))];
  Dis->AddSlot().AutoHeight().Padding(0,9,0,13)[Text(TEXT("COYOTE X never handles payment cards, passwords or redemption keys. Affiliate links are OFF until configured; clicking BUY never proves a sale. Only imported partner transaction reports can show commission amounts."),13,false,Muted())];
  Dis->AddSlot().AutoHeight()[Ghost(TEXT("CHECK STORE CONFIGURATION"),FOnClicked::CreateLambda([this](){return RunStore(TEXT("Audit"));}))];
  V->AddSlot().AutoHeight().Padding(0,17,0,0)[Panel(Dis)];
  return V;
 }


 // OWNER HUB 9.0 — native Slate interface; no embedded external browser.
 // Supabase publishable key is PUBLIC client configuration, not a service-role credential.
 // Owner authorization is enforced by server-side RLS using cx_web_owners.
 static FString OwnerCloud(){return TEXT("https://zxrokgzdgydeimmouiwn.supabase.co");}
 static FString OwnerPublicKey(){return TEXT("sb_publishable_FD84iF2hJjPl4L61CuwnPQ_qXTjq_uh");}
 FString OwnerAccessToken,OwnerUserId;
 bool OwnerVerified=false;
 TSharedPtr<STextBlock> OwnerMessage,OwnerLedgerView;
 TSharedPtr<SEditableTextBox> OwnerEmail,OwnerPassword,OwnerDonation,OwnerRelease,
  OwnerSha,OwnerVersion,OwnerFan,OwnerGmg,OwnerPartner,OwnerAmount,OwnerCurrency,
  OwnerEvent,OwnerReference;
 TSharedPtr<SCheckBox> OwnerDonationOn,OwnerReleaseOn,OwnerAffiliateOn;
 void OwnerNote(const FString& S){
  if(OwnerMessage.IsValid())OwnerMessage->SetText(FText::FromString(S));
 }
 void OwnerRequest(const FString& Endpoint,const FString& Verb,const FString& Token,const FString& Payload,
   TFunction<void(int32,const FString&)> Callback){
  auto Request=FHttpModule::Get().CreateRequest();
  Request->SetURL(OwnerCloud()+Endpoint);
  Request->SetVerb(Verb);
  Request->SetHeader(TEXT("apikey"),OwnerPublicKey());
  if(!Token.IsEmpty())Request->SetHeader(TEXT("Authorization"),TEXT("Bearer ")+Token);
  Request->SetHeader(TEXT("Accept"),TEXT("application/json"));
  if(Verb==TEXT("POST")||Verb==TEXT("PATCH")){
   Request->SetHeader(TEXT("Content-Type"),TEXT("application/json"));
   if(Endpoint.StartsWith(TEXT("/rest/v1/"))){
    Request->SetHeader(TEXT("Prefer"),Endpoint.Contains(TEXT("on_conflict=user_id"))?
     TEXT("resolution=merge-duplicates,return=representation"):TEXT("return=representation"));
   }
   Request->SetContentAsString(Payload);
  }
  Request->SetTimeout(20.f);
  auto Fn=MakeShared<TFunction<void(int32,const FString&)>>(MoveTemp(Callback));
  Request->OnProcessRequestComplete().BindLambda([Fn](FHttpRequestPtr, FHttpResponsePtr Response,bool Ok){
   const int32 Code=(Ok&&Response.IsValid())?Response->GetResponseCode():0;
   const FString Data=(Ok&&Response.IsValid())?Response->GetContentAsString():FString();
   AsyncTask(ENamedThreads::GameThread,[Fn,Code,Data](){(*Fn)(Code,Data);});
  });
  if(!Request->ProcessRequest()){
   AsyncTask(ENamedThreads::GameThread,[Fn](){(*Fn)(0,FString());});
  }
 }
 static FString OwnerJson(const TSharedRef<FJsonObject>& J){
  FString S;auto W=TJsonWriterFactory<>::Create(&S);FJsonSerializer::Serialize(J,W);return S;
 }
 static bool OwnerValidUrl(const FString& In,const TArray<FString>& Hosts,const FString& RequiredPath=FString()){
  FString S=In.TrimStartAndEnd();
  if(S.IsEmpty())return true; // Blank values are encoded as JSON null.
  if(!S.StartsWith(TEXT("https://"),ESearchCase::IgnoreCase)||S.Contains(TEXT("\""))||S.Contains(TEXT("\\"))||S.Contains(TEXT(" "))||S.Contains(TEXT("@"))||S.Contains(TEXT("#")))return false;
  const FString Rest=S.Mid(8);
  FString Host,Tail;
  if(!Rest.Split(TEXT("/"),&Host,&Tail))return false;
  Host=Host.ToLower();
  if(!Hosts.Contains(Host))return false;
  return RequiredPath.IsEmpty()||Tail.StartsWith(RequiredPath,ESearchCase::CaseSensitive);
 }
 static bool OwnerValidSha(const FString& Sha){
  if(Sha.Len()!=64)return false;
  for(TCHAR C:Sha)if(!((C>='0'&&C<='9')||(C>='a'&&C<='f')||(C>='A'&&C<='F')))return false;
  return true;
 }
 FString OwnerInput(const TSharedPtr<SEditableTextBox>& Field) const {
  FString V=Field.IsValid()?Field->GetText().ToString():FString();
  V.TrimStartAndEndInline();return V;
 }
 void OwnerPut(TSharedPtr<SEditableTextBox>& Field,const FString& Value){
  if(Field.IsValid())Field->SetText(FText::FromString(Value));
 }
 static FString OwnerNullable(const FString& S){return S;}
 void OwnerClear(){
  OwnerAccessToken.Empty();OwnerUserId.Empty();OwnerVerified=false;
  for(auto F:{OwnerDonation,OwnerRelease,OwnerSha,OwnerVersion,OwnerFan,OwnerGmg}){
   if(F.IsValid())F->SetText(FText::GetEmpty());
  }
  for(auto Box:{OwnerDonationOn,OwnerReleaseOn,OwnerAffiliateOn})if(Box.IsValid())Box->SetIsChecked(ECheckBoxState::Unchecked);
  if(OwnerPassword.IsValid())OwnerPassword->SetText(FText::GetEmpty());
  if(OwnerLedgerView.IsValid())OwnerLedgerView->SetText(FText::FromString(TEXT("No owner ledger loaded. Login required.")));
 }
 FReply OwnerLogout(){return AccountLogout();}
 FReply OwnerLogin(){
  if(OwnerVerified){OwnerNote(TEXT("You are already signed in as an authorized owner."));return FReply::Handled();}
  FString Email=OwnerInput(OwnerEmail);
  const FString Password=OwnerInput(OwnerPassword);
  if(!Email.Contains(TEXT("@"))||Password.IsEmpty()||Email.Len()>254){
   OwnerNote(TEXT("Enter your existing Supabase owner email and password."));return FReply::Handled();
  }
  auto Json=MakeShared<FJsonObject>();
  Json->SetStringField(TEXT("email"),Email);
  Json->SetStringField(TEXT("password"),Password);
  if(OwnerPassword.IsValid())OwnerPassword->SetText(FText::GetEmpty());
  OwnerNote(TEXT("Checking identity and owner authorization..."));
  OwnerRequest(TEXT("/auth/v1/token?grant_type=password"),TEXT("POST"),FString(),OwnerJson(Json.ToSharedRef()),
  [this](int32 Code,const FString& Body){
   if(Code!=200){OwnerNote(TEXT("Sign-in failed. Check your Supabase credentials and account verification."));return;}
   TSharedPtr<FJsonObject> J;const auto Reader=TJsonReaderFactory<>::Create(Body);
   if(!FJsonSerializer::Deserialize(Reader,J)||!J.IsValid()){OwnerNote(TEXT("Invalid login response."));return;}
   FString Token,Uid;
   J->TryGetStringField(TEXT("access_token"),Token);
   const TSharedPtr<FJsonObject>* User=nullptr;
   if(J->TryGetObjectField(TEXT("user"),User)&&User&&User->IsValid())(*User)->TryGetStringField(TEXT("id"),Uid);
   if(Token.IsEmpty()||Uid.IsEmpty()){OwnerNote(TEXT("Login response missing authorization details."));return;}
   OwnerRequest(TEXT("/rest/v1/cx_web_owners?select=user_id&user_id=eq.")+Uid,TEXT("GET"),Token,FString(),
   [this,Token,Uid](int32 OwnerCode,const FString& Result){
    TArray<TSharedPtr<FJsonValue>> Entries;
    const bool Parsed=FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Result),Entries);
    if(OwnerCode!=200||!Parsed||Entries.Num()!=1){OwnerClear();OwnerNote(TEXT("Access denied: authenticated account has NOT been approved as COYOTE X owner. Use Supabase Dashboard > Authentication to verify your UUID."));return;}
    AccountWipeLocal();
    AccountAccessToken=Token;AccountUserId=Uid;AccountCurrentEmail=OwnerInput(OwnerEmail);
    OwnerAccessToken=Token;OwnerUserId=Uid;OwnerVerified=true;
    AccountShowRole();AccountReadProfile(AccountSessionGeneration);
    AccountMessage(TEXT("OWNER session verified. Website and finance controls unlocked."));
    OwnerNote(TEXT("OWNER VERIFIED via Supabase RLS. Settings and finance controls are now unlocked."));
    OwnerRefresh();
   });
  });
  return FReply::Handled();
 }
 void OwnerRefresh(){
  if(!OwnerVerified||OwnerAccessToken.IsEmpty())return;
  OwnerRequest(TEXT("/rest/v1/cx_web_settings?select=donation_url,donation_enabled,release_url,release_sha256,release_version,release_enabled,fanatical_affiliate_url,gmg_affiliate_url,affiliate_enabled&id=eq.1"),TEXT("GET"),OwnerAccessToken,FString(),
   [this](int32 Code,const FString& Body){
    TArray<TSharedPtr<FJsonValue>> Rows;
    if(Code!=200||!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body),Rows)||Rows.Num()!=1){
     OwnerNote(TEXT("Could not read website settings; verify owner policy and internet."));return;
    }
    auto J=Rows[0]->AsObject();
    if(!J.IsValid())return;
    auto Field=[J](const TCHAR* Key)->FString {FString S;J->TryGetStringField(Key,S);return S;};
    OwnerPut(OwnerDonation,Field(TEXT("donation_url")));
    OwnerPut(OwnerRelease,Field(TEXT("release_url")));
    OwnerPut(OwnerSha,Field(TEXT("release_sha256")));
    OwnerPut(OwnerVersion,Field(TEXT("release_version")));
    OwnerPut(OwnerFan,Field(TEXT("fanatical_affiliate_url")));
    OwnerPut(OwnerGmg,Field(TEXT("gmg_affiliate_url")));
    if(OwnerDonationOn.IsValid())OwnerDonationOn->SetIsChecked(J->GetBoolField(TEXT("donation_enabled"))?ECheckBoxState::Checked:ECheckBoxState::Unchecked);
    if(OwnerReleaseOn.IsValid())OwnerReleaseOn->SetIsChecked(J->GetBoolField(TEXT("release_enabled"))?ECheckBoxState::Checked:ECheckBoxState::Unchecked);
    if(OwnerAffiliateOn.IsValid())OwnerAffiliateOn->SetIsChecked(J->GetBoolField(TEXT("affiliate_enabled"))?ECheckBoxState::Checked:ECheckBoxState::Unchecked);
    OwnerNote(TEXT("Public website settings synchronized from COYOTE-X-Cloud."));
   });
  OwnerRequest(TEXT("/rest/v1/cx_web_ledger?select=partner,commission_amount,currency,verification,occurred_at&order=occurred_at.desc&limit=30"),TEXT("GET"),OwnerAccessToken,FString(),
   [this](int32 Code,const FString& Body){
    TArray<TSharedPtr<FJsonValue>> Rows;
    if(Code!=200||!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body),Rows)){
     if(OwnerLedgerView.IsValid())OwnerLedgerView->SetText(FText::FromString(TEXT("Financial reports could not be loaded.")));
     return;
    }
    FString TextReport=FString::Printf(TEXT("REPORT ENTRIES: %d  |  NO CONFIRMED PAYOUTS\n"),Rows.Num());
    for(const auto& Entry:Rows){
     auto J=Entry.IsValid()?Entry->AsObject():nullptr;if(!J.IsValid())continue;
     FString Partner,Curr,Date;
     J->TryGetStringField(TEXT("partner"),Partner);
     J->TryGetStringField(TEXT("currency"),Curr);
     J->TryGetStringField(TEXT("occurred_at"),Date);
     double Amount=0;J->TryGetNumberField(TEXT("commission_amount"),Amount);
     TextReport+=FString::Printf(TEXT("%s  |  %s  |  %.2f %s  |  UNVERIFIED IMPORT\n"),*Date.Left(10),*Partner,Amount,*Curr);
    }
    if(Rows.Num()==0)TextReport+=TEXT("No financial reports yet. The launcher has no payout balance.");
    if(OwnerLedgerView.IsValid())OwnerLedgerView->SetText(FText::FromString(TextReport.Left(5000)));
   });
 }
 FReply OwnerReload(){if(!OwnerVerified){OwnerNote(TEXT("Owner login required."));return FReply::Handled();}OwnerRefresh();return FReply::Handled();}
 FReply OwnerSave(){
  if(!OwnerVerified||OwnerAccessToken.IsEmpty()){OwnerNote(TEXT("Unauthorized. Sign in as the approved owner."));return FReply::Handled();}
  const FString Donation=OwnerInput(OwnerDonation),Release=OwnerInput(OwnerRelease),
   Sha=OwnerInput(OwnerSha),Version=OwnerInput(OwnerVersion),
   Fan=OwnerInput(OwnerFan),GMG=OwnerInput(OwnerGmg);
  const bool Donate=OwnerDonationOn.IsValid()&&OwnerDonationOn->IsChecked()==ECheckBoxState::Checked;
  const bool Publish=OwnerReleaseOn.IsValid()&&OwnerReleaseOn->IsChecked()==ECheckBoxState::Checked;
  const bool Affiliate=OwnerAffiliateOn.IsValid()&&OwnerAffiliateOn->IsChecked()==ECheckBoxState::Checked;
  if(!OwnerValidUrl(Donation,{TEXT("ko-fi.com"),TEXT("www.ko-fi.com"),TEXT("paypal.me"),TEXT("www.paypal.me"),TEXT("paypal.com"),TEXT("www.paypal.com")})||
    !OwnerValidUrl(Release,{TEXT("github.com")},TEXT("kobyj609-hash/COYOTE-X-Update-/releases/download/"))||
    !OwnerValidUrl(Fan,{TEXT("fanatical.com"),TEXT("www.fanatical.com"),TEXT("awin1.com"),TEXT("www.awin1.com")})||
    !OwnerValidUrl(GMG,{TEXT("greenmangaming.com"),TEXT("www.greenmangaming.com")})){
    OwnerNote(TEXT("URL rejected. Use only approved HTTPS donation, GitHub Release or retailer links."));return FReply::Handled();
  }
  if(!Sha.IsEmpty()&&!OwnerValidSha(Sha)){OwnerNote(TEXT("SHA-256 must be exactly 64 hexadecimal characters."));return FReply::Handled();}
  if((Donate&&Donation.IsEmpty())||(Publish&&(Release.IsEmpty()||Sha.IsEmpty()||Version.IsEmpty()))||
     (Affiliate&&Fan.IsEmpty()&&GMG.IsEmpty())){
    OwnerNote(TEXT("Cannot enable a feature with missing provider, approved partner or verified release details."));return FReply::Handled();
  }
  if(Publish&&FMessageDialog::Open(EAppMsgType::YesNo,FText::FromString(TEXT("Publish this installer on your public website? You must have tested it in Windows and independently verified SHA-256.")))!=EAppReturnType::Yes){
   OwnerNote(TEXT("Publishing cancelled by owner."));return FReply::Handled();
  }
  auto J=MakeShared<FJsonObject>();
  auto NullOrString=[J](const TCHAR* K,const FString& V){
   if(V.IsEmpty())J->SetField(K,MakeShared<FJsonValueNull>());
   else J->SetStringField(K,V);
  };
  NullOrString(TEXT("donation_url"),Donation);
  NullOrString(TEXT("release_url"),Release);
  NullOrString(TEXT("release_sha256"),Sha);
  NullOrString(TEXT("release_version"),Version);
  NullOrString(TEXT("fanatical_affiliate_url"),Fan);
  NullOrString(TEXT("gmg_affiliate_url"),GMG);
  J->SetBoolField(TEXT("donation_enabled"),Donate);
  J->SetBoolField(TEXT("release_enabled"),Publish);
  J->SetBoolField(TEXT("affiliate_enabled"),Affiliate);
  OwnerNote(TEXT("Saving verified owner configuration to the cloud..."));
  OwnerRequest(TEXT("/rest/v1/cx_web_settings?id=eq.1&select=id"),TEXT("PATCH"),OwnerAccessToken,OwnerJson(J.ToSharedRef()),
   [this](int32 Code,const FString& Body){
    TArray<TSharedPtr<FJsonValue>> Rows;
    if(Code>=200&&Code<300&&FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body),Rows)&&Rows.Num()==1)
     OwnerNote(TEXT("SAVED: COYOTE-X-Cloud accepted owner settings. The public site will read the new values."));
    else OwnerNote(TEXT("SAVE FAILED. Check approved account, link constraints and connectivity. No changes confirmed."));
   });
  return FReply::Handled();
 }
 FReply OwnerAddReport(){
  if(!OwnerVerified){OwnerNote(TEXT("Owner login required."));return FReply::Handled();}
  const FString Partner=OwnerInput(OwnerPartner),AmountText=OwnerInput(OwnerAmount),
   Currency=OwnerInput(OwnerCurrency).ToUpper(),Event=OwnerInput(OwnerEvent),
   Reference=OwnerInput(OwnerReference);
  double Amount=0;
  if(Partner.Len()<2||Partner.Len()>96||!FDefaultValueHelper::ParseDouble(AmountText,Amount)||
     !FMath::IsFinite(Amount)||Amount<0||Amount>1000000000||Currency.Len()!=3||
     !(Event==TEXT("affiliate_import")||Event==TEXT("donation_import")||Event==TEXT("software_sale_import"))){
    OwnerNote(TEXT("Invalid report. Use partner, non-negative numeric amount, 3-letter currency and approved event type."));return FReply::Handled();
  }
  for(TCHAR C:Currency)if(C<'A'||C>'Z'){OwnerNote(TEXT("Invalid ISO currency code."));return FReply::Handled();}
  if(FMessageDialog::Open(EAppMsgType::YesNo,FText::FromString(TEXT("Import this MANUAL UNVERIFIED report? It is NOT proof that money was paid out.")))!=EAppReturnType::Yes)return FReply::Handled();
  auto J=MakeShared<FJsonObject>();
  J->SetStringField(TEXT("partner"),Partner);
  J->SetNumberField(TEXT("commission_amount"),Amount);
  J->SetStringField(TEXT("currency"),Currency);
  J->SetStringField(TEXT("event_type"),Event);
  J->SetStringField(TEXT("occurred_at"),FDateTime::UtcNow().ToIso8601());
  J->SetStringField(TEXT("verification"),TEXT("UNVERIFIED_MANUAL_IMPORT"));
  if(!Reference.IsEmpty())J->SetStringField(TEXT("external_reference"),Reference.Left(120));
  OwnerRequest(TEXT("/rest/v1/cx_web_ledger?select=id"),TEXT("POST"),OwnerAccessToken,OwnerJson(J.ToSharedRef()),
   [this](int32 Code,const FString& Body){
    TArray<TSharedPtr<FJsonValue>> Rows;
    if(Code>=200&&Code<300&&FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body),Rows)&&Rows.Num()==1){
     OwnerNote(TEXT("UNVERIFIED report saved. Do not count as paid revenue."));OwnerRefresh();
    }else OwnerNote(TEXT("Report import rejected. It is not recorded as paid revenue."));
   });
  return FReply::Handled();
 }

 // COYOTE X Accounts — email/password Supabase Auth, ephemeral session, per-user RLS.
 // All users have standard rights by default; owner membership is exclusively server controlled.
 FString AccountAccessToken,AccountUserId,AccountCurrentEmail;
 TSharedPtr<SEditableTextBox> AccountEmail,AccountPassword,AccountDisplay;
 TSharedPtr<STextBlock> AccountStatus,AccountRole,AccountProfileStatus;
 bool AccountBusy=false;
 uint64 AccountSessionGeneration=0;
 void AccountMessage(const FString& S){if(AccountStatus.IsValid())AccountStatus->SetText(FText::FromString(S));}
 void AccountShowRole(){
  if(AccountRole.IsValid())AccountRole->SetText(FText::FromString(
   AccountAccessToken.IsEmpty()?TEXT("GUEST  /  NOT SIGNED IN"):
   OwnerVerified?TEXT("OWNER  /  PRIVILEGED ACCOUNT"):TEXT("USER  /  STANDARD ACCOUNT")));
 }
 FString AccountField(const TSharedPtr<SEditableTextBox>& F) const {
  FString V=F.IsValid()?F->GetText().ToString():FString();V.TrimStartAndEndInline();return V;
 }
 void AccountWipeLocal(){
  ++AccountSessionGeneration;
  AccountAccessToken.Empty();AccountUserId.Empty();AccountCurrentEmail.Empty();
  AccountBusy=false;
  OwnerClear();
  if(AccountPassword.IsValid())AccountPassword->SetText(FText::GetEmpty());
  if(AccountProfileStatus.IsValid())AccountProfileStatus->SetText(FText::FromString(TEXT("No profile loaded.")));
  AccountShowRole();
 }
 FReply AccountLogout(){
  const FString OldToken=AccountAccessToken.IsEmpty()?OwnerAccessToken:AccountAccessToken;
  AccountWipeLocal();
  AccountMessage(TEXT("Signed out. No passwords or session tokens are saved to disk."));
  if(!OldToken.IsEmpty())OwnerRequest(TEXT("/auth/v1/logout"),TEXT("POST"),OldToken,TEXT("{}"),
   [](int32,const FString&){}); // Revoke the server session where available.
  return FReply::Handled();
 }
 void AccountReadProfile(uint64 Gen){
  if(AccountAccessToken.IsEmpty()||AccountUserId.IsEmpty())return;
  OwnerRequest(TEXT("/rest/v1/coyote_profiles?select=display_name&user_id=eq.")+AccountUserId,
   TEXT("GET"),AccountAccessToken,FString(),
   [this,Gen](int32 Code,const FString& Data){
    if(Gen!=AccountSessionGeneration)return;
    TArray<TSharedPtr<FJsonValue>> Rows;
    if(Code==200&&FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Data),Rows)){
     FString Name;
     if(Rows.Num()>0&&Rows[0].IsValid()&&Rows[0]->AsObject().IsValid())
      Rows[0]->AsObject()->TryGetStringField(TEXT("display_name"),Name);
     if(AccountDisplay.IsValid()&&!Name.IsEmpty())AccountDisplay->SetText(FText::FromString(Name));
     if(AccountProfileStatus.IsValid())AccountProfileStatus->SetText(
      FText::FromString(Name.IsEmpty()?TEXT("Choose a public display name and click SAVE PROFILE."):TEXT("PROFILE  /  ")+Name));
    }else if(AccountProfileStatus.IsValid())
     AccountProfileStatus->SetText(FText::FromString(TEXT("Could not load profile. Check your connection.")));
   });
 }
 void AccountReadOwner(uint64 Gen,const FString& Token,const FString& Uid){
  OwnerRequest(TEXT("/rest/v1/cx_web_owners?select=user_id&user_id=eq.")+Uid,TEXT("GET"),Token,FString(),
   [this,Gen,Token,Uid](int32 Code,const FString& Data){
    if(Gen!=AccountSessionGeneration)return;
    TArray<TSharedPtr<FJsonValue>> Rows;
    const bool Valid=Code==200&&FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Data),Rows);
    if(!Valid){
     AccountWipeLocal();
     AccountMessage(TEXT("Could not verify account permissions. Login again after checking the network."));
     return;
    }
    OwnerVerified=(Rows.Num()==1);
    if(OwnerVerified){
     OwnerAccessToken=Token;OwnerUserId=Uid;
     OwnerNote(TEXT("Owner session is verified. The private control center is unlocked."));
     OwnerRefresh();
    }else{
     OwnerAccessToken.Empty();OwnerUserId.Empty();
     OwnerNote(TEXT("Owner controls locked. This is a normal USER account."));
    }
    AccountShowRole();
    AccountMessage(OwnerVerified?TEXT("Logged in as OWNER. You may open OWNER HUB."):
     TEXT("Logged in as USER. Library and Store are available."));
   });
 }
 FReply AccountLogin(){
  if(AccountBusy){AccountMessage(TEXT("Authentication request already running."));return FReply::Handled();}
  const FString Email=AccountField(AccountEmail);
  const FString Password=AccountPassword.IsValid()?AccountPassword->GetText().ToString():FString();
  if(!Email.Contains(TEXT("@"))||Email.Len()>254||Password.IsEmpty()||Password.Len()>256){
   AccountMessage(TEXT("Enter a valid email and the password for your account."));return FReply::Handled();
  }
  AccountWipeLocal();
  if(AccountPassword.IsValid())AccountPassword->SetText(FText::GetEmpty());
  AccountBusy=true;
  const uint64 Gen=AccountSessionGeneration;
  auto Data=MakeShared<FJsonObject>();Data->SetStringField(TEXT("email"),Email);Data->SetStringField(TEXT("password"),Password);
  AccountMessage(TEXT("Signing in securely via COYOTE-X-Cloud..."));
  OwnerRequest(TEXT("/auth/v1/token?grant_type=password"),TEXT("POST"),FString(),OwnerJson(Data.ToSharedRef()),
   [this,Gen,Email](int32 Code,const FString& Body){
    if(Gen!=AccountSessionGeneration)return;
    AccountBusy=false;
    if(Code!=200){AccountMessage(TEXT("Login failed. Verify your email, password and email confirmation."));return;}
    TSharedPtr<FJsonObject> Obj;
    if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body),Obj)||!Obj.IsValid()){
     AccountMessage(TEXT("Invalid authentication response."));return;
    }
    FString Token,Uid;Obj->TryGetStringField(TEXT("access_token"),Token);
    const TSharedPtr<FJsonObject>* User=nullptr;
    if(Obj->TryGetObjectField(TEXT("user"),User)&&User&&User->IsValid())
     (*User)->TryGetStringField(TEXT("id"),Uid);
    if(Token.IsEmpty()||Uid.IsEmpty()){
     AccountMessage(TEXT("Sign-in did not return a usable session."));return;
    }
    AccountAccessToken=Token;AccountUserId=Uid;AccountCurrentEmail=Email;
    if(AccountDisplay.IsValid())AccountDisplay->SetText(FText::GetEmpty());
    AccountReadProfile(Gen);
    AccountReadOwner(Gen,Token,Uid);
   });
  return FReply::Handled();
 }
 FReply AccountSignup(){
  if(AccountBusy){AccountMessage(TEXT("Another authentication request is running."));return FReply::Handled();}
  const FString Email=AccountField(AccountEmail);
  const FString Password=AccountPassword.IsValid()?AccountPassword->GetText().ToString():FString();
  if(!Email.Contains(TEXT("@"))||Email.Len()>254||Password.Len()<8||Password.Len()>256){
   AccountMessage(TEXT("Enter an email and a new password containing at least 8 characters."));return FReply::Handled();
  }
  if(FMessageDialog::Open(EAppMsgType::YesNo,FText::FromString(
    TEXT("Create a free COYOTE X user account with this email? An email-confirmation message may be required. This never grants OWNER permissions.")))!=EAppReturnType::Yes)
   return FReply::Handled();
  AccountBusy=true;
  const uint64 Gen=AccountSessionGeneration;
  if(AccountPassword.IsValid())AccountPassword->SetText(FText::GetEmpty());
  auto Data=MakeShared<FJsonObject>();Data->SetStringField(TEXT("email"),Email);Data->SetStringField(TEXT("password"),Password);
  OwnerRequest(TEXT("/auth/v1/signup"),TEXT("POST"),FString(),OwnerJson(Data.ToSharedRef()),
   [this,Gen](int32 Code,const FString& Body){
    if(Gen!=AccountSessionGeneration)return;
    AccountBusy=false;
    if(Code!=200&&Code!=201){AccountMessage(TEXT("Registration failed. Check account/email settings and try again."));return;}
    AccountMessage(TEXT("Sign-up request accepted. Check your email inbox for the confirmation link, then use LOGIN. New accounts are USER, never OWNER."));
   });
  return FReply::Handled();
 }
 FReply AccountSaveDisplay(){
  if(AccountAccessToken.IsEmpty()||AccountUserId.IsEmpty()){
   AccountMessage(TEXT("Log in before editing your profile."));return FReply::Handled();
  }
  const FString Nick=AccountField(AccountDisplay);
  if(Nick.IsEmpty()||Nick.Len()>64){
   AccountMessage(TEXT("Display name must contain 1–64 characters."));return FReply::Handled();
  }
  auto Data=MakeShared<FJsonObject>();
  Data->SetStringField(TEXT("user_id"),AccountUserId);
  Data->SetStringField(TEXT("display_name"),Nick);
  const uint64 Gen=AccountSessionGeneration;
  // Upsert uses the existing strict auth.uid()=user_id insert/update policies.
  OwnerRequest(TEXT("/rest/v1/coyote_profiles?on_conflict=user_id&select=display_name"),TEXT("POST"),AccountAccessToken,OwnerJson(Data.ToSharedRef()),
   [this,Gen](int32 Code,const FString& Body){
    if(Gen!=AccountSessionGeneration)return;
    if(Code>=200&&Code<300){
     AccountMessage(TEXT("Profile saved. Only you can update it."));
     AccountReadProfile(Gen);
    }else AccountMessage(TEXT("Profile update failed. Verify email confirmation and database permissions."));
   });
  return FReply::Handled();
 }
 FReply AccountOwnerNavigate(){
  if(!OwnerVerified||OwnerAccessToken.IsEmpty()){
   AccountMessage(TEXT("OWNER HUB is locked. A verified owner must be authorized in the cloud database."));
   return FReply::Handled();
  }
  SetPage(10);return FReply::Handled();
 }
 TSharedRef<SWidget> AccountPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("MY COYOTE X ACCOUNT"),TEXT("Free accounts for all users. Owner rights are validated separately on the server. No tokens are stored on disk."))];
  auto PanelLogin=SNew(SVerticalBox);
  PanelLogin->AddSlot().AutoHeight()[Label(TEXT("ACCOUNT ACCESS  /  SIGN UP OR SIGN IN"))];
  PanelLogin->AddSlot().AutoHeight().Padding(0,9,0,7)
   [SAssignNew(AccountRole,STextBlock).Text(FText::FromString(TEXT("GUEST  /  NOT SIGNED IN"))).Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"),21)).ColorAndOpacity(FLinearColor(.26f,.83f,1.f,1.f))];
  PanelLogin->AddSlot().AutoHeight().Padding(0,0,0,8)
   [SAssignNew(AccountEmail,SEditableTextBox).HintText(FText::FromString(TEXT("Email address")))];
  PanelLogin->AddSlot().AutoHeight().Padding(0,0,0,11)
   [SAssignNew(AccountPassword,SEditableTextBox).IsPassword(true).HintText(FText::FromString(TEXT("Password (8+ characters)")))];
  auto Buttons=SNew(SHorizontalBox);
  Buttons->AddSlot().AutoWidth().Padding(0,0,9,0)[Action(TEXT("LOGIN"),FOnClicked::CreateRaw(this,&FCoyoteX::AccountLogin))];
  Buttons->AddSlot().AutoWidth().Padding(0,0,9,0)[Ghost(TEXT("CREATE FREE ACCOUNT"),FOnClicked::CreateRaw(this,&FCoyoteX::AccountSignup))];
  Buttons->AddSlot().AutoWidth()[Ghost(TEXT("LOG OUT"),FOnClicked::CreateRaw(this,&FCoyoteX::AccountLogout))];
  PanelLogin->AddSlot().AutoHeight()[Buttons];
  PanelLogin->AddSlot().AutoHeight().Padding(0,13,0,0)
   [SAssignNew(AccountStatus,STextBlock).Text(FText::FromString(TEXT("Create a USER account or log in. Email verification may be required."))).AutoWrapText(true).ColorAndOpacity(Muted())];
  V->AddSlot().AutoHeight()[Panel(PanelLogin)];
  auto Profile=SNew(SVerticalBox);
  Profile->AddSlot().AutoHeight()[Label(TEXT("PROFILE  /  PERSONAL SETTINGS"))];
  Profile->AddSlot().AutoHeight().Padding(0,11,0,8)[SAssignNew(AccountDisplay,SEditableTextBox).HintText(FText::FromString(TEXT("Display name (1–64 characters)")))];
  Profile->AddSlot().AutoHeight().Padding(0,0,0,9)[SAssignNew(AccountProfileStatus,STextBlock)
   .Text(FText::FromString(TEXT("Sign in to load your private profile."))).AutoWrapText(true).ColorAndOpacity(Muted())];
  Profile->AddSlot().AutoHeight()[Ghost(TEXT("SAVE MY PROFILE"),FOnClicked::CreateRaw(this,&FCoyoteX::AccountSaveDisplay))];
  V->AddSlot().AutoHeight().Padding(0,16,0,0)[Panel(Profile)];
  auto Owner=SNew(SVerticalBox);
  Owner->AddSlot().AutoHeight()[Label(TEXT("BUSINESS OWNER  /  RESTRICTED"))];
  Owner->AddSlot().AutoHeight().Padding(0,9,0,12)[Text(TEXT("A signed-in user is not automatically an owner. OWNER HQ is unlocked only after the server confirms membership in cx_web_owners."),13,false,Muted())];
  Owner->AddSlot().AutoHeight()[Action(TEXT("OPEN MY OWNER HUB"),FOnClicked::CreateRaw(this,&FCoyoteX::AccountOwnerNavigate))];
  V->AddSlot().AutoHeight().Padding(0,16,0,0)[Panel(Owner)];
  V->AddSlot().AutoHeight().Padding(0,14,0,0)[Text(TEXT("For your privacy, login ends when COYOTE X closes. Passwords and access tokens are never written into a launcher config file."),13,false,Muted())];
  return V;
 }

 TSharedRef<SWidget> OwnerPage(){
  auto V=SNew(SVerticalBox);
  V->AddSlot().AutoHeight()[PageHeader(TEXT("OWNER HQ  /  BUSINESS CONTROL"),TEXT("Private native controls for website, releases, donations, partner links and finance reports. Payments stay with approved providers."))];
  auto Auth=SNew(SVerticalBox);
  Auth->AddSlot().AutoHeight()[Label(TEXT("PRIVATE COYOTE-X-CLOUD AUTHENTICATION"))];
  Auth->AddSlot().AutoHeight().Padding(0,9,0,9)[Text(TEXT("Only an existing Supabase Auth user explicitly listed in cx_web_owners can manage this portal. No user can self-promote to owner."),12,false,Muted())];
  auto Login=SNew(SHorizontalBox);
  Login->AddSlot().FillWidth(1).Padding(0,0,8,0)[SAssignNew(OwnerEmail,SEditableTextBox).HintText(FText::FromString(TEXT("Owner email")))];
  Login->AddSlot().FillWidth(1).Padding(0,0,8,0)[SAssignNew(OwnerPassword,SEditableTextBox).IsPassword(true).HintText(FText::FromString(TEXT("Password (not saved)")))];
  Login->AddSlot().AutoWidth().Padding(0,0,8,0)[Action(TEXT("OWNER LOGIN"),FOnClicked::CreateRaw(this,&FCoyoteX::OwnerLogin))];
  Login->AddSlot().AutoWidth()[Ghost(TEXT("LOG OUT"),FOnClicked::CreateRaw(this,&FCoyoteX::OwnerLogout))];
  Auth->AddSlot().AutoHeight()[Login];
  Auth->AddSlot().AutoHeight().Padding(0,12,0,0)[SAssignNew(OwnerMessage,STextBlock).AutoWrapText(true).Text(FText::FromString(TEXT("Not signed in. Cloud controls locked; private token is never stored."))).ColorAndOpacity(FLinearColor(.25f,.82f,1.f,1.f))];
  V->AddSlot().AutoHeight()[Panel(Auth)];

  auto LinkSettings=SNew(SVerticalBox);
  LinkSettings->AddSlot().AutoHeight()[Label(TEXT("WEBSITE CONFIGURATION / LIVE DATABASE"))];
  LinkSettings->AddSlot().AutoHeight().Padding(0,10)[Text(TEXT("DONATION URL: verified Ko-fi or PayPal page"),12,true,Muted())];
  LinkSettings->AddSlot().AutoHeight()[SAssignNew(OwnerDonation,SEditableTextBox).HintText(FText::FromString(TEXT("https://ko-fi.com/youraccount")))];
  LinkSettings->AddSlot().AutoHeight().Padding(0,9,0,12)[SAssignNew(OwnerDonationOn,SCheckBox)[Text(TEXT("Enable donation link"),12)]];
  LinkSettings->AddSlot().AutoHeight().Padding(0,0,0,7)[Text(TEXT("PUBLIC WINDOWS RELEASE: only SHA-256-tested GitHub release assets"),12,true,Muted())];
  LinkSettings->AddSlot().AutoHeight().Padding(0,0,0,7)[SAssignNew(OwnerRelease,SEditableTextBox).HintText(FText::FromString(TEXT("https://github.com/.../releases/download/...")))];
  auto ReleaseFields=SNew(SHorizontalBox);
  ReleaseFields->AddSlot().FillWidth(3).Padding(0,0,8,0)[SAssignNew(OwnerSha,SEditableTextBox).HintText(FText::FromString(TEXT("SHA-256 (64 hex)")))];
  ReleaseFields->AddSlot().FillWidth(1)[SAssignNew(OwnerVersion,SEditableTextBox).HintText(FText::FromString(TEXT("Version e.g. 9.0")))];
  LinkSettings->AddSlot().AutoHeight()[ReleaseFields];
  LinkSettings->AddSlot().AutoHeight().Padding(0,9,0,12)[SAssignNew(OwnerReleaseOn,SCheckBox)[Text(TEXT("Publish verified Windows installer"),12)]];
  LinkSettings->AddSlot().AutoHeight().Padding(0,0,0,7)[Text(TEXT("APPROVED AFFILIATE LINKS / NO AUTHORIZED PARTNER YET"),12,true,Muted())];
  LinkSettings->AddSlot().AutoHeight().Padding(0,0,0,7)[SAssignNew(OwnerFan,SEditableTextBox).HintText(FText::FromString(TEXT("Fanatical / approved Awin HTTPS link")))];
  LinkSettings->AddSlot().AutoHeight()[SAssignNew(OwnerGmg,SEditableTextBox).HintText(FText::FromString(TEXT("Approved Green Man Gaming URL")))];
  LinkSettings->AddSlot().AutoHeight().Padding(0,9,0,12)[SAssignNew(OwnerAffiliateOn,SCheckBox)[Text(TEXT("Enable partner links after approval"),12)]];
  auto Btn=SNew(SHorizontalBox);
  Btn->AddSlot().AutoWidth().Padding(0,0,9,0)[Action(TEXT("SAVE WEBSITE / DONATIONS / LINKS"),FOnClicked::CreateRaw(this,&FCoyoteX::OwnerSave))];
  Btn->AddSlot().AutoWidth()[Ghost(TEXT("REFRESH FROM CLOUD"),FOnClicked::CreateRaw(this,&FCoyoteX::OwnerReload))];
  LinkSettings->AddSlot().AutoHeight()[Btn];
  V->AddSlot().AutoHeight().Padding(0,16,0,0)[Panel(LinkSettings)];

  auto Finance=SNew(SVerticalBox);
  Finance->AddSlot().AutoHeight()[Label(TEXT("OWNER FINANCE REPORTS / NOT A WALLET"))];
  Finance->AddSlot().AutoHeight().Padding(0,9,0,12)[Text(TEXT("Manual data cannot verify a sale, donation or payout. Partner and payment-provider confirmations need official webhook/API integrations."),13,false,Muted())];
  Finance->AddSlot().AutoHeight()[SAssignNew(OwnerLedgerView,STextBlock).AutoWrapText(true).Text(FText::FromString(TEXT("Sign in as the owner to load financial reports."))).ColorAndOpacity(Ink())];
  auto LedgerInputs=SNew(SHorizontalBox);
  LedgerInputs->AddSlot().FillWidth(2).Padding(0,0,8,0)[SAssignNew(OwnerPartner,SEditableTextBox).HintText(FText::FromString(TEXT("Partner e.g. Fanatical")))];
  LedgerInputs->AddSlot().FillWidth(1).Padding(0,0,8,0)[SAssignNew(OwnerAmount,SEditableTextBox).HintText(FText::FromString(TEXT("Amount")))];
  LedgerInputs->AddSlot().FillWidth(1).Padding(0,0,8,0)[SAssignNew(OwnerCurrency,SEditableTextBox).Text(FText::FromString(TEXT("EUR")))];
  LedgerInputs->AddSlot().FillWidth(2)[SAssignNew(OwnerEvent,SEditableTextBox).Text(FText::FromString(TEXT("affiliate_import")))];
  Finance->AddSlot().AutoHeight().Padding(0,13,0,9)[LedgerInputs];
  Finance->AddSlot().AutoHeight().Padding(0,0,0,9)[SAssignNew(OwnerReference,SEditableTextBox).HintText(FText::FromString(TEXT("External reference (optional)")))];
  Finance->AddSlot().AutoHeight()[Ghost(TEXT("IMPORT UNVERIFIED FINANCE REPORT"),FOnClicked::CreateRaw(this,&FCoyoteX::OwnerAddReport))];
  V->AddSlot().AutoHeight().Padding(0,16,0,0)[Panel(Finance)];
  V->AddSlot().AutoHeight().Padding(0,12,0,16)[Text(TEXT("FIRST SETUP: Create your own Supabase Auth account, then authorize its UUID once in cx_web_owners through Supabase Dashboard. No owner access is assigned automatically."),13,false,Muted())];
  return V;
 }

 TSharedRef<SWidget> BuildDashboard(){
  CinematicButton=FButtonStyle().SetNormal(FSlateRoundedBoxBrush(FLinearColor(.43f,.20f,.74f,1.f),10.f))
   .SetHovered(FSlateRoundedBoxBrush(FLinearColor(.60f,.33f,.94f,1.f),10.f))
   .SetPressed(FSlateRoundedBoxBrush(FLinearColor(.29f,.14f,.52f,1.f),10.f));
  QuietButton=FButtonStyle().SetNormal(FSlateRoundedBoxBrush(FLinearColor(.12f,.13f,.16f,1.f),10.f))
   .SetHovered(FSlateRoundedBoxBrush(FLinearColor(.21f,.18f,.28f,1.f),10.f))
   .SetPressed(FSlateRoundedBoxBrush(FLinearColor(.16f,.15f,.20f,1.f),10.f));
  NavButton=FButtonStyle().SetNormal(FSlateRoundedBoxBrush(FLinearColor(0,0,0,0),10.f))
   .SetHovered(FSlateRoundedBoxBrush(FLinearColor(.24f,.17f,.32f,.45f),10.f))
   .SetPressed(FSlateRoundedBoxBrush(FLinearColor(.17f,.09f,.29f,.5f),10.f));
  const FString Version=ReadInstalledVersion();
  const TCHAR* Tabs[]={TEXT("HOME"),TEXT("GAME LIBRARY"),TEXT("ENGINE HUB"),TEXT("PERFORMANCE"),TEXT("DOWNLOADS"),TEXT("UPDATES"),TEXT("SETTINGS"),TEXT("GTA 6 LAB"),TEXT("DIAGNOSTICS"),TEXT("STORE"),TEXT("OWNER HUB"),TEXT("ACCOUNT")};
 const int32 Order[]={0,1,9,2,7,8,11,10,3,4,5,6};
  auto Nav=SNew(SVerticalBox);
  Nav->AddSlot().AutoHeight().Padding(0,0,0,35)[Brand()];
  Nav->AddSlot().AutoHeight().Padding(5,0,0,10)[Label(TEXT("WORKSPACE"))];
  auto NavLinks=SNew(SVerticalBox);
  for(int32 J=0;J<UE_ARRAY_COUNT(Order);++J){const int32 I=Order[J];
   NavLinks->AddSlot().AutoHeight().Padding(0,2)
    [SNew(SBox).Visibility_Lambda([this,I](){return I==10&&!OwnerVerified?EVisibility::Collapsed:EVisibility::Visible;})[NavItem(Tabs[I],I)]];
  }
  Nav->AddSlot().FillHeight(1)[SNew(SScrollBox)+SScrollBox::Slot()[NavLinks]];
  Nav->AddSlot().AutoHeight().Padding(5,0,0,5)[Text(TEXT("●  LOCAL CORE ONLINE"),11,true,FLinearColor(.24f,.82f,1.f,1.f))];
 Nav->AddSlot().AutoHeight().Padding(5,0,0,8)[SAssignNew(Phase,STextBlock).Text(FText::FromString(TEXT("READY"))).Font(FCoreStyle::GetDefaultFontStyle("Bold",12)).ColorAndOpacity(FLinearColor(.45f,.9f,.73f,1.f))];
  Nav->AddSlot().AutoHeight().Padding(5,0,0,1)[Text(TEXT("LOCAL MODE / WINDOWS"),11,false,Muted())];
  auto Switch=SNew(SWidgetSwitcher);
  Switch->AddSlot(INDEX_NONE)[DashboardPage(Version)];
  Switch->AddSlot(INDEX_NONE)[LibraryPage()];
  Switch->AddSlot(INDEX_NONE)[EnginesPage()];
  Switch->AddSlot(INDEX_NONE)[PerformancePage()];
  Switch->AddSlot(INDEX_NONE)[DownloadsPage()];
  Switch->AddSlot(INDEX_NONE)[UpdatesPage()];
  Switch->AddSlot(INDEX_NONE)[SettingsPage()];
  Switch->AddSlot(INDEX_NONE)[Gta6LabPage()];
  Switch->AddSlot(INDEX_NONE)[DiagnosticPage()];
  Switch->AddSlot(INDEX_NONE)[StorePage()];
  Switch->AddSlot(INDEX_NONE)[OwnerPage()];
  Switch->AddSlot(INDEX_NONE)[AccountPage()];
  Switch->SetActiveWidgetIndex(0);
  Pages=Switch;
  auto Bar=SNew(SHorizontalBox);
  Bar->AddSlot().AutoWidth().VAlign(VAlign_Center)[Heading(TEXT("COYOTE X   /   NEON"),16)];
  Bar->AddSlot().FillWidth(1).VAlign(VAlign_Center).Padding(17,0)[Text(TEXT("/   GAMING COMMAND CENTER"),12,true,Muted())];
  Bar->AddSlot().AutoWidth().Padding(0,0,14,0).VAlign(VAlign_Center)
   [SNew(STextBlock).Text_Lambda([this](){return FText::FromString(OwnerVerified?TEXT("OWNER"):AccountAccessToken.IsEmpty()?TEXT("GUEST"):TEXT("USER"));})
    .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"),11)).ColorAndOpacity(Purple())];
  Bar->AddSlot().AutoWidth().Padding(0,0,14,0).VAlign(VAlign_Center)[Text(TEXT("●  LOCAL"),11,true,FLinearColor(.24f,.82f,1.f,1.f))];
 Bar->AddSlot().AutoWidth().VAlign(VAlign_Center)[Text(FString(TEXT("CORE  "))+Version,12,true,Purple())];
  auto Main=SNew(SVerticalBox);
  Main->AddSlot().AutoHeight()[SNew(SBorder).BorderImage(&TopBrush).Padding(FMargin(26,18))[Bar]];
  Main->AddSlot().FillHeight(1).Padding(FMargin(25,20,25,0))
   [SNew(SScrollBox)+SScrollBox::Slot()[Switch]];
  Main->AddSlot().AutoHeight().Padding(FMargin(25,8,25,6))
   [SNew(SProgressBar).Percent_Lambda([this]()->TOptional<float>{return (Busy||OnlineBusy)?TOptional<float>():TOptional<float>(0.f);})];
  Main->AddSlot().AutoHeight().Padding(FMargin(25,0,25,13))
   [SAssignNew(Status,STextBlock).AutoWrapText(true).Text(FText::FromString(TEXT("Ready. No game compatibility verified."))).Font(FCoreStyle::GetDefaultFontStyle("Regular",12)).ColorAndOpacity(Muted())];
  return SAssignNew(Root,SBorder).BorderImage(&BackBrush).Padding(0)
   [SNew(SHorizontalBox)
    +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(235)[SNew(SBorder).BorderImage(&SidebarBrush).Padding(FMargin(17,22,13,19))[Nav]]]
    +SHorizontalBox::Slot().FillWidth(1)[Main]];
 }

};
IMPLEMENT_PRIMARY_GAME_MODULE(FCoyoteX,CoyoteX,"CoyoteX");
