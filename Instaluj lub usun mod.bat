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
$nazwa='Bitwa o Barierę'; $tu=Split-Path $env:BOB_PLIK; $pliki=Join-Path $tu 'pliki'; $prog=Join-Path $tu 'program'; $cicho=$env:BOB_CICHO -ne ''
$nasze='Data\GothicRTS.mod','system\GothicRTS.flt','system\GothicRTS.ico','system\GothicRTS.ini','system\GothicRTS_ust.ini','system\GothicRTS_opcje.ini','system\GothicRTS.log','Bitwa o Bariere.bat','Usun Bitwa o Bariere.bat','Muzyka RTS\Jak dodac muzyke.txt'
function Test-Gra($p){ $p -and (Test-Path -LiteralPath (Join-Path $p 'system\GothicMod.exe')) }
function Find-Gra{
  if($env:BOB_GRA){ if(Test-Gra $env:BOB_GRA){return $env:BOB_GRA}; return }
  if(Test-Gra $tu){ return $tu }
  $s=@(); foreach($k in 'HKCU:\Software\Valve\Steam','HKLM:\SOFTWARE\WOW6432Node\Valve\Steam'){ $v=Get-ItemProperty $k -ErrorAction SilentlyContinue; if($v){ $s+=$v.SteamPath,$v.InstallPath } }
  foreach($d in @($s|Where-Object{$_})){ $f=Join-Path $d 'steamapps\libraryfolders.vdf'; if(Test-Path -LiteralPath $f){ $s+=[regex]::Matches([IO.File]::ReadAllText($f),'"path"\s+"([^"]+)"')|ForEach-Object{$_.Groups[1].Value.Replace('\\','\')} } }
  foreach($d in $s|Where-Object{$_}){ $g=Join-Path $d 'steamapps\common\Gothic'; if(Test-Gra $g){ return (Get-Item -LiteralPath $g).FullName } }
  Write-Host 'Nie znalazłem Gothica 1 w Steamie. Wskaż jego folder (ten, w którym są Data i system).'
  Add-Type -AssemblyName System.Windows.Forms; $o=New-Object Windows.Forms.FolderBrowserDialog; $o.Description='Wskaż folder Gothica 1'
  if($o.ShowDialog() -eq 'OK'){ if(Test-Gra $o.SelectedPath){ return $o.SelectedPath }; Write-Host 'W tym folderze nie ma pliku system\GothicMod.exe.' }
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
      Write-Host "Archiwum nie było rozpakowane, więc rozpakowuję je sam: $($f.FullName)"; $script:tymcz=Join-Path $env:TEMP ('BitwaOBariere_'+[guid]::NewGuid().ToString('N')); [IO.Compression.ZipFileExtensions]::ExtractToDirectory($a,$script:tymcz); $script:pliki=Join-Path $script:tymcz 'pliki'; $script:prog=Join-Path $script:tymcz 'program'; return
    }catch{ Write-Host "Nie udało się rozpakować: $($f.FullName)" }finally{ if($a){ $a.Dispose() } } }
}
function Stop-Tu($kod){ foreach($d in $script:tymcz,$script:skl){ if($d -and (Test-Path -LiteralPath $d)){ Remove-Item -LiteralPath $d -Recurse -Force -ErrorAction SilentlyContinue } }; if(-not $cicho){ [void](Read-Host "`nNaciśnij Enter, aby zamknąć okno") }; exit $kod }
function Test-Mod{ Test-Path -LiteralPath (Join-Path $pliki 'Data\GothicRTS.mod') }
function Test-Prog{ Test-Path -LiteralPath (Join-Path $prog 'skladaj.py') }
# paczka bez plikow gry: sklada moda z plikow Gothica gracza w folderze tymczasowym
function Build-Mod($g){
  if((Get-Item -LiteralPath "$g\system\GothicMod.exe").Length -ne 8518352){ throw 'To inna wersja Gothica niż ta ze Steama (1.08k_mod), mod się w niej nie uruchomi. Niczego nie zmieniłem.' }
  $script:skl=Join-Path $env:TEMP ('BitwaOBariere_'+[guid]::NewGuid().ToString('N')); New-Item -ItemType Directory -Force $script:skl|Out-Null
  & (Join-Path $prog 'python\python.exe') -E -s (Join-Path $prog 'skladaj.py') $g $script:skl; $k=$LASTEXITCODE
  $l=Join-Path $env:TEMP 'BitwaOBariere_log.txt'; if(Test-Path -LiteralPath "$script:skl\skladanie.log"){ Copy-Item -LiteralPath "$script:skl\skladanie.log" $l -Force }
  $script:pliki=Join-Path $script:skl 'pliki'; if($k -ne 0){ throw "`nMOD NIE ZOSTAŁ ZAINSTALOWANY. Gothic jest nietknięty.`nSzczegóły dla autora: $l" }
}
function Clear-Modele($g){ foreach($d in "$g\_work\DATA\MESHES\_compiled","$g\_work\DATA\MESHES"){ if(Test-Path -LiteralPath $d){ Get-ChildItem -LiteralPath $d -Filter 'RTS_*' -File|Remove-Item -Force } } } # modele przeliczone przez gre
function Install-Mod($g){
  if(-not(Test-Mod) -and -not(Test-Prog)){ Open-Paczka }
  if(-not(Test-Mod) -and (Test-Prog)){ Build-Mod $g }
  if(-not(Test-Path -LiteralPath (Join-Path $pliki 'Data\GothicRTS.mod')) -and (Test-Path -LiteralPath (Join-Path $tu 'BUDOWANIE.md'))){ throw "MOD NIE ZOSTAŁ ZAINSTALOWANY: to jest sam kod źródłowy z GitHuba, bez plików moda.`n`n  Rozpakowanie nic tu nie da. Pobierz plik `"Bitwa-o-Bariere-...-instalator.zip`" ze strony:`n  https://github.com/ZolaGorgon97/Gothic-1-Bitwa-o-Bariere/releases/latest`n  Kto umie budować z kodu, znajdzie opis w pliku BUDOWANIE.md." }
  if(-not(Test-Path -LiteralPath (Join-Path $pliki 'Data\GothicRTS.mod'))){ throw "MOD NIE ZOSTAŁ ZAINSTALOWANY: archiwum nie jest rozpakowane.`n`n  1. Zamknij to okno.`n  2. Kliknij pobrany plik zip prawym przyciskiem i wybierz `"Wyodrębnij wszystkie...`".`n  3. Otwórz nowy folder i uruchom w nim `"Instaluj lub usun mod.bat`"." }
  if((Get-Item -LiteralPath "$g\system\GothicMod.exe").Length -ne 8518352){ Write-Host 'Uwaga: to inna wersja Gothica niż ta ze Steama (1.08k_mod). Mod się w niej nie uruchomi, ale sama gra dalej będzie działać.' -ForegroundColor Yellow }
  Clear-Modele $g; Write-Host 'Kopiuję pliki...'; New-Item -ItemType Directory -Force "$g\Muzyka RTS"|Out-Null
  Get-ChildItem -LiteralPath $pliki -Recurse -File|ForEach-Object{ Copy-Item -LiteralPath $_.FullName -Destination (Join-Path $g $_.FullName.Substring($pliki.Length+1)) -Force }
  $e=Get-CimInstance Win32_VideoController|Where-Object{$_.CurrentHorizontalResolution -ge 1024 -and $_.CurrentVerticalResolution -ge 720}|Select-Object -First 1
  if($e){ $u="$g\system\GothicRTS_ust.ini"; $l=[Text.Encoding]::GetEncoding(28591); $t=[IO.File]::ReadAllText($u,$l); $t=$t -replace '(?m)^zVidResFullscreenX=\d+',"zVidResFullscreenX=$($e.CurrentHorizontalResolution)" -replace '(?m)^zVidResFullscreenY=\d+',"zVidResFullscreenY=$($e.CurrentVerticalResolution)"; [IO.File]::WriteAllText($u,$t,$l) }
  if($env:BOB_CICHO -eq 'bezskrotu'){ Write-Host 'Gotowe.' -ForegroundColor Green; return }
  $k=New-Skrot $g
  if($k){ Write-Host "Gotowe. Uruchom grę skrótem `"Bitwa o Bariere`" na pulpicie.`nSkrót: $k" -ForegroundColor Green }
  else{ Write-Host 'Mod jest zainstalowany, ale Windows nie pozwolił zrobić skrótu na pulpicie.' -ForegroundColor Yellow; Write-Host "Uruchom grę plikiem:`n$g\Bitwa o Bariere.bat"; if(-not $cicho){ Start-Process explorer.exe "/select,`"$g\Bitwa o Bariere.bat`"" } }
}
function Remove-Mod($g){
  Clear-Modele $g
  $n=0; foreach($p in $nasze){ $f=Join-Path $g $p; if(Test-Path -LiteralPath $f){ Remove-Item -LiteralPath $f -Force; $n++ } }
  $f=Join-Path $g 'system\GothicRTS_yt'; if(Test-Path -LiteralPath $f){ Remove-Item -LiteralPath $f -Recurse -Force -ErrorAction SilentlyContinue }
  $m="$g\Muzyka RTS"; if(Test-Path -LiteralPath $m){ if(@(Get-ChildItem -LiteralPath $m -Force).Count){ Write-Host "Twoja muzyka została w folderze: $m" }else{ Remove-Item -LiteralPath $m } }
  if($env:BOB_CICHO -ne 'bezskrotu'){ foreach($d in @(Get-Pulpity)){ foreach($n in 'Bitwa o Bariere',$nazwa){ $k=Join-Path $d "$n.lnk"; if(Test-Path -LiteralPath $k){ try{ if((New-Object -ComObject WScript.Shell).CreateShortcut($k).TargetPath -eq "$g\system\GothicMod.exe"){ Remove-Item -LiteralPath $k } }catch{ Write-Host "Skrót usuń sam: $k" } } } } }
  if($n){ Write-Host 'Mod usunięty. Gothic i jego zapisy są nietknięte.' -ForegroundColor Green }else{ Write-Host 'Mod nie był zainstalowany.' }
}
try{
  Write-Host "`n  BITWA O BARIERĘ`n  mod do Gothica 1`n"; $g=Find-Gra; if(-not $g){ throw 'Nie wybrano folderu z Gothikiem 1.' }
  $g=$g.TrimEnd('\'); Write-Host "Gra: $g"; Write-Host $(if(Test-Path -LiteralPath "$g\system\GothicRTS.flt"){"Mod jest zainstalowany.`n"}else{"Mod nie jest zainstalowany.`n"})
  $co=$env:BOB_CO; if(-not $co){ Write-Host "  1 - zainstaluj albo zaktualizuj`n  2 - usuń`n  3 - wyjdź`n"; $co=@{'1'='instaluj';'2'='usun'}[(Read-Host 'Wpisz numer i naciśnij Enter').Trim()] }
  if($co -in 'instaluj','usun' -and (Get-Process GothicMod -ErrorAction SilentlyContinue)){ throw 'Gothic jest włączony. Zamknij grę i spróbuj jeszcze raz.' }
  if($co -eq 'instaluj'){ Install-Mod $g }elseif($co -eq 'usun'){ Remove-Mod $g }else{ Write-Host 'Nic nie zmieniłem.' }
  Stop-Tu 0
}catch [UnauthorizedAccessException]{ Write-Host 'Windows nie pozwala zapisać w folderze gry. Kliknij ten plik prawym przyciskiem i wybierz "Uruchom jako administrator".' -ForegroundColor Red; Stop-Tu 1 }
catch{ Write-Host $_.Exception.Message -ForegroundColor Red; Stop-Tu 1 }
