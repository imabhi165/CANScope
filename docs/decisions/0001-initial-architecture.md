# ADR 0001: Initial CANScope Architecture

- **Status:** Proposed
- **Date:** 2026-12-28

## Context

CANScope needs to receive Linux CAN frames, decode them using DBC definitions, persist telemetry, and expose query and live interfaces. The first prototype should be runnable without physical CAN hardware.

## Decision

Adopt a modular, single-host architecture:

- C for the Linux SocketCAN capture agent.
- Unix domain sockets for the initial local C-to-Go transport.
- Go for validation, DBC parsing/decoding, APIs, and orchestration.
- PostgreSQL for telemetry persistence.
- WebSocket for live updates.
- React + TypeScript for a future dashboard.
- `vcan0` as the default development/test interface.

## Rationale

SocketCAN is Linux's native CAN networking interface. A small C agent keeps the hardware-facing boundary explicit. Go provides a separate application/service layer. Unix domain sockets keep the initial prototype local. PostgreSQL supports historical structured queries, while a browser UI makes live and historical behaviour observable.

## Consequences

- IPC must be versioned and explicitly serialized; raw C struct memory is not a portable wire format.
- Container access to host CAN interfaces requires deliberate configuration.
- DBC coverage will be staged and documented rather than described as complete prematurely.
- Performance targets will be set using benchmarks, not assumptions.

## Safety constraint

The initial system is passive: it reads CAN frames and does not transmit onto a physical CAN bus.
