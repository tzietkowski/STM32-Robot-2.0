# Testing guide

Run **Test all (PC)** to build and test host-debug and then run pytest. For the motor exercise set a breakpoint inside motor_set_speed, select **Host Debug (test_motor)** and press F5. Continue from entry to inspect speed and *motor. The pytest cache lives under build/pytest_cache.

## Windows C and C++

With MSYS2 UCRT64 installed, run the following from the repository root. The host targets produce Windows executables. Unity v2.6.1 and GoogleTest/GoogleMock v1.17.0 are fetched from their official repositories during initial configuration and reused from the preset's build cache. For an offline build, pass `-DFETCHCONTENT_SOURCE_DIR_UNITY=<path>` and `-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=<path>` with local copies at those versions.

```powershell
$env:ROBOT_UCRT64_BIN = (Join-Path $env:LOCALAPPDATA 'STM32RobotToolchains/msys64/ucrt64/bin').Replace('\', '/')
cmake --preset host-debug
cmake --build --preset host-debug
ctest --preset host-debug
$LASTEXITCODE
```

Use `host-release` in all three commands to test the optimized build. In VS Code use **Tasks: Run Task → Test host-debug**. For the Testing view, select the host configure, build and test presets, build once, then refresh test discovery. To debug a test executable, set a breakpoint in its source and launch **Host Debug (unity_smoke)** or **Host Debug (cpp_smoke)**. [CMake Tools test preset documentation](https://github.com/microsoft/vscode-cmake-tools/blob/main/docs/cmake-presets.md)

To see a real failing assertion and its raw program/CTest exit codes, enable the probe temporarily. Expect Unity exit 1 and CTest exit 8. Restore the default afterward.

```powershell
cmake --preset host-debug -DROBOT_ENABLE_ASSERTION_PROBE=ON
cmake --build --preset host-debug
& .\build\host-debug\tests\unit\unity_smoke.exe --fail
$LASTEXITCODE
ctest --preset host-debug -R '^unity\.assertion_probe$'
$LASTEXITCODE
cmake --preset host-debug -DROBOT_ENABLE_ASSERTION_PROBE=OFF
```

## Python integration

Use native Windows Python 3.10 or newer. On the audited machine the working interpreter was Python 3.13.1 at the path shown below. On another machine set `$python` to an available native interpreter.

```powershell
$python = Join-Path $env:LOCALAPPDATA 'Programs\Python\Python313\python.exe'
& $python -m venv .venv
& .\.venv\Scripts\python.exe -m pip install -r tests/requirements.txt
& .\.venv\Scripts\python.exe -m pytest tests/integration
$LASTEXITCODE
```

Use **Python: Select Interpreter** and choose `.venv/Scripts/python.exe`. Run the cases in **Testing** or run **Run pytest** with **Tasks: Run Task**. Use **Debug pytest loopback** for a configured Python debug launch. The loopback test exercises pyserial byte transport in-process. Physical UART coverage will need a specified port, board protocol, and fixtures.

To run the deliberately failing Python check explicitly, use the command below. The default discovery pattern skips this file. Expect exit 1 for the failed assertion and exit 0 for the healthy suite.

```powershell
& .\.venv\Scripts\python.exe -m pytest tests/integration/assertion_probe.py
$LASTEXITCODE
```

## Day 05B

Start by running the demonstrations. Then write down the expected motor API behavior and representative input cases. Write the first test independently, observe its failure, and implement the smallest change that satisfies the stated behavior. Run the tests on each subsequent change to portable logic. Record evidence and open questions in a Markdown lesson note.
