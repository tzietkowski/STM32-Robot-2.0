# 30-day learning roadmap

**Status:** Draft. Embedded C and Embedded C++ start together on Day 01. Each day has one mandatory practical deliverable. Use optional exercises for extension or later review. The listed commit messages describe expected learner commits after completing the exercises.

Use the proposed NUCLEO-F411RE once physical detection, debug access, and firmware execution are verified. Obtain consent before programming a board or installing tools. Before connecting external modules, confirm electrical compatibility and agree on the setup. Use a known-good breadboard where needed. For blocked hardware exercises, record observations from build artifacts or use supplied traces and fixtures where listed. Keep the hardware acceptance criteria pending until measured.

Use native Windows VS Code for builds and testing. Before Day 05B, follow the [setup guide](STM32_VSCODE_SETUP.md) and resolve the native Windows toolchain prerequisite. If it is unavailable, prepare test cases and expected results and record execution as pending.

From Day 05B onward, run the unit tests when adding or changing portable logic. Implement the course exercises independently. At the end of each lesson create a Markdown note under `docs/lessons/` with the exercise, build and test commands, observed results, defects, and open questions.

Proceed with FreeRTOS integration only after passing the bare-metal assessments on Days 07, 14, and 21 and demonstrating repeatable motor feedback and safe bench operation. If the gate is unmet, use the bare-metal alternatives on Days 22–24 and address the failed criteria. Days 25–30 can continue on bare metal.


## Week 1 — Language fundamentals and debugging

### Day 01 — Compilation and first STM32 project

- **Learning objectives** — Identify compilation, linking, and debugging stages
- **C/C++ concepts** — Translation units, main, fundamental types, calling C from C++
- **STM32 concepts** — CubeIDE target build, ELF symbols, breakpoint at main
- **Required hardware** — Windows PC, NUCLEO-F411RE
- **Mandatory practical exercise** — Build a minimal mixed-language STM32 project and inspect main in the debugger
- **Optional exercise** — Find main in the map file
- **Debugging exercise** — Diagnose one unresolved symbol from a supplied linker log
- **Interview questions** — What differs between a compiler error and a linker error? What information does an ELF provide?
- **Acceptance criteria** — Mixed build succeeds and the learner locates main. After physical verification, the debugger stops at main and steps through a function call.
- **Expected Git commit** — `build: create first mixed-language STM32 exercise`

### Day 02 — Variables, conditions, and GPIO output

- **Learning objectives** — Translate simple decisions into LED states
- **C/C++ concepts** — Variables, types, comparisons, logical operators, if/else
- **STM32 concepts** — GPIO output and onboard LED
- **Required hardware** — NUCLEO-F411RE
- **Mandatory practical exercise** — Choose three input cases and use a condition to select the LED state
- **Optional exercise** — Add a second condition
- **Debugging exercise** — Trace an inverted comparison with watches
- **Interview questions** — How does integer promotion affect comparisons? What is an active-low output?
- **Acceptance criteria** — Three recorded test inputs produce the predicted LED states.
- **Expected Git commit** — `feat: practice conditions with the onboard LED`

### Day 03 — Functions, arrays, and loops

- **Learning objectives** — Break a repeated calculation into a function
- **C/C++ concepts** — Parameters, return values, arrays, loop bounds
- **STM32 concepts** — Inspect an array and return value with the debugger
- **Required hardware** — NUCLEO-F411RE
- **Mandatory practical exercise** — Write a function to count readings exceeding a threshold in a small fixed array
- **Optional exercise** — Compare indexed and range-based loops in C++
- **Debugging exercise** — Find an off-by-one error by stepping through the final element
- **Interview questions** — Why pass the array length to a C function? What happens on an out-of-bounds access?
- **Acceptance criteria** — All-below, mixed, and all-above cases give expected counts.
- **Expected Git commit** — `feat: process sample arrays with functions`

### Day 04 — Pointers, addresses, and memory

