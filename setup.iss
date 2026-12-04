; =====================================================================
;  WWII Warbirds 1943 9.7  --  Inno Setup 6 完整安装包脚本 (v5 · 隐私同意版)
;  ---------------------------------------------------------------------
;  编码：UTF-8 **with BOM**（本文件已带 BOM，直接用 Inno Setup 6 打开编译）
;        用 Inno Setup 5.x 无法编译（WizardStyle=modern / x64compatible）
;
;  v5 改动清单（相对你给的 v4）：
;   1. [Code] 新增隐私政策同意页：不勾选「我已阅读并接受」→ 安装直接退出，
;      不写入任何游戏文件。隐私全文来自 InfoBeforeFile=install_notes.txt。
;   2. [Code] 新增「仅单机模式」勾选项 + [INI] 段写 config.ini 的
;      network.offline=1，不用改 ww2.c 那 27000 行。
;   3. 删除 Warbirds_Root_CA.cer 的 [Files] 行、ssPostInstall 里
;      certutil -addstore ROOT 整块、卸载时 certutil -delstore 整行。
;      理由：向系统「受信任的根证书颁发机构」写入自签 CA 属于修改系统
;      信任库，与申请 SignPath 免费代码签名的逻辑直接冲突，审核必问。
;   4. 删除 reshade\opengl32.dll 与 reshade-shaders\* 两行。
;      理由：ReShade 为 BSD 3-Clause，上游要求只分享 *.ini 预设、不要
;      再分发注入器二进制或着色器包；同名代理 opengl32.dll 也容易被
;      读成 DLL 劫持。三个 *.ini 预设保留。
;   5. AppName / AppVersion 9.7 / AppId / match.cfg / 发布者
;      「四线飞行工作室」按你脚本原注释 intentionally UNCHANGED，未动。
;      ⚠ 但签名前要与 app.rc 的 ProductName/ProductVersion 统一，见文末。
;
;  r7 (2026-11-24): sync source revision; see CHANGELOG.txt for changes.
;  Inno Setup 6/7 compat: IsMesaPayload uses FileSize64.
;    TFindRec has SizeHigh/SizeLow but NO Size field; the old Size reference never compiled.
; =====================================================================

#define MyAppName "WWII Warbirds 1943"
#define MyAppVersion "9.7"
#define MyAppPublisher "四线飞行工作室"
#define MyAppURL "https://ww2warbirds1943.com/"
#define MyAppExeName "ww2.exe"

; ---- 编译期强制检查：软件驱动必须随包，避免打出"假兜底"安装包 ----
; #ifexist 只检查文件存在；是不是真正的 Mesa，由 [Code] 的
; IsMesaPayload 在安装时校验（见下）。
; ⚠ CI 里编译本脚本时，softgl\ 必须已随仓库入库，否则这里直接 #error。
#ifexist "softgl\opengl32.dll"
  ; OK
#else
  #error 'MISSING softgl\opengl32.dll - For Mesa 26.2.x use mesa3d-26.2.7-release-mingw.7z (NOT release-msvc), then copy ALL files from its x64 folder into softgl\ before compiling'
#endif

