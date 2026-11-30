// SPDX-License-Identifier: MIT AND GPL-3.0-only
#pragma once
#include "pyrowave.h"

// Optional Vulkan encoder extension to the 101.0.0 base API.
#define PYROWAVE_PROGRESSIVE_ENCODER_VERSION 1

#ifdef __cplusplus
extern "C" {
#endif

// Managed Vulkan submission with an early, wire-compatible native bitstream prefix.
// Read prefix then detail in order before reusing this encoder context. The external
// release semaphore still signals completion of the entire frame.
PYROWAVE_PUBLIC_API pyrowave_result
pyrowave_encoder_encode_gpu_progressive(pyrowave_encoder encoder,
                                       const pyrowave_gpu_sync_operation *acquire,
                                       const pyrowave_gpu_sync_operation *release,
                                       const pyrowave_gpu_buffers *buffers,
                                       const pyrowave_rate_control *rate_control);
// Writes a complete native sequence header and all ready low-frequency blocks into
// dst. total_size is exact, including the suffix; capacity must accommodate that total.
PYROWAVE_PUBLIC_API pyrowave_result
pyrowave_encoder_read_prefix(pyrowave_encoder encoder, void *dst, size_t capacity,
                            size_t *prefix_size, size_t *total_size);
// Writes just the remaining native blocks to dst. Concatenating prefix and suffix
// produces an ordinary PyroWave frame. The encoder retains no pointer to dst.
PYROWAVE_PUBLIC_API pyrowave_result
pyrowave_encoder_read_detail(pyrowave_encoder encoder, void *dst, size_t capacity, size_t *written);

#ifdef __cplusplus
}
#endif
