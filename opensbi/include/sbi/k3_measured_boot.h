/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef __K3_MEASURED_BOOT_H__
#define __K3_MEASURED_BOOT_H__

#include <sbi/sbi_types.h>

#define K3_MB_PRIVATE_BASE 0x171000000ULL
#define K3_MB_PRIVATE_ORDER 24
#define K3_MB_LOG_BASE 0x171ff0000ULL
#define K3_MB_LOG_CAPACITY 0x10000UL

#define K3_MB_SBI_EXT 0x08004a32

struct sbi_domain;
int sbi_k3_mb_enable_linux_events(const struct sbi_domain *domain, u32 size);

#endif
