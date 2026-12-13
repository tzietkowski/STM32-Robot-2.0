# STM32 – Etap 0. Audyt środowiska deweloperskiego

**Data pomiaru:** 3 grudnia 2026 r.  
**Katalog roboczy:** %USERPROFILE%<br>
**Cel:** ocena gotowości Windows do nauki Embedded C i STM32 przed pracą nad robotem mobilnym z enkoderami.

## Zakres i interpretacja statusów

- **OK** — potwierdzono obecność lub działanie w zakresie opisanym w tabeli.
- **MISSING** — brak śladów w sprawdzonych miejscach lub brak urządzenia w bieżącym spisie PnP. Prywatne instalacje przenośne poza zakresem pozostają możliwe.
- **WARNING** — znaleziono komponent, ale występuje ograniczenie, rozbieżność lub ryzyko wyboru innej wersji.
- **NOT VERIFIED** — brak wystarczających danych, np. z powodu odmowy dostępu.

Ścieżki skrócono za pomocą oznaczeń **U** = %USERPROFILE%, **IDE** = C:/ST/STM32CubeIDE_2.0.0/STM32CubeIDE, **PIO** = U/.platformio, **ST** = C:/Program Files/STMicroelectronics/STM32Cube, **DS** = C:/Windows/System32/DriverStore/FileRepository. Znak „—” oznacza pole bez zastosowania albo wartość nieustaloną.

Źródła lokalne obejmowały rozwiązywanie poleceń przez PowerShell, rejestr deinstalacji HKLM (64 i 32 bity) oraz próbę odczytu HKCU, pliki i metadane w katalogach instalacji, odczyt wersji CLI i PnpUtil. WMI/CIM zwróciło 0x80041003, a Get-WindowsDriver wymagał podniesienia uprawnień. Zastosowano dane alternatywne. Interfejsów graficznych ani sesji debugowania nie uruchamiano. Jedynym zapisanym plikiem jest ten raport. Zapis w katalogu roboczym zwrócił odmowę dostępu, dlatego plik umieszczono w podkatalogu Documents.

## 1. System operacyjny

| Komponent | Status | Wersja lub parametry | Ścieżka | Wynik weryfikacji i problemy |
| --- | --- | --- | --- | --- |
| Windows | WARNING | 26H2, 10.0.26300.10075, x64/AMD64, EditionID Core | C:/Windows | Numer kompilacji potwierdzony przez cmd /c ver i rejestr. Kompilacja odpowiada generacji Windows 11, pole ProductName nadal zwraca „Windows 10 Home”. CIM nie udostępnił nazwy systemu. |
| Procesor | OK | Intel Core i7-13700H, 20 procesorów logicznych widocznych w sesji | — | Model z klucza HARDWARE i liczba z Environment. Liczby fizycznych rdzeni nie zweryfikowano przez CIM. |
| RAM | OK | 31,70 GiB dostępne dla systemu, 17,70 GiB wolne w chwili pomiaru | — | Pomiar ComputerInfo, odpowiednio 34 038 341 632 i 19 004 497 920 bajtów. |
| Dysk lokalny | OK | C: 952,52 GiB łącznie, 368,56 GiB wolne | C:/ | Odczyt DriveInfo dla dysków typu Fixed. |
| Windows PowerShell | OK | 5.1.26100.10068, Desktop | C:/Windows/System32/WindowsPowerShell/v1.0 | Wersja bieżącej sesji z PSVersionTable. |
| PowerShell 7 | MISSING | — | — | Brak polecenia pwsh i wersji w standardowym katalogu Program Files/PowerShell. |
| WSL | WARNING | Wersja nieustalona | C:/Windows/System32/wsl.exe | Launcher i katalog danych pakietu WSL są obecne. Zarówno wsl --status, jak i wsl --list --verbose zwróciły Wsl/E_ACCESSDENIED. |
| Dystrybucje WSL | NOT VERIFIED | Ubuntu jest śladem pakietu, wersja dystrybucji i tryb WSL nieustalone | U/AppData/Local/Packages/CanonicalGroupLimited.Ubuntu_79rhkp1fndgsc | Katalog danych pakietu nie potwierdza rejestracji dystrybucji. Odczyt HKCU/Lxss nie dostarczył listy. |
| winget | WARNING | Nieustalona | U/AppData/Local/Microsoft/WindowsApps/winget.exe | Znaleziono alias w PATH i katalog danych Desktop App Installer. Uruchomienie winget --version zakończyło się komunikatem o braku dostępu do pliku. |

## 2. Narzędzia STM32

