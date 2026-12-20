#!/bin/sh
# The pictures of the examples, made on the computer by the examples' own code
# (sdk/tools/shot/shot.py, SDK v1.5.0). Run it again after changing one.
#   docs/img/make.sh            UVMC2_SDK=<another checkout> to use that one's tool and libraries
cd "$(dirname "$0")/../.." || exit 1
SHOT="${UVMC2_SDK:-sdk}/tools/shot/shot.py"
shot() { name=$1; shift; "$SHOT" "examples/$name" "$@" --out docs/img || exit 1; }
shot hello_uvmc2     30            --input "10-30:1"
shot curve_demo      5,149,200     --input "20:1 30-60:y127 160:1"
shot animation_demo  90
shot physics_demo    260           --input "90:1 120:3 150:3 180:2 220:2"
shot soft_demo       100           --input "60:1 80:3"
shot bone_demo       60            --input "20-300:y127"
shot scene_demo      60
shot fx_demo         118           --input "100:1"
shot occlusion_demo  60,61         --input "61:1"
shot geometry_card   10
shot playroom        260           --input "30:1 60:1"
