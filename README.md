# tempSimIOC

EPICS IOC simulating a temperature control loop with PID feedback. Exposes PVs over Channel Access and pvAccess, plus an MCP server for AI tool integration.

## Quick Start

```bash
make
cd iocBoot/ioc-tempSim && ../../bin/linux-x86_64/tempSim st.cmd
```

PVs use prefix `RackTemp:` — e.g. `RackTemp:SETPOINT-SP`, `RackTemp:TEMP-RB`, `RackTemp:CORR-RB`.

## Structure

| Path | Purpose |
|---|---|
| `tempSimApp/src/pid_control.c` | `simulate()` (plant model) + `pidControl()` (PID), registered as EPICS subroutine records |
| `tempSimApp/Db/tempSim.db` | Record definitions: setpoint, PID gains, enable, simulated temp, correction output, error, status |
| `iocBoot/ioc-tempSim/st.cmd` | IOC startup: loads dbd/db, `iocInit`, starts MCP server on port 5557 |
| `configure/RELEASE` | Points to `EPICS_BASE` and `MCPSERVER` |

## Dependencies

- EPICS Base — build and runtime
- [mcp-server-for-epics](https://github.com/sryu81/mcp-server-for-epics.git) — MCP server embedded in IOC for AI agent access to PVs

## Roadmap

- HTML-in-canvas OPI display (leveraging recent Chrome Canvas API for 2D drawing)