- **Learning objectives** — Relate a pointer to its target object
- **C/C++ concepts** — Address-of, dereference, pointer parameters and lifetime
- **STM32 concepts** — Memory and watch views
- **Required hardware** — NUCLEO-F411RE
- **Mandatory practical exercise** — Update one variable through a pointer parameter and inspect the address and bytes before and after
- **Optional exercise** — Compare the same operation with a C++ reference
- **Debugging exercise** — Explain a null pointer from a supplied debugger snapshot
- **Interview questions** — How does pass-by-pointer differ from pass-by-value? Why can a pointer dangle?
- **Acceptance criteria** — The watched address matches the target and only the intended variable changes.
- **Expected Git commit** — `feat: inspect pointer-based updates`

### Day 05 — Structures, enumerations, and typedef

- **Learning objectives** — Represent a small device status record
- **C/C++ concepts** — struct fields, enum states, typedef aliases
- **STM32 concepts** — Inspect structured state in debugger
- **Required hardware** — NUCLEO-F411RE
- **Mandatory practical exercise** — Model a device status with two fields and an enumerated mode, then exercise two mode changes
- **Optional exercise** — Compare a C enum with C++ enum class
- **Debugging exercise** — Find a field left uninitialized using debugger inspection
- **Interview questions** — Why might a struct contain padding? What does typedef change?
- **Acceptance criteria** — Both states and all fields match the recorded expectations.
- **Expected Git commit** — `feat: model device status with structured types`

### Day 05B — Unit tests on Windows

- **Learning objectives** — Identify a unit boundary, write an assertion, and interpret a test failure and process exit code.
- **Practical exercise** — Run the demonstrations in the [testing guide](TESTING_GUIDE.md), then independently specify the expected behavior and representative cases for `motor_set_speed`. Write one test before implementing the corresponding behavior.
- **Debugging exercise** — Run the opt-in assertion probe and inspect the assertion in the host debugger.
- **Acceptance criteria** — Record a failing assertion, a subsequent passing test of the independently implemented behavior, and the corresponding commands and exits. Record any environment blocker and leave the affected criteria pending.

### Day 06 — Bitwise operations and registers

- **Learning objectives** — Interpret register fields and preserve unrelated bits
- **C/C++ concepts** — Masks, shifts, volatile, const, static
- **STM32 concepts** — Read GPIO output register and relate bits to observed state
- **Required hardware** — NUCLEO-F411RE
- **Mandatory practical exercise** — Practice set, clear, and test on a RAM register model, then inspect the GPIO output register readback
- **Optional exercise** — Inspect representative generated instructions
- **Debugging exercise** — Find a mask that accidentally changes an unrelated bit
- **Interview questions** — Why is volatile used for hardware registers? What differs between const and static?
- **Acceptance criteria** — Recorded before and after values show unrelated bits preserved. A GPIO register bit is tied to an observed LED state.
- **Expected Git commit** — `feat: practice masks and inspect GPIO registers`

### Day 07 — C++ encapsulation and Week 1 assessment

- **Learning objectives** — Encapsulate state and demonstrate the build-debug workflow
- **C/C++ concepts** — Classes, constructors, access control, member functions
- **STM32 concepts** — Observe an object and GPIO behavior in the debugger
- **Required hardware** — NUCLEO-F411RE
- **Mandatory practical exercise** — Create a small class for an LED state policy and independently rebuild and debug one state change
- **Optional exercise** — Compare a C struct API with the class API
- **Debugging exercise** — Diagnose an incorrect constructor default
- **Interview questions** — What invariant does the constructor establish? Why make a field private?
- **Acceptance criteria** — Clean build, two correct state changes, and an explanation of one pointer, one mask, and the breakpoint workflow.
- **Expected Git commit** — `feat: encapsulate LED state and record week one assessment`

## Week 2 — STM32 peripherals

### Day 08 — GPIO, EXTI, and debouncing

