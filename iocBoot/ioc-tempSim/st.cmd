#!../../bin/linux-x86_64/tempSim

#- Temperature Monitor & Control IOC
#- Serves PVs over both Channel Access and pvAccess (QSRV)

## Register all support components
dbLoadDatabase "../../dbd/tempSim.dbd"
tempSim_registerRecordDeviceDriver(pdbbase)

## Load temperature control database
dbLoadRecords("../../db/tempSim.db", "P=RackTemp:")

## Initialize IOC
iocInit()

## Print loaded records
dbl

## Start MCP server for AI tool integration
mcpServerStart(5557)
