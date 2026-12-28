# CANScope Requirements

**Status:** Initial requirements baseline. Refine this document as implementation and testing expose constraints.

## Purpose

Define the functional and non-functional requirements for a Linux CAN monitoring and telemetry gateway.

## Problem

Engineers need a repeatable way to observe CAN traffic, interpret raw frames through DBC definitions, and inspect live and historical telemetry. Raw frames alone do not contain signal names, engineering units, or scaled physical values.

## Scope

### In scope

- Receive frames from Linux SocketCAN.
- Develop and test first with `vcan0`.
- Transfer frames from a C agent to a Go service.
- Parse a documented subset of DBC.
- Decode raw payloads into physical signal values.
- Persist raw and decoded telemetry.
- Provide HTTP query/management APIs.
- Stream live telemetry to a browser dashboard.
- Include tests, build instructions, and operational documentation.

### Out of scope for the initial version

- Transmitting CAN frames or controlling ECUs.
- Safety-critical control or actuation.
- CAN FD until classic CAN support is stable and specified.
- Multi-host distributed ingestion.
- Cloud-hosted SaaS deployment.
- Full DBC language coverage from the first decoder release.

## Functional requirements

| ID | Requirement | Priority |
|---|---|---|
| FR-001 | Capture frames from a configured SocketCAN interface. | Must |
| FR-002 | Support `vcan0` as the first development interface. | Must |
| FR-003 | Preserve identifier, flags, DLC, payload, and capture timestamp metadata. | Must |
| FR-004 | Report interface, socket, and read errors. | Must |
| FR-005 | Stop cleanly on SIGINT/SIGTERM. | Must |
| FR-006 | Operate in passive receive-only mode initially. | Must |
| FR-007 | Communicate with Go over a documented local IPC protocol. | Must |
| FR-008 | Validate received frame envelopes in Go. | Must |
| FR-009 | Parse the supported DBC message and signal subset. | Must |
| FR-010 | Apply signal factor and offset. | Must |
| FR-011 | Explicitly define and test byte order and signedness. | Must |
| FR-012 | Persist raw frame events and decoded signal samples. | Should |
| FR-013 | Expose historical telemetry through HTTP APIs. | Should |
| FR-014 | Publish live telemetry over WebSocket. | Should |
| FR-015 | Display live frames and signals in a dashboard. | Should |
| FR-016 | Provide actionable logs and error states. | Should |

## Non-functional requirements

- **Correctness:** deterministic tests cover frame metadata and decoder calculations.
- **Reliability:** errors/disconnects are surfaced; bounded buffering is considered.
- **Performance:** measure capture/decode throughput before setting numeric targets.
- **Maintainability:** capture, transport, decoding, storage, and API remain modular.
- **Portability:** target Linux first and document kernel/toolchain assumptions.
- **Security:** validate IPC, use safe database access, and keep secrets out of Git.
- **Reproducibility:** document setup and provide automated build/test commands as components appear.
- **Safety:** default to virtual CAN and passive monitoring.

## Initial acceptance criteria

### Milestone 1 — SocketCAN capture

- Create and bring up `vcan0`.
- Observe test frames using `candump`.
- Build the C application with CMake and compiler warnings enabled.
- Report identifier, DLC, and payload for supported classic CAN frames.
- Handle socket setup/read errors and clean shutdown.
- Verify using virtual CAN; physical hardware is not required.

### Milestone 2 — IPC

- Define a versioned, explicitly encoded frame protocol.
- Receive frames in Go and reject malformed envelopes.
- Test normal delivery, disconnect/reconnect, and invalid input.

### Milestone 3 — DBC decoding

- Parse the documented DBC subset.
- Verify bit extraction, signedness, endianness, factor, and offset with fixtures.
- Return explicit errors for unsupported or malformed definitions.

Acceptance criteria for database, API, WebSocket, UI, CI, and deployment milestones will be expanded before those milestones begin.

## Open engineering decisions

- Timestamp source and representation.
- IPC framing and protocol versioning.
- DBC parser library versus focused in-house parser.
- Database retention and partitioning strategy.
- API authentication for local and remote deployments.
- Backpressure and loss accounting for slow consumers.
- Whether the capture agent remains host-side in container deployments.
