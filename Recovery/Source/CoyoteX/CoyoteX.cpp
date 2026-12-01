#include "SWebBrowser.h"
#include "HAL/PlatformMemory.h"
#include "Styling/SlateTypes.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Widgets/Images/SImage.h"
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

class FCoyoteX : public IModuleInterface {
 TSharedPtr<SEditableTextBox> EnginePath, GamePath, XeniaPath, RpcsPath;
 FString PickExe(){ 
#if PLATFORM_WINDOWS
 WCHAR Buffer[32768]={}; OPENFILENAMEW D={}; D.lStructSize=sizeof(D); D.lpstrFilter=L"Executable (*.exe)\0*.exe\0\0"; D.lpstrFile=Buffer; D.nMaxFile=UE_ARRAY_COUNT(Buffer); D.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR; if(::GetOpenFileNameW(&D))return FString(Buffer);
#endif
 return FString();}
 FReply SelectExe(TSharedPtr<SEditableTextBox> Field){FString P=PickExe();if(!P.IsEmpty())Field->SetText(FText::FromString(P));return FReply::Handled();}
 FReply OpenEngine(TSharedPtr<SEditableTextBox> Field){FString P=Field->GetText().ToString();if(!FPaths::FileExists(P)||!FPaths::GetExtension(P).Equals(TEXT("exe"),ESearchCase::IgnoreCase)){Say(TEXT("Select a trusted emulator executable first."));return FReply::Handled();}auto H=FPlatformProcess::CreateProc(*P,TEXT(""),true,false,false,nullptr,0,*FPaths::GetPath(P),nullptr,nullptr,nullptr);if(H.IsValid()){FPlatformProcess::CloseProc(H);Say(TEXT("Emulator process started."));}else Say(TEXT("Could not start emulator."));return FReply::Handled();}
 FReply OpenSite(const TCHAR* URL){FPlatformProcess::LaunchURL(URL,nullptr,nullptr);return FReply::Handled();}

 TSharedPtr<STextBlock> Status;
 TSharedPtr<SEditableTextBox> UpdatePath;