- **Learning objectives** — Turn a button press into one application event
- **C/C++ concepts** — Shared state, bounded counters, volatile and its limits
- **STM32 concepts** — GPIO input, EXTI, interrupt callback, tick-based debouncing
- **Required hardware** — NUCLEO-F411RE with onboard button
- **Mandatory practical exercise** — Count debounced presses while keeping the interrupt handler short
- **Optional exercise** — Compare polling and interrupt observations
- **Debugging exercise** — Record raw and accepted counts to isolate duplicate events
- **Interview questions** — Why avoid delays inside an ISR? Does volatile make a counter update atomic?
- **Acceptance criteria** — Ten separated presses yield ten accepted events.
- **Expected Git commit** — `feat: count debounced button events`

### Day 09 — Hardware timers

- **Learning objectives** — Relate clock configuration to periodic events
- **C/C++ concepts** — Fixed-width arithmetic, overflow, integer division
- **STM32 concepts** — Timer clock, prescaler, auto-reload, update event
- **Required hardware** — NUCLEO-F411RE, logic analyzer if using a verified test output
- **Mandatory practical exercise** — Generate a periodic event and measure its rate using a verified output or timed observation
- **Optional exercise** — Repeat at a second rate
- **Debugging exercise** — Diagnose a prescaler or reload off-by-one from timing evidence
- **Interview questions** — What determines the timer input clock? How do prescaler and reload affect period?
- **Acceptance criteria** — Measured rate meets a stated tolerance and the learner explains the calculation.
- **Expected Git commit** — `feat: measure a periodic timer event`

### Day 10 — PWM and servo control

- **Learning objectives** — Relate pulse timing to servo position
- **C/C++ concepts** — Range checks, units, integer scaling
- **STM32 concepts** — Timer PWM mode, period, compare value
- **Required hardware** — NUCLEO-F411RE, logic analyzer, MG90S and verified supply for motion
- **Mandatory practical exercise** — Measure PWM at two commanded settings, then observe servo movement after validating its supply and signal
- **Optional exercise** — Add a bounded third position
- **Debugging exercise** — Use the trace to distinguish a wrong period from a wrong pulse width
- **Interview questions** — How does a compare value change pulse width? Why verify servo supply separately?
- **Acceptance criteria** — Both measured timings match the selected targets within a stated tolerance. Record motion separately when verified.
- **Expected Git commit** — `feat: measure PWM and exercise servo control`

### Day 11 — ADC and analog joystick

- **Learning objectives** — Interpret a measured analog input
- **C/C++ concepts** — Fixed-width samples, scaling, bounds
- **STM32 concepts** — ADC channel, sampling and conversion
- **Required hardware** — NUCLEO-F411RE, analog joystick, multimeter
- **Mandatory practical exercise** — Read one joystick axis at rest and at both ends of travel
- **Optional exercise** — Add a center dead zone or the second axis
- **Debugging exercise** — Compare a fixed ADC reading with the measured input
- **Interview questions** — What sets ADC resolution? How does reference voltage affect conversion?
- **Acceptance criteria** — The three readings are recorded and ordered consistently with measured axis movement.
- **Expected Git commit** — `feat: sample an analog joystick axis`

### Day 12 — UART and buffers

- **Learning objectives** — Exchange short messages with a PC
- **C/C++ concepts** — Byte arrays, indices, explicit lengths
- **STM32 concepts** — UART configuration, receive events and serial errors
- **Required hardware** — NUCLEO-F411RE, PC, verified board serial path or USB-UART converter
- **Mandatory practical exercise** — Receive and echo a bounded line, with defined handling for an oversized line
- **Optional exercise** — Compare blocking and interrupt-driven reception
- **Debugging exercise** — Diagnose wrong baud settings or a missing line terminator from a capture
- **Interview questions** — What does baud rate describe? How do you prevent a buffer overrun?
- **Acceptance criteria** — Short and maximum-length lines echo correctly. Oversized input stays within bounds and the next valid line succeeds.
- **Expected Git commit** — `feat: echo bounded UART messages`

### Day 13 — I2C and BMP280

