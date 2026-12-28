# napisy skladaj.py: polski, angielski, niemiecki, rosyjski, ukrainski; jezyk wybiera "Instaluj lub usun mod.bat" (BOB_JEZ)
import os
N=[
 ('W folderze gry brakuje pliku %s.\nW Steamie wybierz: Gothic > Właściwości > Zainstalowane pliki > Sprawdź spójność plików gry.', 'The file %s is missing from the game folder.\nIn Steam choose: Gothic > Properties > Installed Files > Verify integrity of game files.', 'Im Spielordner fehlt die Datei %s.\nWähle in Steam: Gothic > Eigenschaften > Installierte Dateien > Dateien auf Fehler überprüfen.', 'В папке игры нет файла %s.\nВ Steam выберите: Gothic > Свойства > Установленные файлы > Проверить целостность файлов игры.', 'У папці гри немає файлу %s.\nУ Steam виберіть: Gothic > Властивості > Інстальовані файли > Перевірити цілісність файлів гри.'),
 ('Uruchom najpierw raz zwykłego Gothica i zamknij go, a potem spróbuj jeszcze raz.', 'Start the regular Gothic once, close it, and then try again.', 'Starte zuerst einmal das normale Gothic, beende es und versuche es dann noch einmal.', 'Сначала один раз запустите обычную Gothic, закройте её и попробуйте ещё раз.', 'Спочатку один раз запустіть звичайну Gothic, закрийте її та спробуйте ще раз.'),
 ('W Windowsie brakuje czcionki %s.', 'The font %s is missing from Windows.', 'In Windows fehlt die Schriftart %s.', 'В Windows нет шрифта %s.', 'У Windows немає шрифту %s.'),
 ('Za mało miejsca na dysku z plikami tymczasowymi. Potrzeba 1,5 GB.', 'Not enough space on the drive with temporary files. 1.5 GB is needed.', 'Zu wenig Platz auf dem Laufwerk mit den temporären Dateien. Benötigt werden 1,5 GB.', 'Не хватает места на диске с временными файлами. Нужно 1,5 ГБ.', 'Замало місця на диску з тимчасовими файлами. Потрібно 1,5 ГБ.'),
 ('Składam moda z plików Twojego Gothica. Potrwa to kilka minut, nie zamykaj okna.', 'Building the mod from your Gothic files. This takes a few minutes, do not close the window.', 'Die Mod wird aus deinen Gothic-Dateien zusammengebaut. Das dauert einige Minuten, bitte das Fenster nicht schließen.', 'Собираю мод из файлов вашей Gothic. Это займёт несколько минут, не закрывайте окно.', 'Збираю мод із файлів вашої Gothic. Це триватиме кілька хвилин, не закривайте вікно.'),
 ('Nie udało się: %s.\n%s', 'This step failed: %s.\n%s', 'Fehlgeschlagen: %s.\n%s', 'Не удалось: %s.\n%s', 'Не вдалося: %s.\n%s'),
 ('brak opisu błędu', 'no error description', 'keine Fehlerbeschreibung', 'нет описания ошибки', 'немає опису помилки'),
 ('Przerwane.', 'Cancelled.', 'Abgebrochen.', 'Прервано.', 'Перервано.'),
 ('Uwaga: Twój Gothic ma inną czcionkę, napisy mogą wyglądać gorzej.', 'Note: your Gothic has a different font, so the text may look worse.', 'Hinweis: Dein Gothic hat eine andere Schriftart, die Texte können schlechter aussehen.', 'Внимание: в вашей Gothic другой шрифт, тексты могут выглядеть хуже.', 'Увага: у вашій Gothic інший шрифт, тексти можуть виглядати гірше.'),
 ('Złożony mod jest niepełny, brakuje: %s', 'The built mod is incomplete, missing: %s', 'Die gebaute Mod ist unvollständig, es fehlt: %s', 'Собранный мод неполный, не хватает: %s', 'Зібраний мод неповний, бракує: %s'),
 ('Mod złożony w %d min %d s.', 'Mod built in %d min %d s.', 'Mod gebaut in %d Min. %d Sek.', 'Мод собран за %d мин %d с.', 'Мод зібрано за %d хв %d с.'),
 ('mapa Gothica', 'Gothic world', 'Gothic-Welt', 'мир Gothic', 'світ Gothic'),
 ('miasto orków', 'orc town', 'Orkstadt', 'город орков', 'місто орків'),
 ('obiekty świata', 'world objects', 'Objekte der Welt', 'объекты мира', "об'єкти світу"),
 ('bębny', 'drums', 'Trommeln', 'барабаны', 'барабани'),
 ('kursory i znaki', 'cursors and signs', 'Mauszeiger und Zeichen', 'курсоры и знаки', 'курсори та знаки'),
 ('układ map', 'map layout', 'Aufbau der Karten', 'схема карт', 'схема карт'),
 ('budynki', 'buildings', 'Gebäude', 'здания', 'будівлі'),
 ('katapulty i wieża', 'catapults and tower', 'Katapulte und Turm', 'катапульты и башня', 'катапульти й вежа'),
 ('nowe ikony', 'new icons', 'neue Symbole', 'новые значки', 'нові значки'),
 ('ziemia obozów', 'camp ground', 'Boden der Lager', 'земля лагерей', 'земля таборів'),
 ('banery', 'banners', 'Banner', 'знамёна', 'прапори'),
 ('posterunki', 'outposts', 'Außenposten', 'заставы', 'застави'),
 ('świat, woda i Bariera (najdłuższy krok)', 'world, water and the Barrier (the longest step)', 'Welt, Wasser und Barriere (der längste Schritt)', 'мир, вода и Барьер (самый долгий шаг)', "світ, вода і Бар'єр (найдовший крок)"),
 ('czcionka', 'font', 'Schriftart', 'шрифт', 'шрифт'),
 ('tytuł w menu', 'menu title', 'Titel im Menü', 'заголовок в меню', 'заголовок у меню'),
 ('ikony', 'icons', 'Symbole', 'значки', 'значки'),
 ('ikony budynków i map', 'building and map icons', 'Symbole für Gebäude und Karten', 'значки зданий и карт', 'значки будівель і карт'),
 ('portrety', 'portraits', 'Porträts', 'портреты', 'портрети'),
 ('chodzący Śniący', 'the walking Sleeper', 'der laufende Schläfer', 'идущий Спящий', 'Сплячий, що ходить'),
 ('przewodnicy stad', 'pack leaders', 'Rudelführer', 'вожаки стай', 'ватажки зграй'),
 ('interfejsy frakcji', 'faction interfaces', 'Oberflächen der Fraktionen', 'интерфейсы фракций', 'інтерфейси фракцій'),
 ('tło menu', 'menu background', 'Menühintergrund', 'фон меню', 'тло меню'),
 ('ekran ładowania', 'loading screen', 'Ladebildschirm', 'экран загрузки', 'екран завантаження'),
 ('archiwum moda', 'mod archive', 'Archiv der Mod', 'архив мода', 'архів мода'),
]
try: J=int(os.environ.get('BOB_JEZ','0'))
except ValueError: J=0
_T={n[0]:n for n in N}
def t(k): return _T[k][J if 0<=J<5 else 1] if k in _T else k
