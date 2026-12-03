#pragma once
#include "snes/metatile_background.h"
static const SnesTileEquality kX3DoorEqual[] = {
    {1,0,0x4000}, {3,2,0x4000}, {5,4,0x4000}, {6,4,0x8000},
    {7,4,0xc000}, {8,2,0x8000}, {9,3,0x8000}, {10,0,0x8000}, {11,1,0x8000},
};
static const SnesTileDifference kX3DoorDifferent[] = {
    {0,2,1023}, {4,0,1023}, {4,2,1023},
};
static const SnesTilePattern kX3DoorPattern = {
    2,6,9,3,kX3DoorEqual,kX3DoorDifferent
};
static const SnesMetatileProfile kX3BackgroundProfile = {
    {{0xe800,0x2800,0x09c5,0x1e5d,0x1e60,0x51,0x5000},
      {0xec00,0xa600,0x09c8,0x1e9d,0x1ea0,0x59,0x5800}},
    5,5,5,1,(1u<<1)|(1u<<2),&kX3DoorPattern
};
