@echo off
setlocal
title Bitwa o Bariere
set "BOB_PLIK=%~f0"
set "BOB_CO=%~1"
set "BOB_GRA=%~2"
set "BOB_CICHO=%~3"
powershell -NoProfile -Command "$t=[IO.File]::ReadAllText($env:BOB_PLIK); Invoke-Expression $t.Substring($t.LastIndexOf('#'+'POCZATEK'))" && exit /b 0 || exit /b 1

#POCZATEK
$ErrorActionPreference='Stop'; [Console]::OutputEncoding=[Text.Encoding]::UTF8
# napisy: polski | angielski | niemiecki | rosyjski | ukrainski; jezyk jak w Windows, inny niz te piec: angielski
$TL=@{}; @'
BITWA O BARIERĘ | BATTLE FOR THE BARRIER | KAMPF UM DIE BARRIERE | БИТВА ЗА БАРЬЕР | БИТВА ЗА БАР’ЄР
mod do Gothica 1 | a mod for Gothic 1 | eine Mod für Gothic 1 | мод для Gothic 1 | мод для Gothic 1
Nie znalazłem Gothica 1 w Steamie. Wskaż jego folder (ten, w którym są Data i system). | Gothic 1 was not found in Steam. Choose its folder (the one that contains Data and system). | Gothic 1 wurde in Steam nicht gefunden. Wähle den Spielordner (den mit Data und system). | Gothic 1 не найдена в Steam. Укажите папку игры (ту, где лежат Data и system). | Gothic 1 не знайдено у Steam. Вкажіть папку гри (ту, де є Data і system).
Wskaż folder Gothica 1 | Choose the Gothic 1 folder | Wähle den Ordner von Gothic 1 | Укажите папку Gothic 1 | Вкажіть папку Gothic 1
W tym folderze nie ma pliku system\GothicMod.exe. | This folder does not contain system\GothicMod.exe. | In diesem Ordner fehlt die Datei system\GothicMod.exe. | В этой папке нет файла system\GothicMod.exe. | У цій папці немає файлу system\GothicMod.exe.
Archiwum nie było rozpakowane, więc rozpakowuję je sam: {0} | The archive was not extracted, so I am extracting it now: {0} | Das Archiv war nicht entpackt, ich entpacke es selbst: {0} | Архив не был распакован, распаковываю его сам: {0} | Архів не було розпаковано, розпаковую його сам: {0}
Nie udało się rozpakować: {0} | Could not extract: {0} | Entpacken fehlgeschlagen: {0} | Не удалось распаковать: {0} | Не вдалося розпакувати: {0}
\nNaciśnij Enter, aby zamknąć okno | \nPress Enter to close this window | \nDrücke die Eingabetaste, um das Fenster zu schließen | \nНажмите Enter, чтобы закрыть окно | \nНатисніть Enter, щоб закрити вікно
To inna wersja Gothica niż ta ze Steama (1.08k_mod), mod się w niej nie uruchomi. Niczego nie zmieniłem. | This is not the Steam version of Gothic (1.08k_mod), and the mod does not run on it. Nothing was changed. | Das ist nicht die Steam-Version von Gothic (1.08k_mod), die Mod läuft damit nicht. Es wurde nichts geändert. | Это не версия Gothic из Steam (1.08k_mod), мод на ней не запустится. Ничего не изменено. | Це не версія Gothic зі Steam (1.08k_mod), мод на ній не запуститься. Нічого не змінено.
\nMOD NIE ZOSTAŁ ZAINSTALOWANY. Gothic jest nietknięty.\nSzczegóły dla autora: {0} | \nTHE MOD WAS NOT INSTALLED. Gothic is unchanged.\nDetails for the author: {0} | \nDIE MOD WURDE NICHT INSTALLIERT. Gothic ist unverändert.\nEinzelheiten für den Autor: {0} | \nМОД НЕ УСТАНОВЛЕН. Gothic не изменена.\nПодробности для автора: {0} | \nМОД НЕ ВСТАНОВЛЕНО. Gothic не змінено.\nПодробиці для автора: {0}
MOD NIE ZOSTAŁ ZAINSTALOWANY: to jest sam kod źródłowy z GitHuba, bez plików moda.\n\n  Rozpakowanie nic tu nie da. Pobierz plik "Bitwa-o-Bariere-...-instalator.zip" ze strony:\n  {0}\n  Kto umie budować z kodu, znajdzie opis w pliku BUDOWANIE.md. | THE MOD WAS NOT INSTALLED: this is only the source code from GitHub, without the mod files.\n\n  Extracting it will not help. Download "Bitwa-o-Bariere-...-instalator.zip" from:\n  {0} | DIE MOD WURDE NICHT INSTALLIERT: Das ist nur der Quellcode von GitHub, ohne die Mod-Dateien.\n\n  Entpacken hilft hier nicht. Lade "Bitwa-o-Bariere-...-instalator.zip" von dieser Seite:\n  {0} | МОД НЕ УСТАНОВЛЕН: это только исходный код с GitHub, без файлов мода.\n\n  Распаковка тут не поможет. Скачайте "Bitwa-o-Bariere-...-instalator.zip" со страницы:\n  {0} | МОД НЕ ВСТАНОВЛЕНО: це лише вихідний код із GitHub, без файлів мода.\n\n  Розпакування тут не допоможе. Завантажте "Bitwa-o-Bariere-...-instalator.zip" зі сторінки:\n  {0}
MOD NIE ZOSTAŁ ZAINSTALOWANY: archiwum nie jest rozpakowane.\n\n  1. Zamknij to okno.\n  2. Kliknij pobrany plik zip prawym przyciskiem i wybierz "Wyodrębnij wszystkie...".\n  3. Otwórz nowy folder i uruchom w nim "Instaluj lub usun mod.bat". | THE MOD WAS NOT INSTALLED: the archive has not been extracted.\n\n  1. Close this window.\n  2. Right-click the downloaded zip file and choose "Extract All...".\n  3. Open the new folder and run "Instaluj lub usun mod.bat" there. | DIE MOD WURDE NICHT INSTALLIERT: Das Archiv ist nicht entpackt.\n\n  1. Schließe dieses Fenster.\n  2. Rechtsklick auf die Zip-Datei, dann "Alle extrahieren...".\n  3. Öffne den neuen Ordner und starte dort "Instaluj lub usun mod.bat". | МОД НЕ УСТАНОВЛЕН: архив не распакован.\n\n  1. Закройте это окно.\n  2. Щёлкните по скачанному zip-файлу правой кнопкой и выберите "Извлечь все...".\n  3. Откройте новую папку и запустите в ней "Instaluj lub usun mod.bat". | МОД НЕ ВСТАНОВЛЕНО: архів не розпаковано.\n\n  1. Закрийте це вікно.\n  2. Клацніть завантажений zip-файл правою кнопкою й виберіть "Видобути все...".\n  3. Відкрийте нову папку й запустіть у ній "Instaluj lub usun mod.bat".
Uwaga: to inna wersja Gothica niż ta ze Steama (1.08k_mod). Mod się w niej nie uruchomi, ale sama gra dalej będzie działać. | Warning: this is not the Steam version of Gothic (1.08k_mod). The mod will not run on it, but the game itself will still work. | Achtung: Das ist nicht die Steam-Version von Gothic (1.08k_mod). Die Mod läuft damit nicht, das Spiel selbst aber weiterhin. | Внимание: это не версия Gothic из Steam (1.08k_mod). Мод на ней не запустится, но сама игра будет работать. | Увага: це не версія Gothic зі Steam (1.08k_mod). Мод на ній не запуститься, але сама гра працюватиме.
Kopiuję pliki... | Copying files... | Dateien werden kopiert... | Копирую файлы... | Копіюю файли...
Gotowe. | Done. | Fertig. | Готово. | Готово.
Gotowe. Uruchom grę skrótem "Bitwa o Bariere" na pulpicie.\nSkrót: {0} | Done. Start the game with the "Bitwa o Bariere" shortcut on your desktop.\nShortcut: {0} | Fertig. Starte das Spiel über die Verknüpfung "Bitwa o Bariere" auf dem Desktop.\nVerknüpfung: {0} | Готово. Запускайте игру ярлыком "Bitwa o Bariere" на рабочем столе.\nЯрлык: {0} | Готово. Запускайте гру ярликом "Bitwa o Bariere" на робочому столі.\nЯрлик: {0}
Mod jest zainstalowany, ale Windows nie pozwolił zrobić skrótu na pulpicie. | The mod is installed, but Windows did not allow a desktop shortcut. | Die Mod ist installiert, aber Windows hat keine Verknüpfung auf dem Desktop erlaubt. | Мод установлен, но Windows не разрешила создать ярлык на рабочем столе. | Мод встановлено, але Windows не дозволила створити ярлик на робочому столі.
Uruchom grę plikiem:\n{0}\Bitwa o Bariere.bat | Start the game with this file:\n{0}\Bitwa o Bariere.bat | Starte das Spiel mit dieser Datei:\n{0}\Bitwa o Bariere.bat | Запускайте игру этим файлом:\n{0}\Bitwa o Bariere.bat | Запускайте гру цим файлом:\n{0}\Bitwa o Bariere.bat
Twoja muzyka została w folderze: {0} | Your music was kept in this folder: {0} | Deine Musik bleibt in diesem Ordner: {0} | Ваша музыка осталась в папке: {0} | Ваша музика залишилася в папці: {0}
Skrót usuń sam: {0} | Please delete the shortcut yourself: {0} | Bitte lösche die Verknüpfung selbst: {0} | Удалите ярлык сами: {0} | Видаліть ярлик самі: {0}
Mod usunięty. Gothic i jego zapisy są nietknięte. | The mod was removed. Gothic and your saves are unchanged. | Die Mod wurde entfernt. Gothic und deine Spielstände sind unverändert. | Мод удалён. Gothic и ваши сохранения не изменены. | Мод видалено. Gothic і ваші збереження не змінено.
Mod nie był zainstalowany. | The mod was not installed. | Die Mod war nicht installiert. | Мод не был установлен. | Мод не був встановлений.
Nie wybrano folderu z Gothikiem 1. | No Gothic 1 folder was chosen. | Es wurde kein Gothic-1-Ordner gewählt. | Папка с Gothic 1 не выбрана. | Папку з Gothic 1 не вибрано.
Gra: {0} | Game: {0} | Spiel: {0} | Игра: {0} | Гра: {0}
Mod jest zainstalowany.\n | The mod is installed.\n | Die Mod ist installiert.\n | Мод установлен.\n | Мод встановлено.\n
Mod nie jest zainstalowany.\n | The mod is not installed.\n | Die Mod ist nicht installiert.\n | Мод не установлен.\n | Мод не встановлено.\n
  1 - zainstaluj albo zaktualizuj\n  2 - usuń\n  3 - wyjdź\n |   1 - install or update\n  2 - remove\n  3 - exit\n |   1 - installieren oder aktualisieren\n  2 - entfernen\n  3 - beenden\n |   1 - установить или обновить\n  2 - удалить\n  3 - выйти\n |   1 - встановити або оновити\n  2 - видалити\n  3 - вийти\n