| Komponent | Status | Wersja | Ścieżka | Wynik weryfikacji i problemy |
| --- | --- | --- | --- | --- |
| STM32CubeIDE | OK | 2.0.0 | IDE/stm32cubeide.exe | Wpis deinstalacji i plik wykonywalny. Dodatkowo zweryfikowano wersje dołączonych narzędzi CLI. |
| STM32CubeMX | WARNING | 6.16.1 w metadanych instalatora, także 6.16.1-RC2 | U/AppData/Local/Programs/STM32CubeMX/STM32CubeMX.exe | Plik istnieje. Pole wersji samej binarki zwraca dosłownie „>6.16.1-RC2”. Dokładnego wydania uruchomionej aplikacji nie potwierdzono. |
| STM32CubeProgrammer | OK | 2.22.0 samodzielny, 2.21.0 dołączony do IDE | ST/STM32CubeProgrammer/bin/STM32_Programmer_CLI.exe oraz IDE/plugins/com.st.stm32cube.ide.mcu.externaltools.cubeprogrammer.win32_2.2.300.202508131133/tools/bin/STM32_Programmer_CLI.exe | Samodzielna wersja z rejestru i metadanych pliku, wersja wtyczki z metadanych pliku. Wybór binarki zmienia wersję. |
| STM32Cube Firmware F4 | OK | 1.28.3 rozpakowane, 1.28.0 i 1.28.3 w archiwach | U/STM32Cube/Repository/STM32Cube_FW_F4_V1.28.3 | Są katalogi Drivers, Middlewares i Projects. W badanym repozytorium znaleziono rodzinę F4. |
| STM32CubeF4 w PlatformIO | OK | Pakiet 1.28.1 | PIO/packages/framework-stm32cubef4 | Wersja z package.json. Odrębna kopia względem repozytorium STM32CubeMX. |
| Sterowniki ST-LINK i STM32 DFU | OK | ST-LINK bridge 1.0.0.0 i 2.2.0.0, debug 2.1.0.0 i 2.2.0.0, VCP 2.2.0.0, DFU 1.3.0.0 | DS/stlink_bridge_winusb.inf_amd64_*, DS/stlink_dbg_winusb.inf_amd64_*, DS/stlink_vcp.inf_amd64_*, DS/stm32bootloader.inf_amd64_* | Potwierdzone pakiety PnpUtil i katalogi magazynu sterowników. Przypisania do fizycznego sprzętu nie sprawdzono. |
| STM32CubeCLT | MISSING | — | — | Brak wpisu deinstalacji i instalacji pod C:/, C:/ST, ST oraz w lokalnym katalogu programów użytkownika. Narzędzia pokrewne znaleziono w CubeIDE. |

## 3. Kompilacja i debugowanie

| Komponent | Status | Wersja | Ścieżka | Wynik weryfikacji i problemy |
| --- | --- | --- | --- | --- |
| ARM GNU Toolchain (CubeIDE) | OK | GCC 13.3.1, GNU Tools for STM32 13.3.rel1.20250523-0900 | IDE/plugins/com.st.stm32cube.ide.mcu.externaltools.gnu-tools-for-stm32.13.3.rel1.win32_1.0.100.202509120712/tools/bin/arm-none-eabi-gcc.exe | Jedno trafienie w PATH. Test składni C11 dla Cortex-M4/Thumb z wejścia standardowego zakończył się kodem 0, bez pliku wyjściowego. Linkowanie i budowa projektu poza zakresem próby. |
| GDB dla ARM (CubeIDE) | OK | 14.2.90.20240526-git | Ten sam katalog co ARM GCC, arm-none-eabi-gdb.exe | Jedno trafienie w PATH. Polecenie --version zadziałało. Sesji SWD nie sprawdzono. |
| Pakiety ARM PlatformIO | WARNING | GCC/GDB kolejno 12.3.1 / 13.2.90, 10.3.1 / 10.2.90, 9.2.1 / 8.3.0, 7.2.1 / 8.0.50 | PIO/packages/toolchain-gccarmnoneeabi*/bin | Potwierdzone przez --version poza PATH. GDB z pakietów 10.3.1 i 9.2.1 zgłosiły problem z ustaleniem katalogu cache indeksu. Pakiet wybierany przez konfigurację projektu może różnić się od ARM GCC w PATH. |
| OpenOCD | OK | ST 0.12.0+dev-00635-gddb0d32b4, dodatkowe pakiety PlatformIO 3.1200.0 i 2.1000.200630 | IDE/plugins/com.st.stm32cube.ide.mcu.externaltools.openocd.win32_2.4.300.202509300731/tools/bin/openocd.exe oraz PIO/packages/tool-openocd*/bin | Poza PATH. Wersję ST odczytano przez --version, pozostałe z metadanych pakietów. |
| ST-LINK GDB Server | OK | 7.12.0 | IDE/plugins/com.st.stm32cube.ide.mcu.externaltools.stlink-gdb-server.win32_2.2.300.202509021040/tools/bin/ST-LINK_gdbserver.exe | Wersja potwierdzona przez CLI. Poza ścieżką ARM GCC dodaną do PATH. Dodatkowo znaleziono stlink_server v2.1.1-1 w C:/Program Files (x86)/STMicroelectronics/stlink_server. |
| CMake | OK | 4.4.3 | C:/Program Files/CMake/bin/cmake.exe | Dostępny w PATH, uruchomiono --version. |
| Ninja | OK | 1.13.2 | U/AppData/Local/Microsoft/WinGet/Packages/Ninja-build.Ninja_Microsoft.Winget.Source_8wekyb3d8bbwe/ninja.exe | Działa z PATH procesu. Ścieżki nie było w odczytanych trwałych PATH użytkownika i maszyny. |
| GNU Make | OK | 4.4.1_st_20231030-1220 | IDE/plugins/com.st.stm32cube.ide.mcu.externaltools.make.win32_2.2.0.202409170845/tools/bin/make.exe | --version z pełnej ścieżki działa. Brak make i mingw32-make w PATH. |
| GCC dla Windows (host) | MISSING | — | — | Brak gcc.exe w PATH i sprawdzonych typowych lokalizacjach MinGW/MSYS2, Cygwin, Git i menedżerów pakietów. ARM GCC ma cel embedded. |
| Clang dla Windows (host) | MISSING | — | — | Brak clang.exe w PATH i sprawdzonych standardowych lokalizacjach LLVM oraz pakietach IDE i PlatformIO. |
| MSVC (host) | MISSING | — | — | Brak cl.exe, standardowych katalogów nowszego Visual Studio i vswhere. Rejestr wskazuje stare składniki Visual Studio 2005 Remote Debugger i Tools for Applications. |
| Ogólny GDB dla hosta | NOT VERIFIED | — | — | Brak gdb w PATH. Zweryfikowane binarki w pakietach STM32 i PlatformIO to ARM GDB. Zakres poszukiwań nie przesądza o osobnej kopii hosta. |

