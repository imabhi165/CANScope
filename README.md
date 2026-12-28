# CANScope

**A Linux-based CAN monitoring and telemetry gateway built around SocketCAN, C, Go, and PostgreSQL.**

> **Status:** Documentation and project scaffold only. Implementation has not started. Planned capabilities below are goals, not claims of completed functionality.

## Problem statement

Controller Area Network (CAN) is widely used by embedded controllers and electronic control units (ECUs). During development, integration, and diagnostics, engineers need to observe bus traffic, understand frame payloads, decode raw values into engineering signals, and inspect behaviour over time.

Raw CAN frames provide identifiers, data lengths, and bytes, but not necessarily their engineering meaning. DBC (CAN database) files describe messages and signals, including bit layout, scaling, offsets, and units. A useful monitoring workflow therefore needs reliable frame capture, DBC-based decoding, telemetry storage, and interfaces for live and historical inspection.

## Proposed solution

CANScope is planned as a modular, Linux-native pipeline:

1. **C capture agent** reads frames from Linux SocketCAN. Development starts with the virtual interface `vcan0`, requiring no physical CAN hardware.
2. **Go processing service** receives validated frames over a local IPC boundary, manages DBC definitions, and decodes signals.
3. **PostgreSQL** stores raw frames and decoded telemetry for historical queries.
4. **Go HTTP API and WebSocket stream** expose management/query operations and live updates.
5. **React + TypeScript dashboard** provides a future interface for frames, signals, and communication activity.

The initial C-to-Go transport is planned to use a Unix domain socket. The initial agent is passive/read-only and will not transmit CAN frames.

## Architecture

```text
Linux SocketCAN (vcan0 initially)
             |
             v
    +------------------+
    | C capture agent  |
    +------------------+
             |
       Unix domain socket
             |
             v
    +------------------+       +------------------+
    | Go processing    |------>| DBC parser and   |
    | service          |       | signal decoder   |
    +------------------+       +------------------+
             |
       +-----+----------------------+
       |                            |
       v                            v
 +-------------+              +-------------+
 | PostgreSQL  |              | REST API /  |
 | telemetry   |              | WebSocket   |
 +-------------+              +-------------+
                                    |
                                    v
                           React + TypeScript
                              dashboard
```

## Technology stack

| Area | Technology | Responsibility |
|---|---|---|
| CAN capture | C, Linux SocketCAN | Receive CAN frames |
| Local IPC | Unix domain sockets | C-to-Go communication |
| Processing | Go | Validation, DBC parsing, decoding, service logic |
| Persistence | PostgreSQL | Raw and decoded telemetry |
| APIs | Go HTTP server | Management and historical queries |
| Live updates | WebSocket | Real-time event delivery |
| Dashboard | React + TypeScript | Monitoring and visualisation |
| Build/test | CMake, GCC, Go test, CTest | Builds and automated tests |
| Local services | Docker Compose (planned) | Reproducible dependencies |
| CI | GitHub Actions (planned) | Build and quality checks |

## Repository layout

```text
CANScope/
├── agent/
│   ├── include/              # C agent headers
│   ├── src/                  # SocketCAN capture and IPC code
│   └── CMakeLists.txt
├── cmd/canscope-server/      # Go service entry point (planned)
├── internal/
│   ├── can/                  # Frame types and validation
│   ├── dbc/                  # DBC parser and decoder
│   ├── transport/            # IPC transport
│   ├── telemetry/            # Telemetry processing
│   ├── storage/              # PostgreSQL access
│   ├── api/                  # HTTP API
│   └── websocket/             # Live telemetry
├── web/frontend/             # React + TypeScript UI (planned)
├── configs/
├── deployments/
├── docs/
│   ├── architecture.md
│   ├── requirements.md
│   └── decisions/
├── migrations/
├── scripts/
├── testdata/
└── .github/workflows/
```

## Development roadmap

| Milestone | Scope | Completion evidence |
|---|---|---|
| 0. Foundation | Problem, architecture, repository, development notes | Clear scope and reproducible project structure |
| 1. SocketCAN capture | Configure `vcan0`; implement C raw-socket receiver | CMake build; print ID/DLC/payload; handle errors and SIGINT; verify with `candump` |
| 2. C-to-Go IPC | Versioned frame envelope over Unix domain socket | Go receives validated frames; disconnect and malformed-input tests |
| 3. DBC parser/decoder | Parse message/signal definitions and decode payloads | Tests for byte order, signedness, scaling, offset, and invalid definitions |
| 4. Backend/storage | Go APIs and PostgreSQL schema/migrations | Persist raw frames and decoded samples; query historical telemetry |
| 5. Real-time UI | WebSocket and React dashboard | Live frame/signal view with connection and error states |
| 6. Reliability | Logging, metrics, benchmarks, containers, CI, docs | Repeatable build/test and documented operational behaviour |

## Getting started

### Prerequisites

Linux with SocketCAN and virtual CAN support, GCC, CMake, Make, Git, Go (for later milestones), `iproute2`, and `can-utils` (`candump` and `cansend`).

On Arch Linux, install the core tools:

```bash
sudo pacman -S --needed base-devel gcc cmake make git go iproute2
```

Install `can-utils` from a package source appropriate for your system. If Pacman cannot find it, check your repository configuration and review AUR build scripts before installing community packages.

### Create a virtual CAN interface

```bash
sudo modprobe vcan
sudo ip link add dev vcan0 type vcan
sudo ip link set vcan0 up
ip -details link show vcan0
```

If `vcan0` already exists, simply bring it up:

```bash
sudo ip link set vcan0 up
```

### Generate a test frame

Terminal 1:

```bash
candump vcan0
```

Terminal 2:

```bash
cansend vcan0 123#6400320001000000
```

This validates the virtual interface and CAN utilities; it does not yet exercise CANScope application code.

## Design and safety principles

- Use SocketCAN as the Linux-native CAN interface.
- Keep capture, IPC, decoding, storage, and API responsibilities separated.
- Explicitly encode the C-to-Go protocol; do not assume C struct memory layout matches Go.
- Test with deterministic fixtures and `vcan0`.
- Start as a passive monitor; no transmission to live vehicle/device networks.
- Validate all IPC input and handle malformed frames, disconnects, and slow consumers.
- Add performance targets only after measuring a working implementation.

## Documentation

- [Architecture](docs/architecture.md)
- [Requirements](docs/requirements.md)
- [Architecture decision record 0001](docs/decisions/0001-initial-architecture.md)

## Current status

- [x] Repository and initial scope
- [x] Problem statement and proposed architecture
- [x] Milestones and development setup
- [ ] C SocketCAN capture agent
- [ ] C-to-Go IPC
- [ ] DBC parsing and decoding
- [ ] PostgreSQL persistence and APIs
- [ ] WebSocket streaming and dashboard
- [ ] CI and deployment

## License

No license has been selected yet. Until a license is added, no open-source reuse permission is granted by default.
