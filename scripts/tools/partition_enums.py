import os

from enum import Enum

class PartitionType(Enum):
    APP = 0
    BOOTLOADER = 1
    DATA = 2
    XIP = 3
    NONE = 255

class PartitionSubType(Enum):
    SLOT0 = 0
    SLOT1 = 1
    TEXT = 2
    RODATA = 3
    NONE = 255

class PartitionAttribute(Enum):
    MINI = 0
    MAIN = 1
    NONE = 255

class PartitionCpuTarget(Enum):
    CPU0 = 0
    CPU1 = 1
    NONE = 255

class PartitionBootable(Enum):
    FLASH = 0
    RRAM = 1
    NONE = 255