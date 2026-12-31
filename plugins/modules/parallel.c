/* Copyright (c) 2026 QuanuX. SPDX-License-Identifier: AGPL-3.0-only */
#include <hivedb/write_plugin.h>

static int32_t HIVEDB_PLUGIN_CALL decide(const hivedb_write_batch_v1 *batch) {
  if (!batch || batch->size != sizeof(*batch) || !batch->rows || !batch->count ||
      batch->count > 32768 || (batch->copies != 1 && batch->copies != 2))
    return 0;
  return batch->copies == 2 ? HIVEDB_PARALLEL_COPIES : HIVEDB_SERIAL_COPIES;
}

HIVEDB_PLUGIN_EXPORT const hivedb_write_descriptor_v1 *HIVEDB_PLUGIN_CALL
hivedb_write_query_v1(void) {
  static const hivedb_write_descriptor_v1 descriptor = {sizeof(hivedb_write_descriptor_v1),
                                                        HIVEDB_WRITE_ABI_V1,
                                                        HIVEDB_PLUGIN_CORE_V010,
                                                        HIVEDB_PLUGIN_D02,
                                                        sizeof(hivedb_write_batch_v1),
                                                        sizeof(hivedb_plugin_tick_v1),
                                                        {0, 0},
                                                        HIVEDB_DISPATCH_V1,
                                                        "parallel",
                                                        decide};
  return &descriptor;
}