## 4. Pozostałe narzędzia deweloperskie

| Komponent | Status | Wersja | Ścieżka | Wynik weryfikacji i problemy |
| --- | --- | --- | --- | --- |
| Visual Studio Code | WARNING | 1.146.0 | U/AppData/Local/Programs/Microsoft VS Code/Code.exe | Wersja z metadanych pliku. Polecenie code najpierw trafia na shim Cursor w U/AppData/Local/Programs/cursor/resources/app/codeBin. |
| Rozszerzenia Embedded w VS Code | OK | Cortex-Debug 1.12.1, C/C++ 1.35.6, CMake Tools 1.25.10, STM32 3.11.0, PlatformIO IDE 3.3.4, Arduino 0.0.4, STM32CubeMX File Opener 0.3.0 | U/.vscode/extensions | Wersje z katalogów. Są też STM32Cube IDE Core 1.5.0, Build CMake 1.47.0 i integracje debug ST-LINK/J-Link 1.5.1. Aktywacji w konkretnym profilu nie sprawdzono. |
| Git | OK | 2.47.1.windows.2 | C:/Program Files/Git/cmd/git.exe | Wersja z CLI. Wpis rejestru 2.47.1.2. Dostępny w PATH. |
| Python | WARNING | 3.13.1 uruchomiony bezpośrednio, 3.12 wskazany przez py | U/AppData/Local/Programs/Python/Python313/python.exe oraz alias w U/AppData/Local/Microsoft/WindowsApps | Python 3.13.1 działa z pełnej ścieżki. Launcher py -0p wybiera wariant Store 3.12, a py --version zwraca odmowę dostępu do tego interpretera. W PATH nazwa python prowadzi do aliasu. |
| pip | WARNING | 24.3.1 dla Pythona 3.13.1 | U/AppData/Local/Programs/Python/Python313/Lib/site-packages/pip | Potwierdzony przez bezpośrednie uruchomienie interpretera z -B -m pip --version. W PATH pip jest aliasem WindowsApps. Próba py -m pip --version zakończyła się błędem dostępu. |
| PlatformIO Core | OK | 6.1.19 | PIO/penv/Scripts/pio.exe, PIO/penv/Scripts/platformio.exe | Pliki CLI poza PATH, wersja potwierdzona przez odczyt metadanych pakietu przy użyciu interpretera z tego środowiska. Są platformy ststm32, atmelavr i native. Nie uruchamiano kompilacji projektu. |
| Arduino IDE | MISSING | — | — | Brak w PATH, przeszukanych katalogach programów, rejestrze i typowych katalogach danych Arduino. Rozszerzenie VS Code i pakiety Arduino w PlatformIO są obecne. |
| Arduino CLI | MISSING | — | — | Brak polecenia i brak śladów samodzielnej dystrybucji w sprawdzonych standardowych lokalizacjach Arduino. |
| CTest | OK | 4.4.3 | C:/Program Files/CMake/bin/ctest.exe | W PATH, wersja potwierdzona. Dostępny sterownik testów. Uruchamianie natywnych testów C zależy m.in. od kompilatora hosta. |
| PlatformIO Unit Testing | NOT VERIFIED | Core 6.1.19 | PIO/penv | Core i platforma native są obecne. Nie potwierdzono zależności testowych ani działania pio test na hoście lub na płytce. |
| Unity, CppUTest, Ceedling i gcov dla hosta | NOT VERIFIED | — | — | Brak potwierdzenia w sprawdzonych katalogach narzędzi i brak poleceń ceedling oraz gcov w PATH. Biblioteki mogą być dołączone lokalnie do konkretnych projektów. |

