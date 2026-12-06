; Corner Cutters - Türkçe Yama kurulum sihirbazı
Unicode true
SetCompressor /SOLID lzma

!define APPNAME   "Corner Cutters Türkçe Yama"
!define APPVER    "1.0.0"
!define REGKEY    "Software\Microsoft\Windows\CurrentVersion\Uninstall\CornerCuttersTurkceYama"
!define SUBDIR    "TurkceYama"

Name "${APPNAME}"
Caption "${APPNAME} ${APPVER} Kurulumu"
OutFile "CornerCutters_Turkce_Yama_Kurulum.exe"
InstallDir "$PROGRAMFILES32\Steam\steamapps\common\Corner Cutters"
RequestExecutionLevel admin
BrandingText "${APPNAME} ${APPVER}"
ShowInstDetails show
ShowUninstDetails show

VIProductVersion "1.0.0.0"
VIAddVersionKey /LANG=1055 "ProductName" "${APPNAME}"
VIAddVersionKey /LANG=1055 "FileDescription" "${APPNAME} Kurulumu"
VIAddVersionKey /LANG=1055 "FileVersion" "${APPVER}"
VIAddVersionKey /LANG=1055 "ProductVersion" "${APPVER}"
VIAddVersionKey /LANG=1055 "LegalCopyright" "Hayran çevirisi"

!include "MUI2.nsh"
!include "LogicLib.nsh"

!define MUI_ICON   "art\yama.ico"
!define MUI_UNICON "art\yama.ico"
!define MUI_WELCOMEFINISHPAGE_BITMAP   "art\side.bmp"
!define MUI_UNWELCOMEFINISHPAGE_BITMAP "art\side.bmp"
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_RIGHT
!define MUI_HEADERIMAGE_BITMAP   "art\header.bmp"
!define MUI_HEADERIMAGE_UNBITMAP "art\header.bmp"
!define MUI_ABORTWARNING
!define MUI_ABORTWARNING_TEXT "Türkçe yama kurulumundan çıkmak istediğine emin misin?"

; --- Hoş geldin ---
!define MUI_WELCOMEPAGE_TITLE "Corner Cutters Türkçe Yama'ya hoş geldin"
!define MUI_WELCOMEPAGE_TEXT "Bu sihirbaz Corner Cutters'a Türkçe dil desteği kuracak.$\r$\n$\r$\nMenüler, HUD, kariyer, çok oyunculu odalar ve Bud'ın telsiz konuşmaları dahil 4.866 metin Türkçeye çevrildi.$\r$\n$\r$\nÖnemli: Türkçe, oyundaki İtalyanca dilinin yerine kurulur. Orijinal dosyalar yedeklenir; yamayı istediğin zaman Denetim Masası'ndan kaldırabilirsin.$\r$\n$\r$\nDevam etmeden önce oyunu kapat."
!insertmacro MUI_PAGE_WELCOME

; --- Klasör ---
!define MUI_PAGE_HEADER_TEXT "Oyun klasörü"
!define MUI_PAGE_HEADER_SUBTEXT "Corner Cutters'ın kurulu olduğu klasör."
!define MUI_DIRECTORYPAGE_TEXT_TOP "Kurulum, Corner Cutters'ı Steam kütüphanelerinde otomatik olarak arar. Aşağıdaki klasör doğruysa Kur'a tıkla; değilse Gözat ile içinde $\"Corner Cutters.exe$\" bulunan klasörü seç."
!define MUI_DIRECTORYPAGE_TEXT_DESTINATION "Corner Cutters oyun klasörü"
!define MUI_DIRECTORYPAGE_VERIFYONLEAVE
!insertmacro MUI_PAGE_DIRECTORY

; --- Kurulum ---
!define MUI_PAGE_HEADER_TEXT "Kuruluyor"
!define MUI_PAGE_HEADER_SUBTEXT "Türkçe yama kurulurken lütfen bekle."
!insertmacro MUI_PAGE_INSTFILES

; --- Bitiş ---
!define MUI_FINISHPAGE_TITLE "Türkçe yama kuruldu"
!define MUI_FINISHPAGE_TEXT "Corner Cutters'a Türkçe başarıyla kuruldu.$\r$\n$\r$\nOyunu aç ve Ayarlar > Ekran > Dil bölümünden $\"Türkçe$\"yi seç. Steam'in dili Türkçe ise $\"Otomatik$\" de Türkçe açılır.$\r$\n$\r$\nOyun güncellenir ve metinler İngilizceye dönerse bu kurulumu yeniden çalıştırman yeterli."
!define MUI_FINISHPAGE_RUN
!define MUI_FINISHPAGE_RUN_TEXT "Corner Cutters'ı başlat"
!define MUI_FINISHPAGE_RUN_FUNCTION RunGame
!define MUI_FINISHPAGE_RUN_NOTCHECKED
!insertmacro MUI_PAGE_FINISH

; --- Kaldırma ---
!define MUI_UNCONFIRMPAGE_TEXT_TOP "Türkçe yama kaldırılacak ve oyunun orijinal dosyaları geri yüklenecek. Devam etmeden önce oyunu kapat."
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!define MUI_FINISHPAGE_TITLE "Türkçe yama kaldırıldı"
!define MUI_FINISHPAGE_TEXT "Corner Cutters orijinal hâline döndü."
!insertmacro MUI_UNPAGE_FINISH

!insertmacro MUI_LANGUAGE "Turkish"

; ---------------------------------------------------------------
Function .onInit
  InitPluginsDir
  File "/oname=$PLUGINSDIR\patcher.exe" "patcher.exe"
  ExecWait '"$PLUGINSDIR\patcher.exe" find "$PLUGINSDIR\yol.txt"' $0
  ${If} $0 == 0
    FileOpen $1 "$PLUGINSDIR\yol.txt" r
    FileReadUTF16LE $1 $2 1024
    FileClose $1
    ${If} $2 != ""
      StrCpy $INSTDIR $2
    ${EndIf}
  ${EndIf}