- **Learning objectives** — Read a register and interpret a bus transaction
- **C/C++ concepts** — Status handling, byte values, device and register addresses
- **STM32 concepts** — I2C addressing, ACK/NACK, register reads
- **Required hardware** — NUCLEO-F411RE, BMP280, logic analyzer
- **Mandatory practical exercise** — Read the device ID and compare it with the module documentation
- **Optional exercise** — Read raw temperature and pressure registers
- **Debugging exercise** — Locate a NACK in a capture and identify which phase failed
- **Interview questions** — What differs between the device address and register address? What does a NACK tell you?
- **Acceptance criteria** — The ID matches the reference and the learner annotates the address, data, and acknowledgment in a capture.
- **Expected Git commit** — `feat: verify BMP280 identity over I2C`

### Day 14 — SPI, DMA, and Week 2 assessment

- **Learning objectives** — Read SPI timing and explain DMA transfers
- **C/C++ concepts** — Buffer lifetimes, byte ordering, transfer status
- **STM32 concepts** — SPI clock mode, chip select, DMA transfer completion
- **Required hardware** — NUCLEO-F411RE, logic analyzer, verified SPI TFT or approved loopback setup
- **Mandatory practical exercise** — Capture and decode a small SPI transfer and annotate a supplied DMA completion trace
- **Optional exercise** — Repeat the transfer using DMA
- **Debugging exercise** — Identify a deliberate clock-mode mismatch from two traces
- **Interview questions** — What do CPOL and CPHA control? Why must a DMA buffer remain valid?
- **Acceptance criteria** — Decoded bytes match the source, DMA completion is explained, and the learner independently diagnoses one Week 2 peripheral symptom.
- **Expected Git commit** — `feat: capture SPI traffic and record week two assessment`

## Week 3 — Motor control and firmware engineering

### Day 15 — H-bridge and DC motor control

- **Learning objectives** — Demonstrate open-loop motor commands on a bench
- **C/C++ concepts** — Direction enum, bounded duty command
- **STM32 concepts** — PWM output and direction GPIO
- **Required hardware** — NUCLEO-F411RE, verified L298N and one compatible motor, laboratory supply, multimeter
- **Mandatory practical exercise** — With the motor secured and unloaded, issue stop and low-duty commands in both directions
- **Optional exercise** — Compare available stop modes after consulting module documentation
- **Debugging exercise** — Distinguish a missing enable signal from a supply problem
- **Interview questions** — Why use an H-bridge? Why check current at startup or stall?
- **Acceptance criteria** — Stop and both directions are observed within agreed bench limits. Direction changes pass through stop.
- **Expected Git commit** — `feat: verify open-loop motor commands`

### Day 16 — Quadrature encoder interface

- **Learning objectives** — Observe position increments and direction
- **C/C++ concepts** — Counter representation and modular arithmetic
- **STM32 concepts** — Timer encoder mode and input filtering
- **Required hardware** — NUCLEO-F411RE, one Yahboom TT encoder motor, logic analyzer
- **Mandatory practical exercise** — Rotate the unpowered motor output by hand if mechanically appropriate and observe counts in both directions, or use approved low-speed bench operation
- **Optional exercise** — Compare the timer count with decoded edges
- **Debugging exercise** — Investigate reversed sign or a stationary count from a two-channel trace
- **Interview questions** — How do the two phases indicate direction? What changes with edge counting mode?
- **Acceptance criteria** — Count changes have opposite signs for opposite directions and agree with the trace for a bounded motion.
- **Expected Git commit** — `feat: read quadrature encoder counts`

### Day 17 — Motor speed measurement

- **Learning objectives** — Derive speed from count changes over a known interval
- **C/C++ concepts** — Signed deltas, units, counter wrap
- **STM32 concepts** — Periodic sampling and encoder timer readout
- **Required hardware** — Verified single-motor bench setup from Days 15–16
- **Mandatory practical exercise** — Measure signed speed in counts per second at two steady commands
- **Optional exercise** — Convert to physical units after counts per revolution are verified
- **Debugging exercise** — Check a supplied sample that crosses the counter wrap boundary
- **Interview questions** — How does sample period affect resolution? Why keep units explicit?
- **Acceptance criteria** — Two speed values are reproducible and the wrap example yields the expected signed delta.
- **Expected Git commit** — `feat: measure signed motor speed`