 FString OnlineURL, OnlineName;
 FReply Shortcut(){FString R=InstalledRoot();if(R.IsEmpty())return FReply::Handled();
 FString E=R/TEXT("CoyoteX.exe");E.ReplaceInline(TEXT("'"),TEXT("''"));R.ReplaceInline(TEXT("'"),TEXT("''"));
 FString A=FString::Printf(TEXT("-NoProfile -NonInteractive -Command \"$s=New-Object -ComObject WScript.Shell; $l=$s.CreateShortcut([IO.Path]::Combine([Environment]::GetFolderPath('Desktop'),'COYOTE X Cinematic.lnk')); $l.TargetPath='%s'; $l.WorkingDirectory='%s'; $l.Save()\""),*E,*R);
 auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*A,true,true,true,nullptr,0,nullptr,nullptr,nullptr,nullptr);if(H.IsValid())FPlatformProcess::CloseProc(H);return FReply::Handled();}

 bool OnlineBusy=false;
 FReply BuildAndInstall(){
 if(Busy||OnlineBusy)return FReply::Handled();
 FString R=InstalledRoot();
 
 // Resolve redirected Desktop through PowerShell in the worker.
 if(R.IsEmpty()){Say(TEXT("Installed root not found."));return FReply::Handled();}
 FString Safe=R;Safe.ReplaceInline(TEXT("'"),TEXT("''"));
 FString Script=FString::Printf(TEXT("$ErrorActionPreference='Stop'\n$root='%s'\n$desktop=[Environment]::GetFolderPath('Desktop')\n$builder=Join-Path $desktop 'updater/Build-Update.ps1'\n$log=Join-Path $env:LOCALAPPDATA 'CoyoteX-background-update.log'\ntry {\nif (!(Test-Path -LiteralPath $builder)) { throw 'Builder not found' }\n$v=[version](Get-Content -LiteralPath (Join-Path $root 'CoyoteVersion.txt') -Raw).Trim()\n$next=[version]::new($v.Major,$v.Minor,($v.Build+1))\n$zip=Join-Path $desktop ('COYOTE-X-UPDATE-'+$next+'.zip')\n$started=[DateTime]::UtcNow\n& powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $builder *> $log\nif ($LASTEXITCODE -ne 0) { throw 'Builder failed' }\nif (!(Test-Path -LiteralPath $zip) -or (Get-Item -LiteralPath $zip).LastWriteTimeUtc -lt $started) { throw 'Fresh ZIP not found' }\n} catch { $_ | Out-File -Append $log; exit 1 }\nexit 0\n"),*Safe);
 FString Temp=FPaths::CreateTempFilename(FPlatformProcess::UserTempDir(),TEXT("CoyoteBuild"),TEXT(".ps1"));
 if(!FFileHelper::SaveStringToFile(Script,*Temp)){Say(TEXT("Cannot stage background builder."));return FReply::Handled();}
 OnlineBusy=true;Say(TEXT("Building signed update in background. See LOCALAPPDATA/CoyoteX-background-update.log."));
 Async(EAsyncExecution::ThreadPool,[this,Temp,R](){
 FString Args=FString::Printf(TEXT("-NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"%s\""),*Temp);
 auto H=FPlatformProcess::CreateProc(TEXT("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),*Args,true,true,true,nullptr,0,nullptr,nullptr,nullptr,nullptr);
 int32 Code=-1;if(H.IsValid()){FPlatformProcess::WaitForProc(H);FPlatformProcess::GetProcReturnCode(H,&Code);FPlatformProcess::CloseProc(H);}
 IFileManager::Get().Delete(*Temp);
 AsyncTask(ENamedThreads::GameThread,[this,Code,R](){OnlineBusy=false;if(Code!=0){Say(TEXT("Build failed. See LOCALAPPDATA/CoyoteX-background-update.log."));return;}
 FString V;FFileHelper::LoadFileToString(V,*(R/TEXT("CoyoteVersion.txt")));V.TrimStartAndEndInline();TArray<FString> Parts;V.ParseIntoArray(Parts,TEXT("."));if(Parts.Num()!=3){Say(TEXT("Invalid installed version."));return;}
 FString N=FString::Printf(TEXT("COYOTE-X-UPDATE-%s.%s.%d.zip"),*Parts[0],*Parts[1],FCString::Atoi(*Parts[2])+1);
 FString Z=FPaths::Combine(FString(FPlatformProcess::UserDir()),TEXT("Desktop"),N);
 if(!FPaths::FileExists(Z)){Say(TEXT("Build complete; select signed ZIP manually (Desktop path differs)."));return;}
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
 void RefreshCards(){if(!GameCards)return;GameCards->ClearChildren();for(const auto& Item:Library){FString P=*Item;GameCards->AddSlot().AutoHeight().Padding(0,4)[Panel(SNew(SHorizontalBox)+SHorizontalBox::Slot().FillWidth(1)[SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[Heading(*FPaths::GetBaseFilename(P),18)]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(FPaths::GetCleanFilename(P)))]]+SHorizontalBox::Slot().AutoWidth()[Action(TEXT("SELECT"),FOnClicked::CreateLambda([this,P](){GamePath->SetText(FText::FromString(P));return FReply::Handled();}))])];}}

 TArray<TSharedPtr<FString>> Library;
 TSharedPtr<SComboBox<TSharedPtr<FString>>> LibraryBox;
 void Remember(const FString& P){for(auto& Item:Library) if(*Item==P)return; Library.Add(MakeShared<FString>(P)); TArray<FString> Rows; for(auto& Item:Library) Rows.Add(*Item); FFileHelper::SaveStringArrayToFile(Rows,*(FPaths::ProjectSavedDir()/TEXT("CoyoteLibrary.txt"))); if(LibraryBox) LibraryBox->RefreshOptions(); RefreshCards();}
 void LoadLibrary(){TArray<FString> Rows; FFileHelper::LoadFileToStringArray(Rows,*(FPaths::ProjectSavedDir()/TEXT("CoyoteLibrary.txt"))); for(auto& P:Rows) if(FPaths::FileExists(P)) Library.Add(MakeShared<FString>(P));}
 FTSTicker::FDelegateHandle Tick;
 bool Busy=false;
 TSharedPtr<STextBlock> Phase;

 FReply Scan(){if(Busy)return FReply::Handled(); FString Dir=GamePath->GetText().ToString(); if(!FPaths::DirectoryExists(Dir)) Dir=TEXT("D:/Games"); if(!FPaths::DirectoryExists(Dir)){Say(TEXT("Enter a game folder in the title field."));return FReply::Handled();} SetBusy(true); Say(TEXT("Scanning file headers - no execution...")); Async(EAsyncExecution::ThreadPool,[this,Dir](){TArray<FString> Files; IFileManager::Get().FindFilesRecursive(Files,*Dir,TEXT("*"),true,false); TArray<FString> Rows; int32 PE=0, DLL=0, Manifests=0; for(const FString& P:Files){FString Name=FPaths::GetCleanFilename(P); if(Name.Equals(TEXT("appxmanifest.xml"),ESearchCase::IgnoreCase)||Name.Equals(TEXT("MicrosoftGame.Config"),ESearchCase::IgnoreCase)){++Manifests; Rows.Add(TEXT("MANIFEST: ")+P);} TUniquePtr<FArchive> A(IFileManager::Get().CreateFileReader(*P)); if(!A||A->TotalSize()<64)continue; uint16 M=0; *A<<M; if(M!=0x5a4d)continue; A->Seek(60); uint32 Offset=0; *A<<Offset; if(Offset<64||int64(Offset)+24>A->TotalSize())continue; A->Seek(Offset); uint32 Sig=0; uint16 Machine=0; *A<<Sig; *A<<Machine; if(Sig!=0x4550)continue; A->Seek(int64(Offset)+22); uint16 Flags=0; *A<<Flags; if(Flags&0x2000){++DLL;continue;} ++PE; Rows.Add(FString::Printf(TEXT("PE candidate machine=%04x: %s"),Machine,*P));} FString Summary=FString::Printf(TEXT("Scanned %d files | %d executable PE candidates | %d DLLs | %d manifests. No code executed."),Files.Num(),PE,DLL,Manifests); Rows.Insert(Summary,0); FString Report=FPaths::ProjectSavedDir()/TEXT("CoyoteScan.txt"); FFileHelper::SaveStringArrayToFile(Rows,*Report); AsyncTask(ENamedThreads::GameThread,[this,Summary,Report](){SetBusy(false);Say(Summary+TEXT("\n")+Report);});});return FReply::Handled();}
 FReply Browse(){FString P=GamePath->GetText().ToString(); P.TrimStartAndEndInline(); if(FPaths::FileExists(P)&&FPaths::GetExtension(P).Equals(TEXT("exe"),ESearchCase::IgnoreCase)){Remember(P);Say(TEXT("Saved to library."));}else Say(TEXT("Paste the full path to a trusted Xbox EXE first."));return FReply::Handled();}
 void SetBusy(bool B){Busy=B; if(Phase) Phase->SetText(FText::FromString(B?TEXT("ENGINE SESSION ACTIVE"):TEXT("READY"))); if(auto* V=IConsoleManager::Get().FindConsoleVariable(TEXT("t.MaxFPS"))) V->Set(B?15.f:60.f,ECVF_SetByCode);}

 FString Base() const {return FPaths::ConvertRelativePathToFull(FPaths::ProjectDir());}
 void Say(const FString& S){if(Status) Status->SetText(FText::FromString(S));}
 FReply Full(){if(GEngine && GEngine->GetGameUserSettings()){auto* U=GEngine->GetGameUserSettings(); U->SetFullscreenMode(U->GetFullscreenMode()==EWindowMode::WindowedFullscreen?EWindowMode::Windowed:EWindowMode::WindowedFullscreen); U->ApplySettings(false);}return FReply::Handled();}
 FReply Cloud(){auto R=FHttpModule::Get().CreateRequest(); R->SetURL(TEXT("https://zxrokgzdgydeimmouiwn.supabase.co/functions/v1/update-manifest")); R->SetVerb(TEXT("GET")); R->OnProcessRequestComplete().BindLambda([this](FHttpRequestPtr,FHttpResponsePtr P,bool Ok){Say(Ok&&P.IsValid()&&P->GetResponseCode()==200?TEXT("Cloud reachable. Updates not installed by this build."):TEXT("Cloud unavailable."));});R->ProcessRequest();return FReply::Handled();}
 FReply Run(bool Probe,bool Execute){if(Busy)return FReply::Handled(); FString E=EnginePath->GetText().ToString(), G=Probe?Base()/TEXT("Probe/CoyoteProbe.exe"):GamePath->GetText().ToString(); FPaths::NormalizeFilename(E);FPaths::NormalizeFilename(G); if(!FPaths::FileExists(E)||!FPaths::FileExists(G)||E.Contains(TEXT("\""))||G.Contains(TEXT("\""))){Say(TEXT("Select valid engine and title files."));return FReply::Handled();} SetBusy(true);Say(TEXT("Checking Xbox imports...")); FString Report=FPaths::ProjectSavedDir()/TEXT("CoyoteReports")/FDateTime::UtcNow().ToString(); IFileManager::Get().MakeDirectory(*Report,true);
 Async(EAsyncExecution::ThreadPool,[this,E,G,Report,Probe,Execute](){auto Invoke=[&](bool Exec,FString& Out){void* Read=nullptr;void* Write=nullptr; if(!FPlatformProcess::CreatePipe(Read,Write))return -1; FString Args=TEXT("run --console series-s --unimplemented trap ")+(Exec?FString(TEXT("--execute ")):FString())+TEXT("\"")+G+TEXT("\""); auto H=FPlatformProcess::CreateProc(*E,*Args,false,true,true,nullptr,0,*FPaths::GetPath(E),Write,nullptr,nullptr); int32 Code=-1; if(H.IsValid()){double Start=FPlatformTime::Seconds();while(FPlatformProcess::IsProcRunning(H)&&FPlatformTime::Seconds()-Start<60){{ FString Chunk=FPlatformProcess::ReadPipe(Read); if(Out.Len()<2000000) Out+=Chunk.Left(2000000-Out.Len()); }FPlatformProcess::Sleep(.05f);}if(FPlatformProcess::IsProcRunning(H)){Out+=TEXT("\nCOYOTE_TIMEOUT\n"); FPlatformProcess::TerminateProc(H,true);FPlatformProcess::WaitForProc(H);}else FPlatformProcess::GetProcReturnCode(H,&Code);{ FString Chunk=FPlatformProcess::ReadPipe(Read); if(Out.Len()<2000000) Out+=Chunk.Left(2000000-Out.Len()); }FPlatformProcess::CloseProc(H);}FPlatformProcess::ClosePipe(Read,Write);return Code;}; FString Bind,Output; int32 B=Invoke(false,Bind); FFileHelper::SaveStringToFile(Bind,*(Report/TEXT("bind.txt"))); TArray<FString> Lines;Bind.ParseIntoArrayLines(Lines);bool Ready=B==0&&Lines.Contains(TEXT("COYOTE_BIND missing_total=0"))&&Bind.Contains(TEXT("not executing"))&&!Bind.Contains(TEXT("missing dlls"))&&!Bind.Contains(TEXT("COYOTE_TIMEOUT")); FString Result=Ready?TEXT("Bind passed; execution not requested."):TEXT("Bind failed; execution blocked.");if(Ready&&Execute){int32 C=Invoke(true,Output);FFileHelper::SaveStringToFile(Output,*(Report/TEXT("runtime.txt")));bool Pass=C==0&&Output.Contains(TEXT("COYOTE: entry reached"))&&Output.Contains(TEXT("COYOTE: runtime init PASS"))&&Output.Contains(TEXT("COYOTE: CPU PASS"));Result=Probe?(Pass?TEXT("Synthetic first boot PASS"):TEXT("Synthetic first boot NOT VERIFIED")):FString::Printf(TEXT("Session exit %d; inspect logs; compatibility unverified"),C);}AsyncTask(ENamedThreads::GameThread,[this,Result,Report](){SetBusy(false);Say(Result+TEXT("\n")+Report);});});return FReply::Handled();}
 virtual void StartupModule() override {Tick=FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([this](float){if(!GEngine||!GEngine->GameViewport)return true; if(Root)return false; if(auto* W=GEngine->GameViewport->GetWorld()){if(auto* PC=W->GetFirstPlayerController()){PC->bShowMouseCursor=true; FInputModeUIOnly Mode; Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock); PC->SetInputMode(Mode);}} if(auto* U=GEngine->GetGameUserSettings()){U->SetFullscreenMode(EWindowMode::Windowed);U->SetScreenResolution(FIntPoint(1280,800));U->ApplySettings(false);} LoadLibrary(); GEngine->GameViewport->AddViewportWidgetContent(BuildDashboard());if(!GIsEditor){Shortcut();}return false;}));}
 int32 Page=0;
 TSharedPtr<SWidgetSwitcher> Pages;
 TSharedRef<SWidget> WebHome(){
 return SNew(SWebBrowser).ShowControls(false).InitialURL(TEXT("about:blank")).ContentsToLoad(FString(UTF8_TO_TCHAR(R"CXHTML(<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>COYOTE X</title><style>
*{box-sizing:border-box}body{margin:0;background:#09070f;color:#eeeaf7;font:15px system-ui,sans-serif}button{font:inherit;color:inherit;cursor:pointer;border:0;border-radius:9px;background:#282035;padding:12px 18px}button:hover{background:#59338a}button:focus-visible{outline:2px solid #c69aff}aside{position:fixed;width:210px;inset:0 auto 0 0;background:#100c19;padding:24px;display:flex;flex-direction:column;gap:8px}aside button{text-align:left;background:transparent}aside button.active{background:#35204f;color:#d7b5ff}main{margin-left:210px;padding:28px;max-width:1600px}header{display:flex;justify-content:space-between;align-items:center;margin-bottom:24px}small{color:#a79ab9}h1{font-size:46px;letter-spacing:-2px;margin:0}h2{font-size:22px}h3{margin:0 0 12px}.hero{position:relative;overflow:hidden;min-height:270px;border:1px solid #493065;border-radius:20px;padding:36px;background:radial-gradient(ellipse at 85% 30%,#6333a3,transparent 55%),linear-gradient(125deg,#171023,#211139)}.hero svg{position:absolute;right:3%;top:0;height:100%;width:42%;opacity:.85;filter:drop-shadow(0 0 20px #a052ff);animation:glow 4s infinite alternate}.hero>div{position:relative;z-index:1;max-width:58%}.primary{background:#8544d8;font-weight:700}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:16px;margin-top:18px}.card{background:#15101f;border:1px solid #2d213d;border-radius:14px;padding:22px;min-height:120px}.card p{color:#b9accb}.brand{font-size:24px;font-weight:900;letter-spacing:1px;margin-bottom:22px}.brand b{color:#b57aff}.tag{font-size:11px;letter-spacing:3px;color:#c59aff}.bottom{margin-top:auto;color:#a99aba}section[hidden]{display:none}.track{height:6px;background:#2d223c;border-radius:9px;overflow:hidden}.track i{display:block;width:30%;height:100%;background:#a761ff;animation:move 2s infinite alternate}@keyframes move{to{transform:translateX(230%)}}@keyframes glow{to{filter:drop-shadow(0 0 32px #c18aff)}}@media(prefers-reduced-motion:reduce){*{animation:none!important}}@media(max-width:750px){aside{width:140px;padding:12px}main{margin-left:140px;padding:15px}h1{font-size:32px}}
</style><aside><div class="brand">COYOTE <b>X</b><br><span class="tag">CINEMATIC</span></div><nav id="nav"></nav><div class="bottom">COYOTE X</div></aside><main><header><strong id="heading">Dashboard</strong><small>COYOTE X / 5.8.5 design</small></header><section id="Dashboard"><div class="hero"><svg viewBox="0 0 300 300" aria-label="Original geometric coyote emblem"><path d="M35 18 112 76 150 64 188 76 265 18 247 139 270 177 207 224 150 284 93 224 30 177 53 139Z" fill="#171023" stroke="#d0a0ff" stroke-width="3"/><path d="m35 18 77 58-59 63Zm230 0-77 58 59 63ZM53 139l97 145-57-60-63-47Zm194 0-97 145 57-60 63-47Z" fill="#7139a9"/><path d="m65 143 64 18-36 15Zm170 0-64 18 36 15Z" fill="#e2bdff"/><path d="m126 216 24 12 24-12-24 30Z" fill="#d0a0ff"/></svg><div><span class="tag">YOUR GAMING UNIVERSE</span><h1>COYOTE X</h1><p>One library. Multiple engines. Total control.</p><button class="primary" data-page="Library">Open library</button></div></div><div class="grid"><div class="card"><h3>Installed version</h3><p>Open native dashboard for installed version</p></div><div class="card"><h3>Update engine</h3><button data-page="Updates">Update center</button></div><div class="card"><h3>Engine center</h3><button data-page="Engines">Manage engines</button></div></div></section><section id="Library" hidden><h2>Your collection</h2><div class="card">Your saved games will appear when the native bridge is connected.</div></section><section id="Engines" hidden><h2>Engine center</h2><div class="grid"><div class="card"><h3>Victory</h3>Xbox compatibility research</div><div class="card"><h3>Xenia</h3>Xbox 360</div><div class="card"><h3>RPCS3</h3>PlayStation 3</div></div></section><section id="Performance" hidden><h2>System monitoring</h2><div class="grid"><div class="card">CPU —</div><div class="card">GPU —</div><div class="card">RAM —</div></div></section><section id="Downloads" hidden><h2>Downloads</h2><div class="card">No connected download service.</div></section><section id="Updates" hidden><h2>Update management</h2><div class="card"><h3>Background build &amp; install</h3><p>Source → Compile → Package → Sign → Install → Restart</p><button disabled>Native connection required</button></div></section><section id="Settings" hidden><h2>Settings</h2><div class="card">Native settings connection required.</div></section></main><script>const pages=['Dashboard','Library','Engines','Performance','Downloads','Updates','Settings'];const nav=document.getElementById('nav');for(const p of pages){const b=document.createElement('button');b.textContent=p;b.dataset.page=p;b.style.width='100%';nav.append(b)}function show(p){for(const x of pages)document.getElementById(x).hidden=x!==p;document.getElementById('heading').textContent=p;for(const b of nav.children)b.classList.toggle('active',b.dataset.page===p)}document.addEventListener('click',e=>{const b=e.target.closest('[data-page]');if(b)show(b.dataset.page)});show('Dashboard');for(const b of nav.children){b.addEventListener('click',()=>{location.href='https://coyote.invalid/page/'+pages.indexOf(b.dataset.page)})}</script></html>)CXHTML"))).OnBeforeNavigation_Lambda([this](const FString& URL,const FWebNavigationRequest&){const FString Prefix=TEXT("https://coyote.invalid/page/");if(URL.StartsWith(Prefix)){int32 I=FCString::Atoi(*URL.Mid(Prefix.Len()));if(Pages.IsValid()&&I>=0&&I<7)Pages->SetActiveWidgetIndex(I);return true;}return URL!=TEXT("about:blank");});
 }

 TSharedRef<SWidget> Heading(const TCHAR* Name,int32 Size=28){return SNew(STextBlock).Text(FText::FromString(Name)).Font(FCoreStyle::GetDefaultFontStyle("Bold",Size)).ColorAndOpacity(FLinearColor(.78f,.52f,1.f,1.f));}
 FButtonStyle CinematicButton;
 FSlateRoundedBoxBrush LogoBrush{FLinearColor(.18f,.055f,.32f,1.f),12.f};
 TSharedRef<SWidget> Brand(){return SNew(SBorder).BorderImage(&LogoBrush).Padding(12)[SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Justification(ETextJustify::Center).Font(FCoreStyle::GetDefaultFontStyle("Bold",32)).ColorAndOpacity(FLinearColor(.82f,.57f,1.f,1.f)).Text(FText::FromString(TEXT("CX")))]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Justification(ETextJustify::Center).Text(FText::FromString(TEXT("COYOTE X")))]];}

 FSlateRoundedBoxBrush CardBrush{FLinearColor(.035f,.022f,.055f,1.f),12.f};
 FSlateRoundedBoxBrush BackBrush{FLinearColor(.009f,.006f,.016f,1.f),0.f};
 TSharedRef<SWidget> Action(const TCHAR* Name,FOnClicked Click){return SNew(SButton).ButtonStyle(&CinematicButton).ContentPadding(FMargin(16,10)).ButtonColorAndOpacity(FLinearColor::White).OnClicked(Click)[SNew(STextBlock).Text(FText::FromString(Name)).ColorAndOpacity(FLinearColor::White)];}
 TSharedRef<SWidget> Panel(TSharedRef<SWidget> Body){return SNew(SBorder).BorderImage(&CardBrush).BorderBackgroundColor(FLinearColor::White).Padding(24)[Body];}
 TSharedRef<SWidget> BuildDashboard(){
 CinematicButton=FButtonStyle().SetNormal(FSlateRoundedBoxBrush(FLinearColor(.13f,.065f,.23f,1.f),8.f)).SetHovered(FSlateRoundedBoxBrush(FLinearColor(.32f,.12f,.55f,1.f),8.f)).SetPressed(FSlateRoundedBoxBrush(FLinearColor(.20f,.07f,.35f,1.f),8.f));
 auto Nav=SNew(SVerticalBox);
 const TCHAR* Names[]={TEXT("HOME"),TEXT("LIBRARY"),TEXT("ENGINES"),TEXT("PERFORMANCE"),TEXT("DOWNLOADS"),TEXT("UPDATES"),TEXT("SETTINGS")};
 Nav->AddSlot().AutoHeight().Padding(0,0,0,8)[Brand()];
 Nav->AddSlot().AutoHeight().Padding(0,0,0,28)[SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[Heading(TEXT("COYOTE X"),26)]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("CINEMATIC EDITION"))).ColorAndOpacity(FLinearColor(.5f,.7f,.75f,1.f))]+SVerticalBox::Slot().AutoHeight().Padding(0,8)[SNew(SBox).HeightOverride(3)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor_Lambda([](){float A=.55f+.35f*FMath::Sin(float(FMath::Fmod(FPlatformTime::Seconds(),1000.0))*2.f);return FSlateColor(FLinearColor(A*.65f,.12f,A,1.f));})]]];
 for(int32 I=0;I<UE_ARRAY_COUNT(Names);++I){Nav->AddSlot().AutoHeight().Padding(0,4)[Action(Names[I],FOnClicked::CreateLambda([this,I](){Page=I;Pages->SetActiveWidgetIndex(I);return FReply::Handled();}))];}
 Nav->AddSlot().FillHeight(1)[SNew(SSpacer)];
 Nav->AddSlot().AutoHeight()[SAssignNew(Phase,STextBlock).Text(FText::FromString(TEXT("READY")))];
 auto Home=SNew(SVerticalBox);
 Home->AddSlot().AutoHeight().Padding(0,0,0,20)[Heading(TEXT("DASHBOARD"),30)];
 Home->AddSlot().AutoHeight()[SNew(SBox).HeightOverride(420)[WebHome()]];
 Home->AddSlot().AutoHeight().Padding(0,0,0,16)[Panel(SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[Heading(TEXT("COYOTE X  /  CINEMATIC"),38)]+SVerticalBox::Slot().AutoHeight().Padding(0,12)[SNew(STextBlock).Text(FText::FromString(TEXT("BUILD   /   OPTIMIZE   /   UPDATE   /   PLAY")))]+SVerticalBox::Slot().AutoHeight()[Action(TEXT("OPEN LIBRARY"),FOnClicked::CreateLambda([this](){Pages->SetActiveWidgetIndex(1);return FReply::Handled();}))])];
 Home->AddSlot().AutoHeight().Padding(0,8)[SNew(SHorizontalBox)+SHorizontalBox::Slot().FillWidth(1).Padding(0,0,8,0)[Panel(SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[Heading(TEXT("INSTALLED VERSION"),16)]+SVerticalBox::Slot().AutoHeight().Padding(0,8)[SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",28)).Text_Lambda([this](){FString V;FFileHelper::LoadFileToString(V,*(InstalledRoot()/TEXT("CoyoteVersion.txt")));V.TrimStartAndEndInline();return FText::FromString(V.IsEmpty()?FString(TEXT("Unknown")):V);})])]+SHorizontalBox::Slot().FillWidth(1)[Panel(SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[Heading(TEXT("UPDATE ENGINE"),16)]+SVerticalBox::Slot().AutoHeight().Padding(0,8)[Action(TEXT("BUILD & INSTALL"),FOnClicked::CreateRaw(this,&FCoyoteX::BuildAndInstall))])]];
 Home->AddSlot().AutoHeight().Padding(0,12)[Heading(TEXT("ENGINE INTEGRATIONS"),22)];
 Home->AddSlot().AutoHeight()[SNew(SHorizontalBox)+SHorizontalBox::Slot().FillWidth(1).Padding(0,0,6,0)[Panel(Action(TEXT("VICTORY"),FOnClicked::CreateLambda([this](){Pages->SetActiveWidgetIndex(2);return FReply::Handled();})))]+SHorizontalBox::Slot().FillWidth(1).Padding(6,0)[Panel(Action(TEXT("XENIA"),FOnClicked::CreateLambda([this](){Pages->SetActiveWidgetIndex(2);return FReply::Handled();})))]+SHorizontalBox::Slot().FillWidth(1).Padding(6,0,0,0)[Panel(Action(TEXT("RPCS3"),FOnClicked::CreateLambda([this](){Pages->SetActiveWidgetIndex(2);return FReply::Handled();})))]];
 Home->AddSlot().AutoHeight().Padding(0,12)[Action(TEXT("Check cloud connection"),FOnClicked::CreateRaw(this,&FCoyoteX::Cloud))];
 auto Lib=SNew(SVerticalBox);
 Lib->AddSlot().AutoHeight().Padding(0,0,0,20)[Heading(TEXT("GAME LIBRARY"))];
 Lib->AddSlot().AutoHeight()[SAssignNew(GamePath,SEditableTextBox).HintText(FText::FromString(TEXT("Trusted title EXE or folder")))];
 Lib->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Browse game EXE"),FOnClicked::CreateLambda([this](){return SelectExe(GamePath);}))];
 Lib->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Add trusted title"),FOnClicked::CreateRaw(this,&FCoyoteX::Browse))];
 Lib->AddSlot().AutoHeight()[SAssignNew(LibraryBox,SComboBox<TSharedPtr<FString>>).OptionsSource(&Library).OnGenerateWidget_Lambda([](TSharedPtr<FString> Item){return SNew(STextBlock).Text(FText::FromString(FPaths::GetBaseFilename(*Item)));}).OnSelectionChanged_Lambda([this](TSharedPtr<FString> Item,ESelectInfo::Type){if(Item)GamePath->SetText(FText::FromString(*Item));})[SNew(STextBlock).Text(FText::FromString(TEXT("Select saved game")))]];
 Lib->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Scan game folder"),FOnClicked::CreateRaw(this,&FCoyoteX::Scan))];
 Lib->AddSlot().AutoHeight()[Action(TEXT("Check imports"),FOnClicked::CreateLambda([this](){return Run(false,false);}))];
 Lib->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Run 60-second test"),FOnClicked::CreateLambda([this](){return Run(false,true);}))];
 Lib->AddSlot().AutoHeight().Padding(0,16)[Heading(TEXT("YOUR COLLECTION"),22)];
 Lib->AddSlot().AutoHeight()[SAssignNew(GameCards,SVerticalBox)];RefreshCards();
 auto Engines=SNew(SVerticalBox);
 Engines->AddSlot().AutoHeight().Padding(0,0,0,20)[Heading(TEXT("ENGINE CENTER"))];
 Engines->AddSlot().AutoHeight()[Heading(TEXT("Victory"),22)];
 Engines->AddSlot().AutoHeight().Padding(0,8)[SAssignNew(EnginePath,SEditableTextBox).Text(FText::FromString(Base()/TEXT("EngineSource/target/release/victory.exe")))];
 Engines->AddSlot().AutoHeight()[Action(TEXT("Synthetic first boot"),FOnClicked::CreateLambda([this](){return Run(true,true);}))];
 Engines->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Browse Victory EXE"),FOnClicked::CreateLambda([this](){return SelectExe(EnginePath);}))];
 Engines->AddSlot().AutoHeight().Padding(0,20,0,8)[Heading(TEXT("Xenia | Xbox 360"),22)];
 Engines->AddSlot().AutoHeight()[SAssignNew(XeniaPath,SEditableTextBox).HintText(FText::FromString(TEXT("Local Xenia executable")))];
 Engines->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Browse Xenia"),FOnClicked::CreateLambda([this](){return SelectExe(XeniaPath);}))];
 Engines->AddSlot().AutoHeight()[Action(TEXT("Open Xenia"),FOnClicked::CreateLambda([this](){return OpenEngine(XeniaPath);}))];
 Engines->AddSlot().AutoHeight().Padding(0,20,0,8)[Heading(TEXT("RPCS3 | PlayStation 3"),22)];
 Engines->AddSlot().AutoHeight()[SAssignNew(RpcsPath,SEditableTextBox).HintText(FText::FromString(TEXT("Local RPCS3 executable")))];
 Engines->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Browse RPCS3"),FOnClicked::CreateLambda([this](){return SelectExe(RpcsPath);}))];
 Engines->AddSlot().AutoHeight()[Action(TEXT("Open RPCS3"),FOnClicked::CreateLambda([this](){return OpenEngine(RpcsPath);}))];
 auto Perf=SNew(SVerticalBox);
 Perf->AddSlot().AutoHeight().Padding(0,0,0,20)[Heading(TEXT("PERFORMANCE"))];
 Perf->AddSlot().AutoHeight()[Panel(SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",24)).Text_Lambda([](){return FText::FromString(FString::Printf(TEXT("Launcher frame rate: %.1f FPS"),1.0/FMath::Max(FApp::GetDeltaTime(),0.0001)));}))];
 Perf->AddSlot().AutoHeight().Padding(0,12)[Panel(SNew(STextBlock).Text_Lambda([](){auto M=FPlatformMemory::GetStats();return FText::FromString(FString::Printf(TEXT("System RAM available: %.2f GB"),double(M.AvailablePhysical)/1073741824.0));}))];
 Perf->AddSlot().AutoHeight().Padding(0,12)[SNew(STextBlock).Text(FText::FromString(TEXT("Game FPS and GPU telemetry not connected.")))];
 auto Downloads=SNew(SVerticalBox);
 Downloads->AddSlot().AutoHeight().Padding(0,0,0,20)[Heading(TEXT("DOWNLOADS"))];
 Downloads->AddSlot().AutoHeight()[Action(TEXT("Xenia official downloads"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://xenia.jp/download/"));}))];
 Downloads->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("RPCS3 official downloads"),FOnClicked::CreateLambda([this](){return OpenSite(TEXT("https://rpcs3.net/download"));}))];
 Downloads->AddSlot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("Downloads open in your browser. Select installed executables in Engines.")))];
 auto Updates=SNew(SVerticalBox);
 auto Settings=SNew(SVerticalBox);
 Settings->AddSlot().AutoHeight().Padding(0,0,0,20)[Heading(TEXT("SETTINGS & UPDATES"))];
 Settings->AddSlot().AutoHeight()[Action(TEXT("Fullscreen / Windowed"),FOnClicked::CreateRaw(this,&FCoyoteX::Full))];
 Settings->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Create desktop shortcut"),FOnClicked::CreateRaw(this,&FCoyoteX::Shortcut))];
 Updates->AddSlot().AutoHeight().Padding(0,16)[Heading(TEXT("UPDATE MANAGEMENT"),28)];
 Updates->AddSlot().AutoHeight().Padding(0,8)[Panel(SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[Heading(TEXT("BACKGROUND UPDATE ENGINE"),20)]+SVerticalBox::Slot().AutoHeight().Padding(0,8)[SNew(STextBlock).AutoWrapText(true).Text(FText::FromString(TEXT("Source  >  Compile  >  Package  >  Sign  >  Install")))]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text_Lambda([this](){return FText::FromString(OnlineBusy?TEXT("Background operation active"):TEXT("Ready for update"));})])];
 Updates->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("BUILD & INSTALL IN BACKGROUND"),FOnClicked::CreateRaw(this,&FCoyoteX::BuildAndInstall))];
 Updates->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("CHECK FOR UPDATES"),FOnClicked::CreateRaw(this,&FCoyoteX::CheckOnline))];
 Updates->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("DOWNLOAD & INSTALL"),FOnClicked::CreateRaw(this,&FCoyoteX::DownloadOnline))];
 Updates->AddSlot().AutoHeight().Padding(0,16)[SAssignNew(UpdatePath,SEditableTextBox).HintText(FText::FromString(TEXT("Signed local update ZIP path")))];
 Updates->AddSlot().AutoHeight().Padding(0,8)[Action(TEXT("Browse ZIP..."),FOnClicked::CreateRaw(this,&FCoyoteX::BrowseUpdate))];
 Updates->AddSlot().AutoHeight()[Action(TEXT("Install signed local update"),FOnClicked::CreateRaw(this,&FCoyoteX::InstallUpdate))];
 return SAssignNew(Root,SBorder).BorderImage(&BackBrush).BorderBackgroundColor(FLinearColor::White).Padding(24)[SNew(SHorizontalBox)+SHorizontalBox::Slot().AutoWidth().Padding(0,0,24,0)[SNew(SBox).WidthOverride(210)[Panel(Nav)]]+SHorizontalBox::Slot().FillWidth(1)[SNew(SVerticalBox)+SVerticalBox::Slot().FillHeight(1)[SNew(SScrollBox)+SScrollBox::Slot()[SAssignNew(Pages,SWidgetSwitcher)+SWidgetSwitcher::Slot()[Home]+SWidgetSwitcher::Slot()[Lib]+SWidgetSwitcher::Slot()[Engines]+SWidgetSwitcher::Slot()[Perf]+SWidgetSwitcher::Slot()[Downloads]+SWidgetSwitcher::Slot()[Updates]+SWidgetSwitcher::Slot()[Settings]]]+SVerticalBox::Slot().AutoHeight().Padding(0,12)[SNew(SProgressBar).Percent_Lambda([this]()->TOptional<float>{return (Busy||OnlineBusy)?TOptional<float>():TOptional<float>(0.f);})]+SVerticalBox::Slot().AutoHeight()[SAssignNew(Status,STextBlock).AutoWrapText(true).Text(FText::FromString(TEXT("Ready - no game compatibility verified")))]]+SHorizontalBox::Slot().AutoWidth().Padding(16,0,0,0)[SNew(SBox).WidthOverride(220)[Panel(SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[Heading(TEXT("PERFORMANCE"),18)]+SVerticalBox::Slot().AutoHeight().Padding(0,12)[SNew(STextBlock).Text_Lambda([](){return FText::FromString(FString::Printf(TEXT("Launcher FPS: %.0f"),1.0/FMath::Max(FApp::GetDeltaTime(),0.0001)));})]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text_Lambda([](){auto M=FPlatformMemory::GetStats();return FText::FromString(FString::Printf(TEXT("Free RAM: %.1f GB"),double(M.AvailablePhysical)/1073741824.0));})]+SVerticalBox::Slot().AutoHeight().Padding(0,20,0,8)[Heading(TEXT("UPDATES"),18)]+SVerticalBox::Slot().AutoHeight()[Action(TEXT("Check GitHub"),FOnClicked::CreateRaw(this,&FCoyoteX::CheckOnline))]+SVerticalBox::Slot().AutoHeight().Padding(0,8)[Action(TEXT("Update Center"),FOnClicked::CreateLambda([this](){Pages->SetActiveWidgetIndex(5);return FReply::Handled();}))])]]];
 }
};
IMPLEMENT_PRIMARY_GAME_MODULE(FCoyoteX,CoyoteX,"CoyoteX");