Wpisz numer i naciśnij Enter | Type a number and press Enter | Gib eine Zahl ein und drücke die Eingabetaste | Введите номер и нажмите Enter | Введіть номер і натисніть Enter
Gothic jest włączony. Zamknij grę i spróbuj jeszcze raz. | Gothic is running. Close the game and try again. | Gothic läuft noch. Schließe das Spiel und versuche es noch einmal. | Gothic запущена. Закройте игру и попробуйте ещё раз. | Gothic запущено. Закрийте гру й спробуйте ще раз.
Nic nie zmieniłem. | Nothing was changed. | Es wurde nichts geändert. | Ничего не изменено. | Нічого не змінено.
Windows nie pozwala zapisać w folderze gry. Kliknij ten plik prawym przyciskiem i wybierz "Uruchom jako administrator". | Windows does not allow writing to the game folder. Right-click this file and choose "Run as administrator". | Windows erlaubt kein Schreiben im Spielordner. Rechtsklick auf diese Datei, dann "Als Administrator ausführen". | Windows не разрешает запись в папку игры. Щёлкните по этому файлу правой кнопкой и выберите "Запуск от имени администратора". | Windows не дозволяє запис у папку гри. Клацніть цей файл правою кнопкою й виберіть "Запуск від імені адміністратора".
'@ -split "`r?`n" | ForEach-Object{ $a=$_ -split ' \| '; $TL[$a[0]]=$a }
$J=[array]::IndexOf(@('pl','en','de','ru','uk'),$(if($env:BOB_JEZYK){$env:BOB_JEZYK}else{(Get-UICulture).TwoLetterISOLanguageName})); if($J -lt 0){ $J=1 }; $env:BOB_JEZ="$J"
function T($k){ $x=$k; if($TL.ContainsKey($k)){ $x=$TL[$k][$J] }; $x=$x.Replace('\n',"`n"); if($args.Count){ $x -f $args }else{ $x } }
$nazwa='Bitwa o Barierę'; $tu=Split-Path $env:BOB_PLIK; $pliki=Join-Path $tu 'pliki'; $prog=Join-Path $tu 'program'; $cicho=$env:BOB_CICHO -ne ''
$nasze='Data\GothicRTS.mod','system\GothicRTS.flt','system\GothicRTS.ico','system\GothicRTS.ini','system\GothicRTS_ust.ini','system\GothicRTS_opcje.ini','system\GothicRTS.log','Bitwa o Bariere.bat','Usun Bitwa o Bariere.bat','Muzyka RTS\Jak dodac muzyke.txt'
function Test-Gra($p){ $p -and (Test-Path -LiteralPath (Join-Path $p 'system\GothicMod.exe')) }
function Find-Gra{
  if($env:BOB_GRA){ if(Test-Gra $env:BOB_GRA){return $env:BOB_GRA}; return }
  if(Test-Gra $tu){ return $tu }
  $s=@(); foreach($k in 'HKCU:\Software\Valve\Steam','HKLM:\SOFTWARE\WOW6432Node\Valve\Steam'){ $v=Get-ItemProperty $k -ErrorAction SilentlyContinue; if($v){ $s+=$v.SteamPath,$v.InstallPath } }
  foreach($d in @($s|Where-Object{$_})){ $f=Join-Path $d 'steamapps\libraryfolders.vdf'; if(Test-Path -LiteralPath $f){ $s+=[regex]::Matches([IO.File]::ReadAllText($f),'"path"\s+"([^"]+)"')|ForEach-Object{$_.Groups[1].Value.Replace('\\','\')} } }
  foreach($d in $s|Where-Object{$_}){ $g=Join-Path $d 'steamapps\common\Gothic'; if(Test-Gra $g){ return (Get-Item -LiteralPath $g).FullName } }
  Write-Host (T 'Nie znalazłem Gothica 1 w Steamie. Wskaż jego folder (ten, w którym są Data i system).')
  Add-Type -AssemblyName System.Windows.Forms; $o=New-Object Windows.Forms.FolderBrowserDialog; $o.Description=(T 'Wskaż folder Gothica 1')
  if($o.ShowDialog() -eq 'OK'){ if(Test-Gra $o.SelectedPath){ return $o.SelectedPath }; Write-Host (T 'W tym folderze nie ma pliku system\GothicMod.exe.') }
}
# nazwa skrotu bez polskich liter: Windows nie zapisze skrotu z litera spoza jezyka systemu
function Get-Pulpity{
  if($env:BOB_PULPIT){ return $env:BOB_PULPIT }
  $d=@([Environment]::GetFolderPath('Desktop')); try{ $o=Get-CimInstance Win32_Process -Filter "Name='explorer.exe'"|Select-Object -First 1; $sid=(Invoke-CimMethod $o -MethodName GetOwnerSid).Sid
    if($sid -and $sid -ne [Security.Principal.WindowsIdentity]::GetCurrent().User.Value){ $d=@([Environment]::GetFolderPath('CommonDesktopDirectory'))+$d } }catch{} # instalator jako inny uzytkownik (administrator)
  $d|Where-Object{$_}
}
function New-Skrot($g){
  foreach($d in @(Get-Pulpity)){ $k=Join-Path $d 'Bitwa o Bariere.lnk'
    try{ $s=(New-Object -ComObject WScript.Shell).CreateShortcut($k); $s.TargetPath="$g\system\GothicMod.exe"; $s.Arguments='-game:GothicRTS.ini -ini:GothicRTS_ust.ini'; $s.WorkingDirectory="$g\system"; $s.IconLocation="$g\system\GothicRTS.ico,0"; $s.Save()
      if(Test-Path -LiteralPath $k){ $st=Join-Path $d "$nazwa.lnk"; if(Test-Path -LiteralPath $st){ Remove-Item -LiteralPath $st -Force -ErrorAction SilentlyContinue }; return $k } }catch{} }
}
# uruchomiony bez folderu "pliki", np. prosto z okna archiwum: szuka pobranego zipa i sam go rozpakowuje
function Open-Paczka{
  Add-Type -AssemblyName System.IO.Compression.FileSystem
  $m=@($env:BOB_SZUKAJ); if(-not $env:BOB_SZUKAJ){ $m=@($tu,(Split-Path $tu),(Join-Path $env:USERPROFILE 'Downloads'),[Environment]::GetFolderPath('Desktop'),[Environment]::GetFolderPath('MyDocuments')); try{ $m+=(New-Object -ComObject Shell.Application).Namespace('shell:Downloads').Self.Path }catch{} }
  $z=@($m|Where-Object{$_ -and (Test-Path -LiteralPath $_)}|Select-Object -Unique|ForEach-Object{ Get-ChildItem -LiteralPath $_ -Filter 'Bitwa*Barier*.zip' -File -ErrorAction SilentlyContinue }|Sort-Object LastWriteTime -Descending)
  foreach($f in $z){ $a=$null; try{ $a=[IO.Compression.ZipFile]::OpenRead($f.FullName); if(-not $a.GetEntry('pliki/Data/GothicRTS.mod') -and -not $a.GetEntry('program/skladaj.py')){ continue }
      Write-Host (T 'Archiwum nie było rozpakowane, więc rozpakowuję je sam: {0}' $f.FullName); $script:tymcz=Join-Path $env:TEMP ('BitwaOBariere_'+[guid]::NewGuid().ToString('N')); [IO.Compression.ZipFileExtensions]::ExtractToDirectory($a,$script:tymcz); $script:pliki=Join-Path $script:tymcz 'pliki'; $script:prog=Join-Path $script:tymcz 'program'; return
    }catch{ Write-Host (T 'Nie udało się rozpakować: {0}' $f.FullName) }finally{ if($a){ $a.Dispose() } } }
}
function Stop-Tu($kod){ foreach($d in $script:tymcz,$script:skl){ if($d -and (Test-Path -LiteralPath $d)){ Remove-Item -LiteralPath $d -Recurse -Force -ErrorAction SilentlyContinue } }; if(-not $cicho){ [void](Read-Host (T '\nNaciśnij Enter, aby zamknąć okno')) }; exit $kod }
function Test-Mod{ Test-Path -LiteralPath (Join-Path $pliki 'Data\GothicRTS.mod') }
function Test-Prog{ Test-Path -LiteralPath (Join-Path $prog 'skladaj.py') }
# paczka bez plikow gry: sklada moda z plikow Gothica gracza w folderze tymczasowym
function Build-Mod($g){
  if((Get-Item -LiteralPath "$g\system\GothicMod.exe").Length -ne 8518352){ throw (T 'To inna wersja Gothica niż ta ze Steama (1.08k_mod), mod się w niej nie uruchomi. Niczego nie zmieniłem.') }
  $script:skl=Join-Path $env:TEMP ('BitwaOBariere_'+[guid]::NewGuid().ToString('N')); New-Item -ItemType Directory -Force $script:skl|Out-Null
  & (Join-Path $prog 'python\python.exe') -E -s (Join-Path $prog 'skladaj.py') $g $script:skl; $k=$LASTEXITCODE
  $l=Join-Path $env:TEMP 'BitwaOBariere_log.txt'; if(Test-Path -LiteralPath "$script:skl\skladanie.log"){ Copy-Item -LiteralPath "$script:skl\skladanie.log" $l -Force }
  $script:pliki=Join-Path $script:skl 'pliki'; if($k -ne 0){ throw (T '\nMOD NIE ZOSTAŁ ZAINSTALOWANY. Gothic jest nietknięty.\nSzczegóły dla autora: {0}' $l) }
}
function Clear-Modele($g){ foreach($d in "$g\_work\DATA\MESHES\_compiled","$g\_work\DATA\MESHES"){ if(Test-Path -LiteralPath $d){ Get-ChildItem -LiteralPath $d -Filter 'RTS_*' -File|Remove-Item -Force } } } # modele przeliczone przez gre
function Install-Mod($g){
  if(-not(Test-Mod) -and -not(Test-Prog)){ Open-Paczka }
  if(-not(Test-Mod) -and (Test-Prog)){ Build-Mod $g }
  if(-not(Test-Path -LiteralPath (Join-Path $pliki 'Data\GothicRTS.mod')) -and (Test-Path -LiteralPath (Join-Path $tu 'BUDOWANIE.md'))){ throw (T 'MOD NIE ZOSTAŁ ZAINSTALOWANY: to jest sam kod źródłowy z GitHuba, bez plików moda.\n\n  Rozpakowanie nic tu nie da. Pobierz plik "Bitwa-o-Bariere-...-instalator.zip" ze strony:\n  {0}\n  Kto umie budować z kodu, znajdzie opis w pliku BUDOWANIE.md.' 'https://github.com/ZolaGorgon97/Gothic-1-Bitwa-o-Bariere/releases/latest') }
  if(-not(Test-Path -LiteralPath (Join-Path $pliki 'Data\GothicRTS.mod'))){ throw (T 'MOD NIE ZOSTAŁ ZAINSTALOWANY: archiwum nie jest rozpakowane.\n\n  1. Zamknij to okno.\n  2. Kliknij pobrany plik zip prawym przyciskiem i wybierz "Wyodrębnij wszystkie...".\n  3. Otwórz nowy folder i uruchom w nim "Instaluj lub usun mod.bat".') }
  if((Get-Item -LiteralPath "$g\system\GothicMod.exe").Length -ne 8518352){ Write-Host (T 'Uwaga: to inna wersja Gothica niż ta ze Steama (1.08k_mod). Mod się w niej nie uruchomi, ale sama gra dalej będzie działać.') -ForegroundColor Yellow }
  Clear-Modele $g; Write-Host (T 'Kopiuję pliki...'); New-Item -ItemType Directory -Force "$g\Muzyka RTS"|Out-Null
  Get-ChildItem -LiteralPath $pliki -Recurse -File|ForEach-Object{ Copy-Item -LiteralPath $_.FullName -Destination (Join-Path $g $_.FullName.Substring($pliki.Length+1)) -Force }
  $e=Get-CimInstance Win32_VideoController|Where-Object{$_.CurrentHorizontalResolution -ge 1024 -and $_.CurrentVerticalResolution -ge 720}|Select-Object -First 1
  if($e){ $u="$g\system\GothicRTS_ust.ini"; $l=[Text.Encoding]::GetEncoding(28591); $t=[IO.File]::ReadAllText($u,$l); $t=$t -replace '(?m)^zVidResFullscreenX=\d+',"zVidResFullscreenX=$($e.CurrentHorizontalResolution)" -replace '(?m)^zVidResFullscreenY=\d+',"zVidResFullscreenY=$($e.CurrentVerticalResolution)"; [IO.File]::WriteAllText($u,$t,$l) }
  if($env:BOB_CICHO -eq 'bezskrotu'){ Write-Host (T 'Gotowe.') -ForegroundColor Green; return }
  $k=New-Skrot $g
  if($k){ Write-Host (T 'Gotowe. Uruchom grę skrótem "Bitwa o Bariere" na pulpicie.\nSkrót: {0}' $k) -ForegroundColor Green }
  else{ Write-Host (T 'Mod jest zainstalowany, ale Windows nie pozwolił zrobić skrótu na pulpicie.') -ForegroundColor Yellow; Write-Host (T 'Uruchom grę plikiem:\n{0}\Bitwa o Bariere.bat' $g); if(-not $cicho){ Start-Process explorer.exe "/select,`"$g\Bitwa o Bariere.bat`"" } }
}
function Remove-Mod($g){
  Clear-Modele $g
  $n=0; foreach($p in $nasze){ $f=Join-Path $g $p; if(Test-Path -LiteralPath $f){ Remove-Item -LiteralPath $f -Force; $n++ } }
  $f=Join-Path $g 'system\GothicRTS_yt'; if(Test-Path -LiteralPath $f){ Remove-Item -LiteralPath $f -Recurse -Force -ErrorAction SilentlyContinue }
  $m="$g\Muzyka RTS"; if(Test-Path -LiteralPath $m){ if(@(Get-ChildItem -LiteralPath $m -Force).Count){ Write-Host (T 'Twoja muzyka została w folderze: {0}' $m) }else{ Remove-Item -LiteralPath $m } }
  if($env:BOB_CICHO -ne 'bezskrotu'){ foreach($d in @(Get-Pulpity)){ foreach($ns in 'Bitwa o Bariere',$nazwa){ $k=Join-Path $d "$ns.lnk"; if(Test-Path -LiteralPath $k){ try{ if((New-Object -ComObject WScript.Shell).CreateShortcut($k).TargetPath -eq "$g\system\GothicMod.exe"){ Remove-Item -LiteralPath $k } }catch{ Write-Host (T 'Skrót usuń sam: {0}' $k) } } } } }
  if($n){ Write-Host (T 'Mod usunięty. Gothic i jego zapisy są nietknięte.') -ForegroundColor Green }else{ Write-Host (T 'Mod nie był zainstalowany.') }
}
try{
  Write-Host "`n  $(T 'BITWA O BARIERĘ')`n  $(T 'mod do Gothica 1')`n"; $g=Find-Gra; if(-not $g){ throw (T 'Nie wybrano folderu z Gothikiem 1.') }
  $g=$g.TrimEnd('\'); Write-Host (T 'Gra: {0}' $g); Write-Host $(if(Test-Path -LiteralPath "$g\system\GothicRTS.flt"){(T 'Mod jest zainstalowany.\n')}else{(T 'Mod nie jest zainstalowany.\n')})
  $co=$env:BOB_CO; if(-not $co){ Write-Host (T '  1 - zainstaluj albo zaktualizuj\n  2 - usuń\n  3 - wyjdź\n'); $co=@{'1'='instaluj';'2'='usun'}[(Read-Host (T 'Wpisz numer i naciśnij Enter')).Trim()] }
  if($co -in 'instaluj','usun' -and (Get-Process GothicMod -ErrorAction SilentlyContinue)){ throw (T 'Gothic jest włączony. Zamknij grę i spróbuj jeszcze raz.') }
  if($co -eq 'instaluj'){ Install-Mod $g }elseif($co -eq 'usun'){ Remove-Mod $g }else{ Write-Host (T 'Nic nie zmieniłem.') }
  Stop-Tu 0
}catch [UnauthorizedAccessException]{ Write-Host (T 'Windows nie pozwala zapisać w folderze gry. Kliknij ten plik prawym przyciskiem i wybierz "Uruchom jako administrator".') -ForegroundColor Red; Stop-Tu 1 }
catch{ Write-Host $_.Exception.Message -ForegroundColor Red; Stop-Tu 1 }
