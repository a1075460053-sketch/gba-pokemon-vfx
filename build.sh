#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
out="${OUT:-build}"
mkdir -p "$out"
compiler=${CXX:-g++}
"$compiler" -std=c++20 -O2 -fPIC -shared -Ieffects/source/firehit63 effects.cpp c_api.cpp z_moves/native/ice_beam.cpp streams/stream.cpp effects/wrappers/*.cpp primitives/body/mantle.cpp effects/source/orb63/element_ball.cpp -o "$out/libgba_vfx.so" -lz
for spec in "body:check"; do
 name=${spec%:*}
 "$compiler" -std=c++20 -O2 "primitives/$name/${spec#*:}.cpp" -L"$out" -lgba_vfx -Wl,-rpath,"$(realpath "$out")" -o "$out/test_$name"
 "$out/test_$name"
done
"$compiler" -std=c++20 -O2 -I. tests/materials.cpp -L"$out" -lgba_vfx -Wl,-rpath,"$(realpath "$out")" -o "$out/test_materials"
"$out/test_materials"
