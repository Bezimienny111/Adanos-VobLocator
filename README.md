# Adanos VobLocator

Wymagane są **Adanos Core 0.1.0** z API 1 i Adanos 1.3.1 (1e5bb572) na Windows x64. ReShade instalujesz raz z Core. Pozostałe moduły są opcjonalne.

## Instalacja i obsługa

Przy zamkniętej grze rozpakuj wydanie ZIP obok `adanos.exe`. Sprawdź obecność `AdanosPlugins\VobLocator.dll`. Ustawienia otworzysz klawiszem **F6**. Zmiany trafiają do `VobLocator.ini` obok pliku gry. Wzór `.ini.example` można zostawić bez zmian.

**Y** przełącza ikony w świecie. **Shift + −** i **Shift + =** zmieniają zasięg. W F6 ustawisz m.in. kategorie, ramki, zasłanianie, położenie ikon przeciwników i filtrowanie opróżnionych ciał.

Po pierwszej instalacji i zmianie modów przygotuj lokalny indeks poleceniem `Prepare-Index.cmd` z Core. Widoczność za przeszkodami jest przybliżona.

Aby wyłączyć wtyczkę, po zamknięciu gry dodaj końcówkę `.off` do nazwy DLL. W razie problemów sprawdź wpis VobLocator w `AdanosPlugins.log`.

## Budowanie

Pobierz SDK z wydania Core 0.1.0 albo umieść repozytorium Adanos-Core obok tego projektu. W PowerShell uruchom `.\build.ps1` lub `.\release.ps1`. Jeżeli używasz rozpakowanego SDK, dodaj `-Sdk 'ścieżka\sdk'`. Wymagany jest MSVC 2022 x64 z Windows SDK. Paczka trafia do `dist`.