### Day 18 — PID speed control

- **Learning objectives** — Evaluate one wheel's response to a speed step
- **C/C++ concepts** — Numeric limits, saturation, controller state
- **STM32 concepts** — Fixed-rate update and PWM actuation
- **Required hardware** — Verified single-motor bench setup, PC for logging
- **Mandatory practical exercise** — Compare open-loop and proportional-control traces for one safe speed step and explain the I and D terms
- **Optional exercise** — Add bounded integral action if the proportional loop is stable
- **Debugging exercise** — Identify saturation or oscillation in a trace
- **Interview questions** — What causes steady-state error? What is integral windup?
- **Acceptance criteria** — Record both traces, sample interval, output bounds, and one measured response characteristic. Stop remains effective.
- **Expected Git commit** — `feat: compare open-loop and proportional speed control`

### Day 19 — Embedded C++ architecture, composition, and RAII

- **Learning objectives** — Separate control logic from access to a peripheral
- **C/C++ concepts** — Composition, references, constructors, destructors, resource ownership
- **STM32 concepts** — Peripheral handle lifetime and startup order
- **Required hardware** — PC, CubeIDE and ARM toolchain
- **Mandatory practical exercise** — Refactor one exercise into a controller composed with a small dependency and demonstrate scoped cleanup with a resource test double
- **Optional exercise** — Compare a concrete dependency with an interface
- **Debugging exercise** — Trace destruction order in a short scope
- **Interview questions** — What problem does RAII solve? When does composition help testing?
- **Acceptance criteria** — Existing exercise behavior is preserved and the recorded scope trace shows cleanup exactly once.
- **Expected Git commit** — `refactor: separate controller logic and practice scoped cleanup`

### Day 20 — Finite state machines

- **Learning objectives** — Define explicit motor enable and fault transitions
- **C/C++ concepts** — enum class, switch, state and event types
- **STM32 concepts** — Foreground event processing and tick input
- **Required hardware** — PC, ARM toolchain, NUCLEO-F411RE if observing states on target
- **Mandatory practical exercise** — Write a small stopped, running, and fault state machine and exercise event sequences with motor output disabled
- **Optional exercise** — Add a deliberate fault-reset event
- **Debugging exercise** — Find an illegal transition in an event trace
- **Interview questions** — What distinguishes an event from a state? How do you handle unsupported events?
- **Acceptance criteria** — Startup, start, stop, and fault sequences match the transition table. A fault disallows a start event.
- **Expected Git commit** — `feat: model motor enable and fault states`

### Day 21 — Host-based tests and Week 3 assessment

- **Learning objectives** — Test pure logic independently of hardware and explain prior motor results
- **C/C++ concepts** — Assertions, deterministic fixtures, boundary cases
- **STM32 concepts** — Separate timer and encoder dependencies from logic under test
- **Required hardware** — Windows PC with verified native C/C++ compiler
- **Mandatory practical exercise** — Run unit tests for normal and wraparound speed deltas and a fault transition
- **Optional exercise** — Test saturation or add a parameterized case
- **Debugging exercise** — Make one expectation fail and interpret the test output before restoring it
- **Interview questions** — What distinguishes a unit test from an integration test? Why inject time or counts?
- **Acceptance criteria** — Tests pass on Windows, one failure is diagnosed, and recorded evidence covers direction, speed sign, and safe bench stop.
- **Expected Git commit** — `test: cover speed and fault logic for week three assessment`

## Week 4 — Scheduling, integration, and portfolio

### Day 22 — FreeRTOS fundamentals and tasks