FunctionEnd

Function .onVerifyInstDir
  IfFileExists "$INSTDIR\Corner Cutters_Data\resources.assets" +2
    Abort
FunctionEnd

Function RunGame
  Exec '"$WINDIR\explorer.exe" "$INSTDIR\Corner Cutters.exe"'
FunctionEnd

!macro WaitForGame UN
Function ${UN}WaitForGame
  loop:
    ExecWait '"$PLUGINSDIR\patcher.exe" running' $0
    ${If} $0 == 3
      MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "Corner Cutters şu an açık.$\r$\n$\r$\nOyunu kapatıp Yeniden Dene'ye tıkla." IDRETRY loop
      Abort "İptal edildi: oyun açık."
    ${EndIf}
FunctionEnd
!macroend
!insertmacro WaitForGame ""
!insertmacro WaitForGame "un."

!macro ErrorText UN
Function ${UN}ErrorText   ; $0 = çıkış kodu -> $1 = mesaj
  ${Select} $0
    ${Case} 2
      StrCpy $1 "Seçilen klasör geçerli bir Corner Cutters klasörü değil."
    ${Case} 3
      StrCpy $1 "Oyun açık. Oyunu kapatıp yeniden dene."
    ${Case} 4
      StrCpy $1 "Oyun dosyaları okunamadı."
    ${Case} 5
      StrCpy $1 "Oyunun bu sürümü tanınmadı; yama bu sürümle uyumlu olmayabilir."
    ${Case} 6
      StrCpy $1 "Oyun dosyalarına yazılamadı. Oyunun kapalı olduğundan ve diskte yer olduğundan emin ol."
    ${Case} 7
      StrCpy $1 "Orijinal dosyaların yedeği alınamadı."
    ${Case} 8
      StrCpy $1 "Yedek dosyalar bulunamadı. Orijinale dönmek için Steam'de oyuna sağ tık > Özellikler > Yüklü Dosyalar > $\"Oyun dosyalarının bütünlüğünü doğrula$\" seçeneğini kullan."
    ${CaseElse}
      StrCpy $1 "Beklenmeyen bir hata oluştu (kod $0)."
  ${EndSelect}
FunctionEnd
!macroend
!insertmacro ErrorText ""
!insertmacro ErrorText "un."

; ---------------------------------------------------------------
Section "Türkçe Yama" SecMain
  SectionIn RO
  Call WaitForGame

  DetailPrint "Oyun klasörü: $INSTDIR"
  DetailPrint "Orijinal dosyalar yedekleniyor ve Türkçe metinler yazılıyor..."
  ExecWait '"$PLUGINSDIR\patcher.exe" install "$INSTDIR"' $0
  ${If} $0 != 0
    Call ErrorText
    DetailPrint "HATA: $1"
    MessageBox MB_OK|MB_ICONSTOP "Kurulum tamamlanamadı.$\r$\n$\r$\n$1"
    Abort "Kurulum tamamlanamadı."
  ${EndIf}
  DetailPrint "Türkçe metinler yazıldı."
  DetailPrint "Dil listesine $\"Türkçe$\" eklendi."

  SetOutPath "$INSTDIR\${SUBDIR}"
  File "patcher.exe"
  WriteUninstaller "$INSTDIR\${SUBDIR}\Kaldir.exe"

  WriteRegStr   HKLM "${REGKEY}" "DisplayName"     "${APPNAME}"
  WriteRegStr   HKLM "${REGKEY}" "DisplayVersion"  "${APPVER}"
  WriteRegStr   HKLM "${REGKEY}" "Publisher"       "Hayran çevirisi"
  WriteRegStr   HKLM "${REGKEY}" "DisplayIcon"     "$INSTDIR\${SUBDIR}\Kaldir.exe,0"
  WriteRegStr   HKLM "${REGKEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr   HKLM "${REGKEY}" "UninstallString" '"$INSTDIR\${SUBDIR}\Kaldir.exe"'
  WriteRegStr   HKLM "${REGKEY}" "QuietUninstallString" '"$INSTDIR\${SUBDIR}\Kaldir.exe" /S'
  WriteRegDWORD HKLM "${REGKEY}" "NoModify" 1
  WriteRegDWORD HKLM "${REGKEY}" "NoRepair" 1
  WriteRegDWORD HKLM "${REGKEY}" "EstimatedSize" 1200
  DetailPrint "Kurulum tamamlandı."
SectionEnd

; ---------------------------------------------------------------
Function un.onInit
  InitPluginsDir
  CopyFiles /SILENT "$INSTDIR\patcher.exe" "$PLUGINSDIR\patcher.exe"
FunctionEnd

Section "Uninstall"
  Call un.WaitForGame
  ; kaldırıcı <oyun>\TurkceYama içinde durur
  GetFullPathName $2 "$INSTDIR\.."
  DetailPrint "Oyun klasörü: $2"
  DetailPrint "Orijinal dosyalar geri yükleniyor..."
  ExecWait '"$PLUGINSDIR\patcher.exe" uninstall "$2"' $0
  ${If} $0 != 0
    Call un.ErrorText
    DetailPrint "UYARI: $1"
    MessageBox MB_OK|MB_ICONEXCLAMATION "$1"
  ${Else}
    DetailPrint "Orijinal dosyalar geri yüklendi."
  ${EndIf}

  Delete "$INSTDIR\patcher.exe"
  Delete "$INSTDIR\Kaldir.exe"
  SetOutPath "$TEMP"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "${REGKEY}"
SectionEnd
