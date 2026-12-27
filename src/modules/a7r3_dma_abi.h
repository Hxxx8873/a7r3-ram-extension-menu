/* User-space ABI for prebuilt/a7r3_dma.ko (Phase 1C, upstream v3.4).
   Recovered from a7r3_dma.ko dma_dev_ioctl and tools/pc_ptp_raw.py because
   upstream's experiments/phase1c_ptp_raw/a7r3_dma_abi.h is gitignored. */
#ifndef A7R3_DMA_ABI_H
#define A7R3_DMA_ABI_H

#include <stdint.h>

#define A7R3_DMA_DEV_PATH   "/tmp_bt/a7r3_dma"
#define A7R3_DMA_DEV_ALT    "/dev/a7r3_dma"

#define A7R3_DMA_IOC_SLOTS  0x88144102UL
#define A7R3_DMA_IOC_COPY   0xc0144101UL

#define A7R3_DMA_SLOT_CAP   128u

#define A7R3_CRAW_SLOT_STRIDE 0x02a00000U
#define A7R3_CRAW_FRAME_BYTES (8000U * 5320U)

struct a7r3_dma_slot {
    uint32_t seq;
    uint32_t pa;
    uint32_t bsz;
    uint32_t ts_ms;
};

struct a7r3_dma_slots_info {
    uint32_t write_seq;
    uint32_t armed;
    uint32_t last_pa;
    uint32_t last_bytes;
    uint32_t count;
    struct a7r3_dma_slot slots[A7R3_DMA_SLOT_CAP];
};

struct a7r3_dma_copy_req {
    uint32_t src_pa;
    uint32_t dst_pa;
    uint32_t len;
    uint32_t flags;
    int32_t status;
};

#endif