## 5. Urządzenia i interfejsy

| Komponent | Status | Wersja | Ścieżka lub interfejs | Wynik weryfikacji i problemy |
| --- | --- | --- | --- | --- |
| Urządzenie STM32 / DFU / USB CDC | MISSING | — | — | W spisie podłączonych urządzeń PnP brak pasującego opisu lub identyfikatora producenta ST. Odpowiedni pakiet Driver Store jest obecny. |
| Programator ST-LINK | MISSING | — | — | Brak urządzenia rozpoznanego w podłączonych PnP. Sterowniki i serwer GDB potwierdzone osobno. |
| Programator J-Link | MISSING | — | — | Brak podłączonego urządzenia z nazwą J-Link lub VID SEGGER. |
| Sterowniki i pakiet J-Link | OK | Sterowniki 2.70.8.0, 1.34.0.44950 i 3.0.0.0, pakiet narzędzi PIO 1.81206.0 | DS/jlink*.inf_amd64_* oraz PIO/packages/tool-jlink/JLink.exe | Pakiety sterowników z PnpUtil, wersja PIO z package.json. Binarka narzędziowa istnieje. |
| Programator CMSIS-DAP / DAPLink | MISSING | — | — | Brak dopasowania nazwy lub typowego VID w spisie. Sonda innego producenta pod ogólną nazwą USB/HID może wymagać identyfikacji na podstawie modelu. |
| Porty COM | OK | COM3, COM4 | Bluetooth, bthspp.inf | Zgodny wynik SerialPort.GetPortNames() i PnpUtil, oba porty uruchomione. |
| Konwertery USB–UART | MISSING | — | — | Brak rozpoznanych urządzeń WCH, CP210x, FTDI i Prolific oraz brak portu COM przez USB. Wynik dotyczy stanu podłączenia. |
| Pakiety sterowników USB–UART | OK | WCH 3.4.2014.8, Prolific 3.9.6.0 | DS/ch341ser.inf_amd64_* i DS/ser2pl_1.inf_amd64_* | Pakiety widoczne w PnpUtil i Driver Store. Bez podłączonego konwertera nie sprawdzono przypisania ani transmisji. |
| Stan urządzeń i sterowników USB | OK | — | Spis PnP | PnpUtil /enum-devices /connected /problem nie zwrócił żadnych urządzeń. Odczyt przez WMI i Get-PnpDevice był niedostępny. Test transmisji, SWD i programowania nie był wykonywany. |

## 6. Organizacja środowiska

| Komponent | Status | Wersja lub identyfikacja | Ścieżka | Wynik weryfikacji i problemy |
| --- | --- | --- | --- | --- |
| Projekt CubeIDE | OK | workspace_2.0.0, STM32F411RETX | U/STM32CubeIDE/workspace_2.0.0/test | Znaleziono .project, .cproject, Inc, Src, Startup i skrypty linkera STM32F411RETX. W katalogu projektu nie znaleziono .ioc. |
| Projekt STM32 w PlatformIO | OK | nucleo_f411re, ststm32, stm32cube | U/Documents/PlatformIO/Projects/test_nucleo/platformio.ini | Odczytano pola board, platform i framework. Obok są projekty test i My_first_gange_pio dla Arduino Uno. |
| Pozostałe lokalizacje projektów | NOT VERIFIED | — | U/Documents, U/Desktop, U/OneDrive, U/Downloads oraz katalog workspace CubeIDE | W wymienionych lokalizacjach użyto wyszukiwania znaczników do siedmiu poziomów. Odczyt listy głównego katalogu profilu zwrócił odmowę dostępu. Zakres nie obejmuje dowolnych instalacji przenośnych lub dowolnych miejsc przechowywania projektów. |
| Konkurujące wersje toolchainu | WARNING | ARM GCC 13.3.1 w PATH oraz 12.3.1, 10.3.1, 9.2.1 i 7.2.1 w PIO | IDE/plugins/…/tools/bin, PIO/packages/toolchain-gccarmnoneeabi*/bin | Brak kolizji wielu ARM GCC w PATH tej sesji. Ryzyko występuje przy zmianie sposobu budowania między terminalem, CubeIDE i PIO. Samodzielny CubeProgrammer i wersja w IDE również się różnią. |
| PATH i aliasy | WARNING | 47 wpisów niepustych w procesie, 29 na poziomie maszyny, 1 użytkownika | PATH procesu, użytkownika i maszyny | ARM GCC/GDB, Git i CMake są widoczne również w PATH maszyny. Wpis WindowsApps z profilu Administrator nie rozwiązywał się w tej sesji. Cursor przechwytuje code, a python i pip wskazują aliasy WindowsApps. Ninja działa z sesji i jego pozycja nie występowała w odczytanych PATH użytkownika ani maszyny. |
| Zmienne STM32 | OK | STM32CubeMX_PATH, STM32_PRG_PATH | U/AppData/Local/Programs/STM32CubeMX oraz ST/STM32CubeProgrammer/bin | Obie zmienne występują w procesie i wskazują istniejące foldery. Nie wystąpiły w odczytanych zakresach użytkownika i maszyny. Nie wykryto zmiennych CC, CXX ani CMAKE_* w sesji. |
| Narzędzia dostępne wyłącznie w WSL | NOT VERIFIED | — | WSL | Wsl/E_ACCESSDENIED uniemożliwił wykonanie inwentaryzacji w dystrybucjach. Brak hostowego GCC, Clanga lub MSVC w przebadanym Windows nie potwierdza ich obecności w WSL. |

