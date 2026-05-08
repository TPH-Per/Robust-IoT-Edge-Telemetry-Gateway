# Project State - Robust IoT Edge Telemetry Gateway

**Date:** 2024-10-27
**Milestone:** Phase 1 Initialization

## Current Position
- Skeleton code exists with basic implementations of all major components.
- CMake and Docker build environments are functional.
- Basic tests exist for the queue.

## Recent Achievements
- Initial skeleton committed.
- Documentation for debugging journey started.

## Active Decisions
- D-01: Use C17 standard for all new code.
- D-02: Implement custom binary heartbeat protocol to replace string-based PING/PONG.
- D-03: Use capped exponential backoff for network operations.

## Blockers & Risks
- Risk: Potential race conditions in shutdown if atomic flags are not used. (Addressed in Phase 1)
- Risk: Memory leaks in telemetry serialization. (Addressed in Phase 2/8)

## Pending Todos
- [ ] Implement `stdatomic.h` integration.
- [ ] Refactor heartbeat protocol.
- [ ] Implement exponential backoff utility.
