# Adanos VobLocator 0.1.5

[Polski](#polski) · [English](#english)

## Polski

**Wersja 0.1.5 z Core 0.1.25** poprawia rozpoznawanie zwłok, które mogły otrzymywać znacznik żywego NPC. W F6 możesz ukryć opróżnione ciała. Licznik zasięgu i znaczników układa się razem z FPS, tytułem zadania i statusem AutoLoot. Ramki tych napisów przełączysz w **F6 → Core → Ramki napisów HUD**.

Luźne przedmioty mają ikony. Eksperymentalny złoty obrys jest wyłączony. W standardowej wersji opcja jest ukryta w F6, a wpis `LooseItemStyle` w INI jest pomijany.

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

[**🐞 Zgłoś błąd na Discordzie**](https://discord.gg/hP2g4MQS5T) · Podaj nazwę wtyczki i numery wersji gry, Core oraz wtyczki. Opisz, jak odtworzyć problem.

W Core 0.1.25 licznik w rogu pokazuje też etap skanowania przy starcie. Po wczytaniu danych ponownie pokazuje zasięg i liczbę znaczników.

Jeśli widzisz HP postaci bez jej znacznika, zaktualizuj Core do 0.1.25 i sprawdź w F6 zasięg, kategorie NPC oraz zasłanianie.

W **F6** kliknij **Auto**, **PL** lub **EN** w nagłówku dowolnej zakładki. Core 0.1.25 od razu zmieni język wtyczek i zapisze wybór w `AdanosCore.ini`. Tryb Auto korzysta z języka tekstów gry.

Do tej wersji zalecamy **Adanos Core 0.1.25** z API 1 i Adanos 1.3.1 (1e5bb572) na Windows x64. ReShade instalujesz raz z Core. Pozostałe moduły są opcjonalne.

## Ramki ikon w wersji 0.1.3

W **F6 → VobLocator → Ramki żywych NPC** włączysz obramowanie neutralnych i nierozpoznanych postaci, przyjaciół, drużyny, nieprzychylnych i wrogów. Zwłoki zachowują symbol czaszki. Widoczność poszczególnych grup zależy od filtrów.

Z Core 0.1.18 w **Styl ramek** wybierzesz **Klasyczne**, **Cienkie** lub **Narożniki**. Cienkie ramki mają lekkie przyciemnienie tła. Narożniki pozostawiają środek przezroczysty. Oba warianty zachowują kolor grupy NPC, a dla przedmiotów używają złotego obrysu. Ramki przedmiotów włącza się osobno. Na skrzyniach w świecie gry wybrany styl zachowuje kolor rodzaju skrzyni lub zamka. Działa również po wyłączeniu ikon ekwipunku. Oznaczenia na mapie pozostają bez zmian.

Opcja `FrameStyle` w sekcji `[Main]` pliku `VobLocator.ini` przyjmuje 0 (klasyczne), 1 (cienkie, domyślne) lub 2 (narożniki). Starszy Core wyświetla klasyczne ramki.

## Płynność ikon

Wersja 0.1.1 z Core 0.1.15 korzysta z bieżącej kamery podczas wyświetlania każdej klatki DirectX 12. W **F6 → VobLocator → Odświeżanie ikon** wybierz **Kamera** (`CameraSync=1`). Opcja **Monitor** pozwala porównać zachowanie ze starszym sposobem rysowania. Starsze wydania Core obsługują dotychczasowe rysowanie.

## Instalacja i obsługa

Przy zamkniętej grze rozpakuj wydanie ZIP obok `adanos.exe`. Sprawdź obecność `AdanosPlugins\VobLocator.dll`. Ustawienia otworzysz klawiszem **F6**. Zmiany trafiają do `VobLocator.ini` obok pliku gry. Wzór `.ini.example` można zostawić bez zmian.

**Y** przełącza ikony w świecie. **Shift + −** i **Shift + =** zmieniają zasięg. W F6 ustawisz m.in. kategorie, ramki, zasłanianie, położenie ikon przeciwników i filtrowanie opróżnionych ciał.

Core odczytuje archiwa gry i modów przy każdym uruchomieniu. VobLocator działa bez ItemMapy, Pythona i `VobLocator.dat`. Zasłanianie przez budynki jest przybliżone. Przy braku obrazu przedmiotu zobaczysz symbol kategorii. W starszych wersjach Core pełna obsługa wymagała `Prepare-Index.cmd`.

Aby wyłączyć wtyczkę, po zamknięciu gry dodaj końcówkę `.off` do nazwy DLL. W razie problemów sprawdź wpis VobLocator w `AdanosPlugins.log`.

## Budowanie

Pobierz SDK z wydania Core 0.1.25 albo umieść repozytorium Adanos-Core obok tego projektu. W PowerShell uruchom `.\build.ps1` lub `.\release.ps1`. Jeżeli używasz rozpakowanego SDK, dodaj `-Sdk 'ścieżka\sdk'`. Wymagany jest MSVC 2022 x64 z Windows SDK. Paczka trafia do `dist`.

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

## English

**Version 0.1.5 with Core 0.1.25** fixes bodies incorrectly marked as living NPCs. You can hide looted bodies in F6. Range and marker count stack with FPS, tracked quest and AutoLoot status. Toggle their frames under **F6 → Core → HUD text frames**.

Loose items use icons. Experimental gold outlines are disabled. Standard builds hide the F6 option and ignore the `LooseItemStyle` INI entry.

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

[**🐞 Report a bug on Discord**](https://discord.gg/hP2g4MQS5T) · Include your Adanos and Core versions, the plugin name and version, and steps to reproduce the issue.

In Core 0.1.25 the corner counter also shows the current scan stage at startup. Once ready, it shows the range and marker count again.

If a character has a health bar but no marker, update Core to 0.1.25 and check range, NPC categories and occlusion in F6.

Close the game. Install [Adanos Core 0.1.25](https://github.com/Bezimienny111/Adanos-Core) with compatible ReShade on Adanos 1.3.1 (1e5bb572), Windows x64. Keep any existing ReShade files. Place `AdanosPlugins/VobLocator.dll` in the folder containing `adanos.exe` and start the game normally. F6 saves changes to `VobLocator.ini` beside the executable.

In **F6**, click **Auto**, **PL** or **EN** at the top of any tab. Core switches the plugin language immediately and saves your choice in `AdanosCore.ini`. Auto follows the game text language.

Press **Y** to show or hide world markers. Adjust the range with **Shift + −** and **Shift + =**. In **F6 → VobLocator** choose which items and NPC groups to show. You can hide empty chests and looted bodies, adjust size and opacity, and choose how buildings and characters obscure icons.

**Frame style** offers Classic, Thin and Corners. **Item frames** controls which item categories receive a border. **Frames for living NPCs** enables group colors. Choose **Camera** for updates tied to the current DirectX 12 view or **Display** for monitor-based updates. ItemMap is optional.

To disable the plugin, close the game and append `.off` to the DLL name. For a source build, place the Adanos-Core repository beside this project and run `.\build.ps1` with Visual Studio 2022 x64 C++ tools and the Windows SDK installed.

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

## Licencja / License

Własny kod projektu udostępniamy na [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-VobLocator/blob/main/LICENSE). [Kod źródłowy](https://github.com/Bezimienny111/Adanos-VobLocator) jest dostępny na GitHubie. Wybierz tag zgodny z numerem wydania.

Original project code is licensed under the [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-VobLocator/blob/main/LICENSE). Get the [source code](https://github.com/Bezimienny111/Adanos-VobLocator) from the tag matching your release.
