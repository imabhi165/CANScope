# CANScope Architecture

**Status:** Proposed architecture. This document records intended component boundaries; implementation may refine them as constraints become clear.

## Context

CANScope receives CAN frames on Linux, decodes them using DBC definitions, persists telemetry, and makes data available through query and live interfaces. The initial target is a single Linux host using `vcan0`.

## Components

### C CAN capture agent

- Open a Linux SocketCAN raw socket.
- Resolve and bind to a configured CAN interface.
- Read CAN frames and validate the returned frame size.
- Preserve identifier flags, DLC, payload, and timestamp metadata.
- Handle interruption, socket errors, and graceful shutdown.
- Later, forward frames over a local IPC channel.

The initial agent is receive-only. It does not parse DBC files, own API logic, or connect directly to PostgreSQL.

### Go processing service

- Accept frame envelopes from the IPC transport.
- Validate frame metadata and message structure.
- Route frames to a decoder using bus/interface and CAN identifier context.
- Load and manage DBC definitions.
- Decode raw signal values and apply factor and offset.
- Expose APIs and publish telemetry events.

### DBC parser and decoder

The decoder will be developed in stages. Planned concerns include message identifier/length, signal start bit and length, Intel and Motorola byte order, signed and unsigned values, factor, offset, unit, physical limits, and multiplexing in a later iteration.

Common physical conversion:

`physical = raw × factor + offset`

Bit extraction must explicitly handle byte order and signedness. It must not depend on host CPU endianness.

### Storage

PostgreSQL is planned to retain raw frame events (bus/interface, identifier, flags, DLC, payload, timestamp), decoded signal samples (name, physical value, unit, associated event), and DBC metadata/version information. Schema, indexes, retention, and partitioning will be decided with the persistence milestone based on actual query patterns.

### API, WebSocket, and dashboard

The Go HTTP API will support management and historical queries. A WebSocket layer will publish live telemetry. The React + TypeScript dashboard is planned to show live frame activity, decoded signals, interface state, historical charts, and error/diagnostic information.

## Data flow

1. A CAN frame arrives on `vcan0` or another configured SocketCAN interface.
2. The C agent receives it from a raw SocketCAN socket.
3. The agent validates the frame and adds capture metadata.
4. The agent sends a defined envelope to Go over a Unix domain socket.
5. Go validates the envelope and dispatches it to the DBC decoder.
6. Raw frame metadata and decoded values are persisted.
7. HTTP serves historical queries and WebSocket publishes live updates.
8. The dashboard consumes API responses and live events.

## IPC contract considerations

Define and version the IPC contract before coupling the components. It should specify protocol version, bus/interface identity, CAN identifier and flags, frame kind, DLC and payload, timestamp value/unit/clock source, message framing, maximum size, and malformed-message behaviour.

Do not write an in-memory C struct and assume Go shares its padding, alignment, or endianness. Encode fields explicitly.

## Reliability and observability

Plan for unavailable interfaces, socket/read failures, SIGINT/SIGTERM, IPC disconnects and reconnects, invalid/unsupported frames, DBC parse failures, unknown IDs, slow consumers, bounded queues, structured logs, and explicit dropped-frame accounting. Document whether timestamps are host receive timestamps or kernel/hardware timestamps.

## Security and safety

- Restrict Unix socket filesystem permissions.
- Validate all IPC input, including local processes.
- Use parameterized database operations.
- Keep credentials out of source control.
- Start in passive/read-only mode.
- Use virtual CAN in automated tests.
- Do not represent the project as safety-certified.

## Deployment evolution

Initially run directly on Linux to simplify SocketCAN access. Later, Docker Compose may manage Go, PostgreSQL, and the dashboard. The capture agent may remain host-side or require explicit CAN interface/device access when containerized. Decide this after a working prototype and document required privileges.