## Gotowość i braki

**Środowisko jest gotowe do rozpoczęcia nauki Embedded C pod STM32 w Windows na poziomie edycji kodu i sprawdzenia składni dla ARM.** Jest zainstalowany zestaw narzędzi STM32, pakiet dla rodziny F4 i istniejące projekty dla STM32F411. Kompilator ARM przyjął próbkę C11 dla Cortex-M4. Pełnej budowy projektu, linkowania, komunikacji przez USB/UART, debugowania SWD ani programowania płytki nie zweryfikowano.

- **Braki w sprawdzonych lokalizacjach** obejmują samodzielny STM32CubeCLT, Arduino IDE i CLI oraz natywny kompilator C dla Windows. Ten ostatni ma znaczenie dla testów logiki uruchamianych na PC. CTest jest dostępny.
- **Sprzęt** wymaga potwierdzenia z podłączoną płytką lub sondą. W trakcie pomiaru obecne były wyłącznie porty COM Bluetooth. Pakiety sterowników ST-LINK i J-Link są w systemie.
- **Rozbieżności narzędziowe** dotyczą domyślnego Pythona, polecenia code oraz kilku wersji ARM GCC/GDB i CubeProgrammera dostępnych w różnych pakietach.
- **Ograniczenia sesji** obejmują odmowę dostępu do WSL, winget i CIM. Dla sprzętu wykorzystano PnpUtil, a zawartość WSL pozostaje nieweryfikowalna w tej sesji.

## Pytania do użytkownika

1. Jaką fizyczną płytkę lub mikrokontroler masz do pierwszych ćwiczeń? Czy jest to NUCLEO-F411RE wskazany przez istniejący projekt?
2. Czy podczas audytu płytka, sonda debugująca lub konwerter USB–UART były podłączone? Jakie to modele i czy ST-LINK jest wbudowany w płytkę?
3. Czy są dodatkowe katalogi projektów albo przenośne instalacje narzędzi poza sprawdzonymi lokalizacjami?
4. Czy używasz Ubuntu lub innej dystrybucji WSL i chcesz uwzględnić jej narzędzia w kolejnym pomiarze?


## 7. Audyt uzupełniający — Embedded C i Embedded C++ od początku kursu

**Data:** 3 grudnia 2026 r. W tym etapie zweryfikowano kompilację i linkowanie dla Cortex-M4 oraz dostępność natywnych narzędzi do testowania na Windows. Wszystkie próbki, obiekty, ELF, mapa i pliki budowania powstały w osobnym podkatalogu %TEMP%. Nie zmieniano konfiguracji systemu ani istniejących projektów.

### Kompilacja, linkowanie i uruchomienie

Oba kompilatory pochodzą z tego samego pakietu GNU Tools for STM32 13.3.rel1.20250523-0900. W tabeli **ARM-bin** oznacza IDE/plugins/com.st.stm32cube.ide.mcu.externaltools.gnu-tools-for-stm32.13.3.rel1.win32_1.0.100.202509120712/tools/bin. Testy kompilacji używały opcji -mcpu=cortex-m4 -mthumb -O0 -g -pedantic-errors -Wall -Wextra. Każdy tryb zweryfikowano podczas kompilacji za pomocą makra języka i osobnego pliku obiektowego.