- **Learning objectives** — Observe independent periodic work and understand scheduling
- **C/C++ concepts** — Task functions, arguments, state lifetime
- **STM32 concepts** — Scheduler, ticks, task states, periodic execution
- **Required hardware** — NUCLEO-F411RE and PC
- **Mandatory practical exercise** — If gated in, run two tasks with distinct cadences. Otherwise measure two periodic jobs in the bare-metal loop.
- **Optional exercise** — Measure timing jitter
- **Debugging exercise** — Diagnose one work item that fails to yield or return promptly
- **Interview questions** — What distinguishes ready from blocked? Why does busy waiting affect other work?
- **Acceptance criteria** — Both cadences are distinguishable in a time trace and the learner explains which execution path was used.
- **Expected Git commit** — `feat: observe two periodic workloads`

### Day 23 — Queues, mutexes, and semaphores

- **Learning objectives** — Choose a synchronization primitive based on data and ownership
- **C/C++ concepts** — Value copying, shared state and ownership
- **STM32 concepts** — Queue handoff, mutex ownership, semaphore signaling
- **Required hardware** — NUCLEO-F411RE and PC or debugger
- **Mandatory practical exercise** — If gated in, transfer numbered samples through a bounded queue. Otherwise implement a bounded foreground buffer and trace producer and consumer updates.
- **Optional exercise** — Compare a mutex-protected resource and a semaphore-signaled event
- **Debugging exercise** — Force a full buffer and inspect overflow handling
- **Interview questions** — When is a queue preferable to a semaphore? Who releases a mutex?
- **Acceptance criteria** — Order is preserved and overflow behavior is documented and observed.
- **Expected Git commit** — `feat: verify bounded sample handoff`

### Day 24 — Task priorities, synchronization, and stack

- **Learning objectives** — Detect work that jeopardizes timing or memory
- **C/C++ concepts** — Automatic storage, local buffer lifetime, bounded work
- **STM32 concepts** — Priorities, blocking, stack watermark and synchronization
- **Required hardware** — NUCLEO-F411RE with debugger
- **Mandatory practical exercise** — If gated in, vary two task priorities under load and inspect stack high-water marks. Otherwise measure foreground service latency under load and inspect available stack evidence.
- **Optional exercise** — Explore priority inversion with a controlled example
- **Debugging exercise** — Find an overdue work item in a timing trace
- **Interview questions** — What is priority inversion? What does a stack high-water mark show?
- **Acceptance criteria** — Evidence records behavior before and after one workload change, including observed timing and available stack measurements.
- **Expected Git commit** — `test: inspect workload timing and stack usage`

### Day 25 — Communication protocol and telemetry

- **Learning objectives** — Specify a minimum command and telemetry frame
- **C/C++ concepts** — Parsing, bounds checks, explicit numeric units
- **STM32 concepts** — UART receive handling and periodic telemetry scheduling
- **Required hardware** — PC, NUCLEO-F411RE and a verified serial path
- **Mandatory practical exercise** — Define and exchange one command and one telemetry frame with an explicit size limit and validation rule
- **Optional exercise** — Add a sequence field or integrity check
- **Debugging exercise** — Inject a malformed frame before a valid one
- **Interview questions** — How does a receiver recover framing? Where should command validation happen?
- **Acceptance criteria** — Valid frames work in both directions. The bad frame is rejected and the following valid frame is accepted.
- **Expected Git commit** — `feat: exchange bounded commands and telemetry`

### Day 26 — Watchdog, timeouts, and obstacle response

- **Learning objectives** — Verify stop behavior when commands or sensor inputs indicate a fault
- **C/C++ concepts** — Elapsed-time arithmetic, error states, startup defaults
- **STM32 concepts** — Watchdog reset behavior, command deadline, sensor input path
- **Required hardware** — PC, NUCLEO-F411RE, verified bench motor setup and obstacle sensor if ready
- **Mandatory practical exercise** — Exercise command timeout and obstacle stop with motors disabled first, using a fixture if the sensor is unverified. Confirm the bench stop after readiness checks.
- **Optional exercise** — Trigger a watchdog reset with motors disabled and inspect restart behavior
- **Debugging exercise** — Replay invalid commands and confirm they cannot keep the motor active
- **Interview questions** — How does a watchdog differ from a command timeout? What state follows reset?
- **Acceptance criteria** — Observed output goes to stop within the agreed deadline on message loss and on obstacle input. Fixture and physical evidence are recorded separately.
- **Expected Git commit** — `feat: verify timeout and obstacle stop behavior`

