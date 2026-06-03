# SPDX-FileCopyrightText: 2003 Argonne National Laboratory
#
# SPDX-License-Identifier: EPICS

TOP=../..

include $(TOP)/configure/CONFIG
#----------------------------------------
#  ADD MACRO DEFINITIONS AFTER THIS LINE
#=============================

#=============================
# Build the IOC application

PROD_IOC = tempSim
# tempSim.dbd will be created and installed
DBD += tempSim.dbd

# tempSim.dbd will be made up from these files:
tempSim_DBD += base.dbd
tempSim_DBD += qsrv.dbd
tempSim_DBD += mcpServer.dbd
tempSim_DBD += tempSimRegister.dbd

# MCP Server for AI tool integration
tempSim_LIBS += mcpServer

# QSRV + pvAccess for serving PVs over pvAccess protocol
tempSim_LIBS += qsrv
tempSim_LIBS += pvAccess pvAccessCA pvAccessIOC pvData nt

# tempSim_registerRecordDeviceDriver.cpp derives from tempSim.dbd
tempSim_SRCS += tempSim_registerRecordDeviceDriver.cpp
tempSim_SRCS += pid_control.c

# Build the main IOC entry point on workstation OSs.
tempSim_SRCS_DEFAULT += tempSimMain.cpp
tempSim_SRCS_vxWorks += -nil-

# Add support from base/src/vxWorks if needed
#tempSim_OBJS_vxWorks += $(EPICS_BASE_BIN)/vxComLibrary

# Finally link to the EPICS Base libraries
tempSim_LIBS += $(EPICS_BASE_IOC_LIBS)

#===========================

include $(TOP)/configure/RULES
#----------------------------------------
#  ADD RULES AFTER THIS LINE