| Komponent lub tryb | Status | Wersja lub makro | Ścieżka | Wynik |
| --- | --- | --- | --- | --- |
| arm-none-eabi-gcc | OK | 13.3.1 | ARM-bin/arm-none-eabi-gcc.exe | Dostępny w PATH, skompilował próbkę C do plików obiektowych. |
| arm-none-eabi-g++ | OK | 13.3.1 | ARM-bin/arm-none-eabi-g++.exe | Dostępny w PATH, cel arm-none-eabi. Skompilował próbkę C++ i zlinkował program mieszany. |
| C99 | OK | __STDC_VERSION__ = 199901L | ARM-bin/arm-none-eabi-gcc.exe | -std=c99 -c, kod wyjścia 0. |
| C11 | OK | __STDC_VERSION__ = 201112L | ARM-bin/arm-none-eabi-gcc.exe | -std=c11 -c, kod wyjścia 0. |
| C17 | OK | __STDC_VERSION__ = 201710L | ARM-bin/arm-none-eabi-gcc.exe | -std=c17 -c, kod wyjścia 0. |
| C++11 | OK | __cplusplus = 201103L | ARM-bin/arm-none-eabi-g++.exe | -std=c++11 -c, kod wyjścia 0. Próbka używa std::vector i std::string. |
| C++14 | OK | __cplusplus = 201402L | ARM-bin/arm-none-eabi-g++.exe | -std=c++14 -c, kod wyjścia 0. Próbka sprawdza dedukcję typu zwracanego funkcji constexpr. |
| C++17 | OK | __cplusplus = 201703L | ARM-bin/arm-none-eabi-g++.exe | -std=c++17 -c, kod wyjścia 0. Próbka sprawdza std::optional. |
| C++20 | OK | __cplusplus = 202002L | ARM-bin/arm-none-eabi-g++.exe | -std=c++20 -c, kod wyjścia 0. Próbka sprawdza concept, requires i std::span. |
| Linkowanie C17 + C++20 | OK | ELF32 ARM, EABI5, ARMv7E-M, Thumb-2, soft-float | %TEMP%/stm32-audit-55610815027d4f8f9f52d645fbf9e106/mixed.elf | C definiował c_value i wywoływał snprintf. C++ deklarował c_value przez extern "C", używał kontenera z napisami i wywoływał funkcję C. g++ połączył oba obiekty z --specs=nosys.specs, kod 0. nm potwierdził odwołanie z C++ i definicję c_value w ELF bez dekoracji nazwy. |
| Uruchomienie kodu i debugowanie na płytce | NOT VERIFIED | — | — | Próba kończyła się na ocenie ELF i symboli. Użyto domyślnego linkowania toolchainu, bez startupu, tablicy wektorów i mapy pamięci konkretnej płytki. Kod powrotu z main, działanie bibliotek na sprzęcie, programowanie i sesja SWD pozostają niezweryfikowane. |

Podczas linkowania diagnostycznego nosys pozostawił atrapy wywołań systemowych, m.in. _write, _read i _close. Linker poinformował, że te funkcje zawsze zwracają błąd. Odczyt ELF i testy kompilacji sprawdzają wybrane funkcje języka i biblioteki w podanych trybach, bez weryfikacji kompletności standardów.

### Biblioteki, budowanie i debugowanie

| Komponent | Status | Wersja | Ścieżka | Wynik lub ograniczenie |
| --- | --- | --- | --- | --- |
| Biblioteka standardowa C dla ARM | OK | Newlib z pakietu STM32 13.3.rel1.20250523-0900, wydanie Newlib nieustalone | ARM-bin/../arm-none-eabi/lib/thumb/v7e-m/nofp | Kompilator znalazł stdio.h, mapa linkera wykazała libc.a i libm.a, a symbol snprintf został zdefiniowany w ELF. |
| Biblioteka standardowa i runtime C++ dla ARM | OK | libstdc++ z GCC 13.3.1 | ARM-bin/../arm-none-eabi/lib/thumb/v7e-m/nofp | Kompilacja nagłówków C++ i linkowanie kodu używającego std::vector i std::string powiodły się. Mapa wskazała libstdc++.a, polecenie wyszukiwania bibliotek wskazało też libsupc++.a. |
| ARM GDB | OK | 14.2.90.20240526-git | ARM-bin/arm-none-eabi-gdb.exe | W trybie wsadowym otworzył ELF z symbolami, odczytał adresy c_value i main oraz wypisał źródło C++. |
| CMake | OK | 4.4.3 | C:/Program Files/CMake/bin/cmake.exe | Konfiguracja tymczasowej próby z językami C i C++, celem Generic i kompilatorami ARM zakończyła się kodem 0. |
| Ninja | OK | 1.13.2 | U/AppData/Local/Microsoft/WinGet/Packages/Ninja-build.Ninja_Microsoft.Winget.Source_8wekyb3d8bbwe/ninja.exe | Build CMake/Ninja skompilował oba pliki i zlinkował program, kod 0. |
| GNU Make | OK | 4.4.1_st_20231030-1220 | IDE/plugins/com.st.stm32cube.ide.mcu.externaltools.make.win32_2.2.0.202409170845/tools/bin/make.exe | Poza PATH. Po poprawieniu wcięcia tymczasowej receptury wykonał kompilację pliku C17 dla ARM, kod 0. |
| Natywne kompilatory Windows C/C++ | MISSING | — | — | Brak gcc/g++, clang/clang++ i cl w PATH oraz w sprawdzonych lokalizacjach LLVM, MSYS2/MinGW, Visual Studio, Git, WinGet i narzędzi użytkownika. Próba CMake/Ninja w trybie natywnym zakończyła się kodem 1 przed kompilacją, z brakiem CMAKE_C_COMPILER i CMAKE_CXX_COMPILER. Natywnego programu nie zbudowano ani nie uruchomiono. |

