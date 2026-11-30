#!/bin/bash
set -e

slangmosh --output shaders/slangmosh.hpp shaders/slangmosh.json --namespace PyroWave -O --strip
glslangValidator -V --target-env vulkan1.1 -Os -DPYROWAVE_MEASURE_BLOCKS --vn measure_blocks_spirv -o shaders/measure_blocks.inc shaders/block_packing.comp
slangmosh --output shaders/slangmosh_scaler.hpp Granite/video/slangmosh_encode.json --namespace PyroWave -O --strip
