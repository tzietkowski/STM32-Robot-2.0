# Szybki start

1. Otwórz katalog główny repozytorium w natywnym VS Code. Jeśli polecenie `code` uruchamia Cursor, użyj pełnej ścieżki podanej w [instrukcji instalacji](STM32_VSCODE_SETUP.md).
2. Skompiluj firmware skrótem Ctrl+Shift+B lub wybierz **Tasks: Run Task → Build stm32-debug**. Plik ELF znajdziesz w `build/stm32-debug`.
3. Przed uruchomieniem debuggera sprawdź, czy CubeProgrammer wykrywa ST-LINK. Po zatwierdzeniu programowania wybierz **Run and Debug → STM32 Debug (programs flash)** i naciśnij F5.
4. Uruchom **Tasks: Run Task → Test host-debug**. Testy Pythona uruchom zadaniem **Run pytest**. Jeśli VS Code był otwarty podczas instalacji, uruchom go ponownie z terminala, który widzi `ROBOT_UCRT64_BIN`.
5. Ustaw punkt przerwania w pliku testu. W **Run and Debug** wybierz **Host Debug (unity_smoke)**, **Host Debug (cpp_smoke)** lub **Debug pytest loopback**.
6. Lekcję 05B zacznij od testów demonstracyjnych. Potem samodzielnie zapisz oczekiwane zachowanie `motor_set_speed` i przygotuj pierwszy przypadek testowy. Wyniki, w tym obserwację celowej porażki, zapisz w notatce Markdown.