### Frameworki testowe, FreeRTOS i analiza kodu

| Komponent | Status | Wersja | Ścieżka | Wynik lub ograniczenie |
| --- | --- | --- | --- | --- |
| GoogleTest | OK | 1.17.0 | U/Documents/PlatformIO/Projects/My_first_gange_pio/.pio/libdeps/UT/googletest | Znaleziono metadane pakietu, gtest.h i gtest-all.cc. Jest to lokalna zależność jednego środowiska PlatformIO. Budowy i wykonania testów Windows nie potwierdzono z powodu braku kompilatora hosta. |
| Unity | MISSING | — | — | W badanych pakietach i projektach nie znaleziono unity.h. Dostępność przez automatyczne pobranie nie była testowana. |
| Ceedling | MISSING | — | — | Brak poleceń ceedling i ruby oraz plików Ceedling w badanych lokalizacjach narzędzi i projektów. |
| Catch2 | MISSING | — | — | Brak catch.hpp, catch_all.hpp i wpisu instalacyjnego w badanym zakresie. |
| FreeRTOS (STM32CubeF4) | OK | V10.3.1 | U/STM32Cube/Repository/STM32Cube_FW_F4_V1.28.3/Middlewares/Third_Party/FreeRTOS/Source oraz PIO/packages/framework-stm32cubef4/Middlewares/Third_Party/FreeRTOS/Source | W obu kopiach znaleziono tasks.c i FreeRTOS.h, a wersję potwierdzono makrem tskKERNEL_VERSION_NUMBER w task.h. Integracja, kompilacja kernela i uruchomienie schedulera pozostają poza tą próbą. |
| clang-format | OK | 23.1.1 | U/.vscode/extensions/ms-vscode.cpptools-1.35.6-win32-x64/LLVM/bin/clang-format.exe | Poza PATH. Uruchomiono formatowanie próbki C do wyjścia standardowego, kod 0. |
| clang-tidy | WARNING | 23.1.1 | U/.vscode/extensions/ms-vscode.cpptools-1.35.6-win32-x64/LLVM/bin/clang-tidy.exe | Poza PATH. Analiza próbki C najpierw nie odnalazła nagłówków. Po podaniu celu ARM oraz katalogów nagłówków Newlib i GCC zakończyła się kodem 0 z ostrzeżeniem reguły dotyczącej snprintf. Parametry przekazano wyłącznie w poleceniu testowym. |
| cppcheck | MISSING | — | — | Brak polecenia, pliku w badanych katalogach i wpisu instalacyjnego. |

### Środowiska graficzne i gotowość

| Komponent | Status | Wersja | Ścieżka | Wynik lub ograniczenie |
| --- | --- | --- | --- | --- |
| STM32CubeIDE do C/C++ | OK | 2.0.0, ST-LINK GDB Server 7.12.0 | IDE | Obecne komponenty Eclipse CDT i integracji debugowania. Kompilację C/C++ oraz odczyt symboli w GDB potwierdzono dołączonymi binarkami z terminala. Kompilacja uruchamiana przez GUI oraz programowanie i debugowanie płytki pozostają niezweryfikowane. |
| VS Code do C/C++ | WARNING | VS Code 1.146.0, C/C++ 1.35.6, CMake Tools 1.25.10, Cortex-Debug 1.12.1, STM32 3.11.0 | U/AppData/Local/Programs/Microsoft VS Code oraz U/.vscode/extensions | Są rozszerzenia edycji, budowania i debugowania, także STM32Cube IDE Debug ST-LINK GDB Server 1.5.1. CMake/Ninja i GDB sprawdzono w terminalu. Integracji w GUI, programowania i sesji SWD nie sprawdzono. Polecenie code wciąż rozwiązuje się najpierw do Cursor. |

**Wniosek.** Obecny zestaw ARM umożliwia rozpoczęcie kursu od Embedded C i Embedded C++ równolegle. Potwierdzono kompilację we wszystkich siedmiu trybach i linkowanie kodu mieszanego. Testy natywne na Windows pozostają zablokowane przez brak wykrytego kompilatora hosta, a wykonanie kodu na STM32 i debugowanie z poziomu edytora wymagają oddzielnej próby sprzętowej. Wyniki nie przesądzają o wyborze IDE, standardu produkcyjnego ani użyciu FreeRTOS.


## 8. Final environment verification — December 6, 2026

This follow-up records the connected NUCLEO-F411RE and supplements the December 3 snapshot.

### USB, ST-LINK, and target connectivity