[Setup]
AppId={{8F3A2C1D-5B7E-4D2A-9C31-1A2B3C4D5E6F}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={autopf}\WW2Warbirds_1943
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
InfoBeforeFile=install_notes.txt
OutputDir=Output
OutputBaseFilename=WW2Warbirds_1943
Compression=lzma2/max
SolidCompression=no
ArchitecturesInstallIn64BitMode=x64compatible
SetupIconFile=app.ico
UninstallDisplayIcon={app}\app.ico
UninstallDisplayName={#MyAppName}
PrivilegesRequired=admin
PrivilegesRequiredOverridesAllowed=dialog
WizardStyle=modern
WizardSizePercent=120,120
ShowLanguageDialog=yes
VersionInfoVersion=9.7.0.0
VersionInfoCompany={#MyAppPublisher}
VersionInfoDescription={#MyAppName} Setup
VersionInfoProductName={#MyAppName}
VersionInfoProductVersion={#MyAppVersion}
VersionInfoCopyright=© 2025-2026 {#MyAppPublisher}

[Languages]
; ChineseSimplified.isl 需与脚本同目录（Inno 6 自带在 安装目录\Languages\，复制一份过来即可）
Name: "chinesesimplified"; MessagesFile: "ChineseSimplified.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
; ---------- 游戏主体 ----------
Source: "ww2.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "ww2net.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "ww2gfx.dll"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist
Source: "glew32.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "glfw3.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "app.ico"; DestDir: "{app}"; Flags: skipifsourcedoesntexist
Source: "levels.cfg"; DestDir: "{app}"; Flags: skipifsourcedoesntexist
Source: "ww2.c"; DestDir: "{app}\src"; Flags: ignoreversion skipifsourcedoesntexist
Source: "match.cfg"; DestDir: "{app}"; Flags: skipifsourcedoesntexist
Source: "NicknameManagement.txt"; DestDir: "{app}"; Flags: skipifsourcedoesntexist
Source: "models\*"; DestDir: "{app}\models"; Flags: ignoreversion recursesubdirs createallsubdirs skipifsourcedoesntexist
Source: "warships\*"; DestDir: "{app}\warships"; Flags: ignoreversion recursesubdirs createallsubdirs skipifsourcedoesntexist

; ---------- 可选：ReShade 画质预设（只分发 *.ini，不分发注入器二进制/着色器包） ----------
Source: "ReShade.ini"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist
Source: "ReShadePreset.ini"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist
Source: "WW2Preset.ini"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist

; ---------- 软件渲染兜底 ----------
Source: "softgl\*"; DestDir: "{app}\softgl"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "ww2_super_launch.bat"; DestDir: "{app}"; Flags: ignoreversion
Source: "install_notes.txt"; DestDir: "{app}"; Flags: ignoreversion
; 可选：玩家自检工具，双击生成 glcheck.txt 看 RENDER 是独显还是 llvmpipe
Source: "glcheck.exe"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"
Name: "{group}\{#MyAppName} 兼容模式 (软件渲染)"; Filename: "{app}\ww2_super_launch.bat"; Parameters: "--soft"
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

; ---------- 仅单机模式：玩家勾选后写 config.ini，游戏侧读 network.offline ----------
[INI]
Filename: "{app}\config.ini"; Section: "network"; Key: "offline"; String: "1"; Check: IsOfflineSelected()

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#MyAppName}}"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
Type: files; Name: "{app}\crash.log"
Type: files; Name: "{app}\_softgl_copied.txt"

[Code]

const
  FLAG_SOFTGL     = 'softgl_deployed.flag';
  BAK_PRESHADE    = 'opengl32.preshade_off';
  MIN_DRIVER_SIZE = 5242880;   // 5 MB：系统调度层约 1 MB；Mesa 驱动实体远大于此

var
  PrivacyPage: TInputOptionWizardPage;
  ForceExit: Boolean;

{ ==================================================================
  隐私政策同意页
  ------------------------------------------------------------------
  InfoBeforeFile=install_notes.txt 已经把完整政策展示在 wpInfoBefore 页；
  这里紧跟其后加一页必须勾选的确认。不勾选 → 安装直接退出，
  [Files] 还没执行，游戏目录不会被写入任何文件。
  ================================================================== }

function PrivacyNext(Page: TWizardPage): Boolean;
begin
  Result := PrivacyPage.Values[0];
  if not Result then begin
    MsgBox('未接受隐私政策，安装程序将退出，不会写入任何游戏文件。' + #13#13 +
           '如不接受，也可直接关闭本窗口。',
           mbInformation, MB_OK);
    ForceExit := True;
    WizardForm.Close;   { 触发下面的 CancelButtonClick，静默退出 }
  end;
end;

procedure InitializeWizard();
begin
  ForceExit := False;

  PrivacyPage := CreateInputOptionPage(wpInfoBefore,
    '隐私政策 / Privacy Policy',
    '继续安装前请先阅读并接受',
    '上一页已展示完整隐私政策。未接受将无法继续，安装程序会直接退出。',
    False, False);
  PrivacyPage.Add('我已阅读并接受隐私政策（必须勾选）');
  PrivacyPage.Add('仅单机模式：不连接官方服务器（可选）');
  PrivacyPage.Values[1] := True;   { 默认给玩家一个不联网的选项 }
  PrivacyPage.OnNextButtonClick := @PrivacyNext;
end;

procedure CancelButtonClick(CancelButton: TNewButton; var Cancel, Confirm: Boolean);
begin
  { ForceExit 时不弹「确定要取消安装吗」二次确认，直接退出 }
  if ForceExit then begin
    Cancel := True;
    Confirm := False;
  end;
end;

function IsOfflineSelected(): Boolean;
begin
  Result := Assigned(PrivacyPage) and PrivacyPage.Values[1];
end;

{ ==================================================================
  Mesa 软件渲染兜底（沿用你 v4 原逻辑，未改动）
  ================================================================== }

function IsMesaPayload(const Dir: string): Boolean;
var
  F: string;
  Sz: Int64;
begin
  Result := False;

  { Inno Setup 6/7: TFindRec has SizeHigh/SizeLow, never a 'Size' field.
    FileSize64 is the official helper: FileSize64(Name, Sz) returns False
    when the file is missing, so no FileExists wrapper is needed.
    See ishelp/topic_isxfunc_filesize64.htm }
  F := Dir + '\libgallium_wgl.dll';
  if FileSize64(F, Sz) then begin
    if Sz >= MIN_DRIVER_SIZE then begin
      Result := True;
      Exit;
    end;
  end;

  F := Dir + '\opengl32.dll';
  if FileSize64(F, Sz) then begin
    if Sz >= MIN_DRIVER_SIZE then Result := True;
  end;
end;

function HasOpenGLICD: Boolean;
var
  S: string;
begin
  Result := False;
  if RegKeyExists(HKEY_LOCAL_MACHINE, 'SOFTWARE\Khronos\OpenGL\Drivers') then begin Result := True; Exit; end;
  if RegKeyExists(HKEY_LOCAL_MACHINE, 'SOFTWARE\WOW6432Node\Khronos\OpenGL\Drivers') then begin Result := True; Exit; end;
  S := ExpandConstant('{sys}');
  if FileExists(S + '\nvoglv64.dll') then begin Result := True; Exit; end;   // NVIDIA 64
  if FileExists(S + '\nvoglv32.dll') then begin Result := True; Exit; end;
  if FileExists(S + '\ig9icd64.dll') then begin Result := True; Exit; end;   // Intel
  if FileExists(S + '\ig9icd32.dll') then begin Result := True; Exit; end;
  if FileExists(S + '\ig12icd64.dll') then begin Result := True; Exit; end;
  if FileExists(S + '\atig6pxx.dll') then begin Result := True; Exit; end;   // AMD
  if FileExists(S + '\atig6txx.dll') then begin Result := True; Exit; end;
  if FileExists(S + '\atig9pxx.dll') then begin Result := True; Exit; end;
  if FileExists(S + '\atioglxx.dll') then begin Result := True; Exit; end;
end;

procedure DeploySoftwareGL;
var
  SrcDir, SrcFile, Dst, Bak, Flag, DstFile: string;
  FindRec: TFindRec;
  Copied: Integer;
begin
  if HasOpenGLICD then begin
    Log('OpenGL ICD found: keep {app} clean, native rendering.');
    Exit;
  end;

  SrcDir  := ExpandConstant('{app}\softgl');
  SrcFile := SrcDir + '\opengl32.dll';
  Dst     := ExpandConstant('{app}\opengl32.dll');
  Bak     := ExpandConstant('{app}\') + BAK_PRESHADE;
  Flag    := ExpandConstant('{app}\') + FLAG_SOFTGL;

  if not FileExists(SrcFile) then begin
    MsgBox('安装包缺少 softgl\opengl32.dll，无法启用软件渲染兜底。请重新安装完整版安装包。', mbError, MB_OK);
    Exit;
  end;

  if not IsMesaPayload(SrcDir) then begin
    MsgBox('softgl\ 里放的不是 Mesa 软件渲染包。' + #13#13 +
           'Mesa 26.x 的 opengl32.dll 只是加载器（约 1 MB），必须与' + #13 +
           'libgallium_wgl.dll（几十 MB，llvmpipe 驱动本体）一起放入 softgl\。' + #13#13 +
           '单独从 C:\Windows\System32 拷来的 opengl32.dll 无法在没有显卡' + #13 +
           'OpenGL 驱动的电脑上创建游戏窗口。' + #13 +
           '请下载 mesa3d-*-release-mingw.7z（26.2.x 不要选 release-msvc），把解压后 x64 文件夹里的' + #13 +
           '全部 .dll / .json 平铺放进编译目录的 softgl\ 后重新打包。', mbError, MB_OK);
    Exit;
  end;

  if FileExists(Dst) then begin
    if not FileExists(Bak) then
      RenameFile(Dst, Bak)
    else
      DeleteFile(Dst);
  end;

  Copied := 0;
  if FindFirst(SrcDir + '\*.dll', FindRec) then begin
    repeat
      if (FindRec.Name <> '.') and (FindRec.Name <> '..') then begin
        DstFile := ExpandConstant('{app}\') + FindRec.Name;
        if FileCopy(SrcDir + '\' + FindRec.Name, DstFile, False) then
          Copied := Copied + 1;
      end;
    until not FindNext(FindRec);
    FindClose(FindRec);
  end;

  if Copied = 0 then begin
    MsgBox('软件 OpenGL 驱动复制失败。请手动把安装目录下 softgl\ 里的全部 .dll 复制到游戏主目录后重试。', mbError, MB_OK);
    Exit;
  end;

  SaveStringToFile(Flag, 'deployed by setup', False);
  Log('Software OpenGL (Mesa): ' + IntToStr(Copied) + ' dll(s) deployed to {app}');
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssPostInstall then begin
    DeploySoftwareGL();
    { v5：原 certutil -addstore "ROOT" 自签 CA 整块已删除。
      证书不再写入系统受信任根证书颁发机构。 }
  end;
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
var
  Flag, Dst, Bak, SrcDir, DstFile: string;
  FindRec: TFindRec;
begin
  if CurUninstallStep = usPostUninstall then begin
    { v5：原 certutil -delstore "ROOT" 整行已删除 }

    Flag := ExpandConstant('{app}\') + FLAG_SOFTGL;
    if FileExists(Flag) then begin
      SrcDir := ExpandConstant('{app}\softgl');
      Dst    := ExpandConstant('{app}\opengl32.dll');
      Bak    := ExpandConstant('{app}\') + BAK_PRESHADE;
      if FileExists(Dst) then DeleteFile(Dst);
      if FindFirst(SrcDir + '\*.dll', FindRec) then begin
        repeat
          if (FindRec.Name <> '.') and (FindRec.Name <> '..') and (FindRec.Name <> 'opengl32.dll') then begin
            DstFile := ExpandConstant('{app}\') + FindRec.Name;
            if FileExists(DstFile) then DeleteFile(DstFile);
          end;
        until not FindNext(FindRec);
        FindClose(FindRec);
      end;
      if FileExists(Bak) then RenameFile(Bak, Dst);
      DeleteFile(Flag);
    end;
  end;
end;

; =====================================================================
; ⚠ 签名前必须统一（否则 SignPath 的 Artifact Configuration 会逐个校验失败）
;   本脚本：AppName "WWII Warbirds 1943" / AppVersion 9.7 /
;           VersionInfoProductVersion 9.7.0.0 / Publisher 四线飞行工作室
;   app.rc ：ProductName WW2Warbirds1943 / ProductVersion 1.0.1.0
;   官网   ：v1.0.1 / MIT Copyright (c) 2026 muyan410
;   建议三处统一为一个产品名 + 一个版本号，发布者用 muyan410
;   （域名备案挂公司只是站点运营主体，不用改）。
; =====================================================================
