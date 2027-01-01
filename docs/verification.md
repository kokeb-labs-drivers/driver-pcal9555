# Verification

**Requirements traced to host tests; not verified on hardware; not certified.**

Each requirement of this component, and the host tests that verify it. This page shows the links
only. The results are in the `traceability` artifact of each CI run, read from that run.

This page is generated from `docs/requirements.yml` and the tags in the tests; do not edit it.

| Count | |
| --- | --- |
| Requirements | 17 |
| Approved by a person | 0 of 17 |
| Safety requirements | 11 |
| With at least one linked test | 17 |
| Verified on hardware | 0 of 17 (not run) |

A link is a claim that the test proves the requirement; a reviewer decides whether it does. The host
tests run against a model written from the datasheet, so a pass says nothing about a real chip.

## Matrix

| Requirement | Linked tests | Hardware |
| --- | --- | --- |
| [REQ-PCAL9555-001](#req-pcal9555-001) | 2 | not run |
| [REQ-PCAL9555-002](#req-pcal9555-002) | 3 | not run |
| [REQ-PCAL9555-003](#req-pcal9555-003) | 5 | not run |
| [REQ-PCAL9555-004](#req-pcal9555-004) | 4 | not run |
| [REQ-PCAL9555-005](#req-pcal9555-005) | 2 | not run |
| [REQ-PCAL9555-006](#req-pcal9555-006) | 2 | not run |
| [REQ-PCAL9555-007](#req-pcal9555-007) | 3 | not run |
| [REQ-PCAL9555-008](#req-pcal9555-008) | 2 | not run |
| [REQ-PCAL9555-009](#req-pcal9555-009) | 2 | not run |
| [REQ-PCAL9555-010](#req-pcal9555-010) | 5 | not run |
| [REQ-PCAL9555-011](#req-pcal9555-011) | 2 | not run |
| [REQ-PCAL9555-012](#req-pcal9555-012) | 2 | not run |
| [REQ-PCAL9555-013](#req-pcal9555-013) | 3 | not run |
| [REQ-PCAL9555-014](#req-pcal9555-014) | 3 | not run |
| [REQ-PCAL9555-015](#req-pcal9555-015) | 4 | not run |
| [REQ-PCAL9555-016](#req-pcal9555-016) | 4 | not run |
| [REQ-PCAL9555-017](#req-pcal9555-017) | 8 | not run |

## Start and stop

### REQ-PCAL9555-001

The constructor does no I/O, and before a successful `EnsureInitialized()` every call that touches the chip returns
`NotInitialized` and sends nothing.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)
- **Safety requirement.** If it fails: A pin is driven or reconfigured before the application started the chip.
- **Code:** `src/pcal9555.ipp`

Tests:

- Every I/O call returns NotInitialized before EnsureInitialized (`tests/test_pcal9555.cpp`)
- The constructor does no I/O (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-002

An invalid `Config`, or an address outside 0x20 to 0x27, returns an error before any bus traffic.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.1 (device address), p. 5; design decision

Tests:

- An address outside 0x20 to 0x27 is rejected before any I/O (`tests/test_pcal9555.cpp`)
- An invalid stored configuration is InvalidArgument without I/O, every time (`tests/test_pcal9555.cpp`)
- Validate rejects values that are not enumerators (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-003

`EnsureInitialized()` fails with no part, a floating, stuck or deaf bus, a register that does not read back what was
written, or a PCA9555 configured as a PCAL9555A.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.2 (registers), Table 4, pp. 5-6; design decision (the part has no ID register)
- **Safety requirement.** If it fails: A missing or different part is accepted and its readings are taken as pin
  states.
- **Code:** `src/pcal9555.ipp`

Tests:

- A PCA9555 configured as a PCAL9555A fails the start before any write (`tests/test_pcal9555.cpp`)
- A floating, stuck or deaf bus never passes the start (`tests/test_diagnostics.cpp`)
- A register that does not hold what was written is DeviceIdMismatch (`tests/test_pcal9555.cpp`)
- An identity pattern that reads back as another value is DeviceIdMismatch (`tests/test_pcal9555.cpp`)
- Reserved bits of 0x4F reading 1 is DeviceIdMismatch (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-004

A successful start leaves every register the driver owns equal to the `Config`, and a later call returns `Ok` with
no I/O. `Config{}` equals the power-up values, so it changes nothing on a fresh chip.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, Table 4 (power-up defaults), p. 6
- **Safety requirement.** If it fails: A pin comes up with another direction or level than configured.
- **Code:** `src/pcal9555.ipp`

Tests:

- A second EnsureInitialized does no I/O (`tests/test_pcal9555.cpp`)
- After a failed start the next EnsureInitialized starts again from scratch (`tests/test_pcal9555.cpp`)
- Config{} is the power-up state, so the start leaves a fresh chip unchanged (`tests/test_pcal9555.cpp`)
- EnsureInitialized writes a whole configuration (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-005

`Deinitialize()` makes every pin a high-impedance input and leaves the driver uninitialised, also when that write
fails.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.2.5 (configuration register pair), p. 7
- **Safety requirement.** If it fails: A load stays driven after the application stopped the driver.
- **Code:** `src/pcal9555.ipp`

Tests:

- A failed Deinitialize still leaves the driver uninitialised (`tests/test_pcal9555.cpp`)
- Deinitialize makes every pin an input and keeps the configuration (`tests/test_pcal9555.cpp`)

## Pins

### REQ-PCAL9555-006

`SetDirection()`, `SetOutputs()` and `ToggleOutputs()` change the pins in their mask and no other pin;
`WriteOutputs()` sets every output latch to the given levels.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.2.3 to 6.2.5, p. 7
- **Safety requirement.** If it fails: Another pin switches.
- **Code:** `src/pcal9555.ipp`

Tests:

- SetDirection and SetOutputs change only the pins in the mask (`tests/test_pcal9555.cpp`)
- WriteOutputs and ToggleOutputs (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-007

`SetDirection()` writes the output mode and the output levels before it turns a pin into an output.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.2.12 (output port configuration), p. 12
- **Safety requirement.** If it fails: A new output drives the wrong level or mode for a moment.
- **Code:** `src/pcal9555.ipp`

Tests:

- A reset between the check and the writes still turns no pin on at the reset level (`tests/test_reset.cpp`)
- On a PCA9555 SetDirection writes the output pair before the configuration pair (`tests/test_reset.cpp`)
- SetDirection sends 0x4F, the output pair and the configuration pair, then reads back (`tests/test_reset.cpp`)

### REQ-PCAL9555-008

`ReadInputs()` and `ReadPin()` return the levels at the pins, with the polarity inversion applied.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.2.2 and 6.2.4, p. 7

Tests:

- Polarity inversion inverts how input pins read (`tests/test_pcal9555.cpp`)
- ReadInputs and ReadPin return the pin levels, outputs included (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-009

A mask of 0, a pin above 15 or a value that is not an enumerator returns `InvalidArgument` and sends nothing.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- A Verify value that is not an enumerator is InvalidArgument, with no I/O (`tests/test_pcal9555.cpp`)
- A mask of 0 or a pin out of range is InvalidArgument without I/O (`tests/test_pcal9555.cpp`)

## Agile I/O

### REQ-PCAL9555-010

The drive strength, pull resistor, input latch, interrupt mask and output mode calls set the requested pins or port
of a PCAL9555A.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.2.6 to 6.2.12, pp. 9-12

Tests:

- A latched input keeps the level that raised the interrupt until it is read (`tests/test_pcal9555.cpp`)
- Interrupts: masked at power-up, raised by an unmasked input, cleared by reading (`tests/test_pcal9555.cpp`)
- Open-drain outputs only pull low and let a high float to the external level (`tests/test_pcal9555.cpp`)
- SetDriveStrength writes two bits per pin across both pairs (`tests/test_pcal9555.cpp`)
- SetPull selects before it enables, and None only disconnects (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-011

On a driver configured for the PCA9555, every Agile I/O call returns `Unsupported` and sends nothing, and a `Config`
with an Agile I/O field off its power-up value is refused.

- **Status:** proposed, version 1
- **Source:** PCA9555 data sheet (no Agile I/O registers); design decision

Tests:

- Every Agile I/O call is Unsupported without I/O on a PCA9555 (`tests/test_pcal9555.cpp`)
- Validate refuses Agile I/O fields for a PCA9555 (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-012

With an unmasked input, reading the inputs first reads the interrupt status, so no interrupt source is lost; the
sources stay latched until `ClearLatchedInterrupts()`.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.2.11 and 6.5, pp. 12 and 14
- **Safety requirement.** If it fails: An input change is cleared by the read and the application never learns of
  it.
- **Code:** `src/pcal9555.ipp`

Tests:

- Every interrupt status read is ORed into the latch until ClearLatchedInterrupts (`tests/test_diagnostics.cpp`)
- With interrupts unmasked, an input read first latches the interrupt status (`tests/test_reset.cpp`)

## Faults

### REQ-PCAL9555-013

`CheckForReset()`, `SetDirection()`, `ApplyConfig()` and a setter about to rewrite the checked register return
`DeviceReset` after a power-on reset, write nothing and leave the driver uninitialised.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 6.4 (power-on reset), p. 13
- **Safety requirement.** If it fails: Outputs are switched on a chip that silently lost its configuration.
- **Code:** `src/pcal9555.ipp`

Tests:

- After a power-on reset SetDirection returns DeviceReset and turns no output on (`tests/test_reset.cpp`)
- CheckForReset reads one register and finds a reset in every part of the copy (`tests/test_reset.cpp`)
- Every setter of a sentinel register reports the reset before writing (`tests/test_reset.cpp`)

### REQ-PCAL9555-014

With `Verify::ReadBack`, and always in `ApplyConfig()`, a write the chip acknowledged and lost returns
`WriteMismatch`.

- **Status:** proposed, version 1
- **Source:** PCAL9555A data sheet, 7.2 (reading the port registers), p. 14; design decision (opt-in)
- **Safety requirement.** If it fails: A lost write is reported as done.
- **Code:** `src/pcal9555.ipp`

Tests:

- A write the chip acknowledges but loses is reported as WriteMismatch (`tests/test_pcal9555.cpp`)
- ApplyConfig reports a register that does not take the value (`tests/test_pcal9555.cpp`)
- With Verify::ReadBack, every setter verifies its write (`tests/test_pcal9555.cpp`)

### REQ-PCAL9555-015

After a failed write the driver treats the register as unknown and reads it before a call builds on it.

- **Status:** proposed, version 1
- **Source:** Design decision
- **Safety requirement.** If it fails: A later call writes back a stale copy and changes pins.
- **Code:** `src/pcal9555.ipp`

Tests:

- A failed ApplyConfig leaves the riskier configuration, read before it is built on (`tests/test_pcal9555.cpp`)
- A failed direction write that arrived: the pin counts as an output, read before reuse
  (`tests/test_failed_writes.cpp`)
- A failed output write: the copy holds the written level and Toggle reads first (`tests/test_failed_writes.cpp`)
- Each read before reuse that fails is the call's error, and nothing is written (`tests/test_failed_writes.cpp`)

### REQ-PCAL9555-016

Every failed port transfer is an error, `NoDevice` when the port reports an address NACK and `Bus` otherwise; a
failed read returns no pin value.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)
- **Safety requirement.** If it fails: A failed read is taken as a pin state.
- **Code:** `src/pcal9555.ipp`

Tests:

- After the start a stuck or floating line is an error on every read path, never a value
  (`tests/test_diagnostics.cpp`)
- Every transfer of every operation can fail and is reported as Bus (BarePort) (`tests/test_bus_faults.cpp`)
- Every transfer of every operation can fail and is reported as Bus (FullPort) (`tests/test_bus_faults.cpp`)
- Nothing at the address is NoDevice with GetLastFailure, Bus without it (`tests/test_diagnostics.cpp`)

## Errors and port

### REQ-PCAL9555-017

A port that lacks a required hook, or has a hook with the wrong signature or without `noexcept`, does not compile.
The log and failure-report hooks are optional.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- compile\_fail\_get\_last\_failure\_misdeclared (`tests/compile_fail/get_last_failure_misdeclared.cpp`)
- compile\_fail\_get\_last\_failure\_no\_argument (`tests/compile_fail/get_last_failure_no_argument.cpp`)
- compile\_fail\_get\_last\_failure\_rvalue (`tests/compile_fail/get_last_failure_rvalue.cpp`)
- compile\_fail\_hook\_narrowed\_parameter (`tests/compile_fail/hook_narrowed_parameter.cpp`)
- compile\_fail\_hook\_not\_noexcept (`tests/compile_fail/hook_not_noexcept.cpp`)
- compile\_fail\_log\_not\_noexcept (`tests/compile_fail/log_not_noexcept.cpp`)
- compile\_fail\_log\_one\_argument (`tests/compile_fail/log_one_argument.cpp`)
- compile\_fail\_not\_a\_port (`tests/compile_fail/not_a_port.cpp`)