| Check | Result | Evidence |
| --- | --- | --- |
| USB detection | Verified | Windows PnP started the STMicroelectronics composite USB device (VID 0483, PID 374B) and enumerated the debug, mass-storage, and virtual COM interfaces. |
| ST-LINK detection and firmware | Verified | STM32CubeProgrammer CLI 2.22.0 listed one probe, identified the board as NUCLEO-F411RE, and reported ST-LINK firmware V2J47M34. The probe serial is omitted. |
| STM32CubeProgrammer and SWD | Verified | The CLI command `-c port=SWD mode=HOTPLUG` connected at 4 MHz with exit code 0. |
| Target MCU | Verified at device-family level | STM32F411xC/E, device ID 0x431, revision A, Cortex-M4, 512 KB NVM, and bootloader version 0xD0 as reported by CubeProgrammer. |
| Target voltage | Verified | ST-LINK reported 3.26 V during connection. |
| Virtual COM port | Enumerated | COM5 is the ST-LINK virtual COM port. COM3 and COM4 are Bluetooth ports. End-to-end UART data transfer was outside this check. |
| Driver status | Verified | PnP reported both ST-LINK interfaces started, with ST debug driver `stlink_dbg_winusb.inf` and VCP driver `stlink_vcp.inf`, both version 2.2.0.0. The connected-device problem query returned no devices. |
| Firmware execution and breakpoint debugging | Pending | This session identified the target only. Firmware execution and CubeIDE breakpoint behavior still require a separate check. |

The operation used probe listing and a Hot Plug connection without erase, flash, reset, firmware modification, or ST-LINK upgrade commands. CubeProgrammer printed `Reset mode: Software reset` as its default reset setting alongside `Connect mode: Hot Plug`. ST documents Hot Plug as connecting without halting or resetting the target. [STM32CubeProgrammer user manual, UM2237](https://www.st.com/resource/en/user_manual/dm00403500-stm32cubeprogrammer-software-description-stmicroelectronics.pdf)

### Native C/C++ options

CMake, Ninja, and the previously verified CTest are available. The follow-up found no GCC/G++, MSVC, or Clang on PATH and no standard MSYS2 root, LLVM directory, or Visual Studio Installer discovery utility in the checked paths. The December 3 native CMake configuration failure remains the latest native build result.

| Option | Current evidence and trade-off |
| --- | --- |
| MSYS2 UCRT64 GCC/G++ | Recommended. The UCRT64 GCC package provides C and C++ compilers that produce native x64 Windows executables. Reuses GNU compiler conventions from STM32 and the existing CMake/Ninja workflow. MSYS2 package updates are managed with pacman. [MSYS2 environments](https://www.msys2.org/docs/environments/) · [MinGW-w64 setup](https://www.mingw-w64.org/getting-started/msys2/) |
| Microsoft C++ Build Tools | MSVC was not detected. Supports Windows-native builds through the C++ workload and Windows SDK. Adds an installer-managed toolchain and a developer environment to the workflow. [Microsoft C++ Build Tools](https://learn.microsoft.com/en-us/cpp/overview/acquire-msvc) |
| Clang | No native Clang compiler was detected. The MSVC-compatible clang-cl route uses compatible Windows headers, libraries, and linker tooling. LLVM-MinGW is a separate native toolchain option. [Microsoft Clang support](https://learn.microsoft.com/en-us/cpp/build/clang-support-msbuild) · [MinGW-w64 toolchains](https://www.mingw-w64.org/downloads/) |
| WSL | The launcher is present. Both `wsl --list --verbose` and `wsl --status` returned `Wsl/E_ACCESSDENIED`. The distribution and installed compilers remain unverified. If accessible, WSL could run portable host tests against a Linux target. |

The recommendation reuses CMake, Ninja, and CTest and requires one additional toolchain. Installation remains pending approval. After approval, verify C17 and C++17 by compiling and running native binaries, then exercise a CMake/Ninja build and CTest run.

### Local Git and publication review

Git 2.47.1.windows.2 initialized an empty local repository. Effective `user.name` and `user.email` come from global configuration and resolve to a valid Git author identity. Their values were omitted and the configuration was unchanged. The repository has an empty index, no commits, and no remotes.

The initial review covered the public project documentation and ignore rules. The existing ignore rules cover generated firmware and C/C++ builds, Python virtual environments and caches, and Windows metadata. Sample checks matched an STM32 Debug object, a build executable, and a virtual-environment path.

A targeted scan found no matches for common credentials or private key patterns in the Markdown files. The shared audit uses a placeholder for the user profile and retains details about the toolchain. Review those details and the Git author email before any public release. Keep the historical verification evidence in the local copy. Publication requires approval.

### Day 01 readiness

The verified ARM toolchain and SWD connection support starting the project setup, ARM build, and ELF inspection. Programming requires user approval. On-target execution and breakpoint acceptance remain pending, as do UART data transfer and native Windows tests. Electrical verification of external hardware remains a prerequisite for later wiring exercises.