### Day 27 — Differential drive and odometry

- **Learning objectives** — Relate wheel motion to robot motion
- **C/C++ concepts** — Units, signed arithmetic, pose representation
- **STM32 concepts** — Two encoder channels and synchronized sampling
- **Required hardware** — PC, two verified Yahboom TT encoder motors and chassis for physical validation
- **Mandatory practical exercise** — Run straight and turn cases using recorded or synthetic wheel data and explain the resulting pose change
- **Optional exercise** — Compare a short physical path once geometry and the drivetrain are verified
- **Debugging exercise** — Identify a swapped wheel sign in a replay
- **Interview questions** — Why does wheel slip affect odometry? Which dimensions determine the model?
- **Acceptance criteria** — Equal wheel motion preserves heading and opposite motion rotates the estimated pose. Physical accuracy remains pending until measured.
- **Expected Git commit** — `feat: validate differential drive odometry cases`

### Day 28 — Python desktop application integration

- **Learning objectives** — Send a command and display live telemetry
- **C/C++ concepts** — Wire-format compatibility with the firmware parser
- **STM32 concepts** — Serial transport, framing, command cadence
- **Required hardware** — Windows PC with verified Python interpreter and serial path, NUCLEO-F411RE or protocol fixture
- **Mandatory practical exercise** — Use a minimal Python command-line client to send one command and display one telemetry value
- **Optional exercise** — Add logging or a simple GUI
- **Debugging exercise** — Disconnect the serial path and inspect client and firmware behavior
- **Interview questions** — How do you keep a client and firmware protocol compatible? What should happen on disconnect?
- **Acceptance criteria** — Command and telemetry are observed in one session and disconnect is reported. Physical timeout evidence is recorded when a target is connected.
- **Expected Git commit** — `feat: add Python command and telemetry client`

### Day 29 — Integration testing and CI

- **Learning objectives** — Repeat a build and test workflow independently
- **C/C++ concepts** — Deterministic inputs, exit statuses, test boundaries
- **STM32 concepts** — Build artifacts and hardware integration evidence
- **Required hardware** — Windows PC, native and ARM toolchains, verified robot bench for target tests
- **Mandatory practical exercise** — Run a scripted build and unit test locally, draft the CI job, and record one protocol-to-stop integration case
- **Optional exercise** — Run extra malformed input or obstacle cases
- **Debugging exercise** — Diagnose a failing clean build or test from its log
- **Interview questions** — Which tests can run in CI without a robot? What makes a build reproducible?
- **Acceptance criteria** — A clean local build and test run use documented commands, the CI job describes equivalent steps, and the integration result identifies any fixture limitations.
- **Expected Git commit** — `test: validate repeatable build and integration workflow`

### Day 30 — GitHub documentation, demonstration, and interview

- **Learning objectives** — Present project evidence and answer role-relevant questions
- **C/C++ concepts** — Explain a C bug, a C++ design choice, and a testing boundary
- **STM32 concepts** — Explain a peripheral trace and the stop behavior
- **Required hardware** — PC, verified robot or recorded evidence
- **Mandatory practical exercise** — Prepare the local GitHub-facing README, give a short demonstration, and answer three interview questions using project evidence
- **Optional exercise** — Record a demo clip or draft an application summary
- **Debugging exercise** — Rehearse explaining a real failure and its diagnosis from project evidence
- **Interview questions** — How did you verify safe stop? What trade-off did you make in the controller? How would you debug missing encoder counts?
- **Acceptance criteria** — README covers prerequisites, build, tests, and current limitations. The demo shows available evidence and the learner can explain one open issue.
- **Expected Git commit** — `docs: prepare portfolio demonstration and interview notes`
