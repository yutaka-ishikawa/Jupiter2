/* SPDX-License-Identifier: BSD-2-Clause */
#ifdef KEYSTONE_QEMU_EPM_POOL
#include "epm_pool.h"
#include "enclave.h"
#include "ipi.h"
#include "pmp.h"
#include <sbi/riscv_locks.h>
#include <sbi/sbi_console.h>
#include <sbi/sbi_hart.h>
#include <sbi/sbi_string.h>
#include <libfdt.h>

static spinlock_t pool_lock = SPIN_LOCK_INITIALIZER;
static uint64_t used;
static uint64_t owned[ENCL_MAX];
static int guard = -1;

/* Keep all staging/UTM accesses inside ordinary QEMU RAM. Exclude firmware,
 * the entire pool, and the upper reserved area including OP-TEE and FDT. */
bool
pool_host_ram(uintptr_t addr, size_t size)
{
    uintptr_t end;

    if (!size || __builtin_add_overflow(addr, size, &end)) {
	return false;
    }
    return (addr >= 0x102100000UL && end <= POOL_BASE) ||
	   (addr >= POOL_BASE + POOL_BYTES && end <= 0x170000000UL);
}

int
pool_boot(void)
{
    const void *fdt = (const void *)0x181e00000UL;
    const fdt32_t *reg;
    int node, len;

    if (!sbi_hart_keystone_has_utm_guard() || !fdt || fdt_check_header(fdt)) {
	return -1;
    }
    node = fdt_path_offset(fdt, "/reserved-memory/epm@150000000");
    if (node < 0 || !fdt_getprop(fdt, node, "no-map", &len) || len ||
	fdt_getprop(fdt, node, "reusable", NULL)) {
	return -1;
    }
    reg = fdt_getprop(fdt, node, "reg", &len);
    if (!reg || len != 16 || fdt64_ld((const fdt64_t *)reg) != POOL_BASE ||
	fdt64_ld((const fdt64_t *)(reg + 2)) != POOL_BYTES ||
	sbi_hart_keystone_optee_overlaps(POOL_BASE, POOL_BYTES)) {
	return -1;
    }
    return pmp_region_init_atomic(POOL_BASE, POOL_BYTES, PMP_PRI_ANY,
				  &guard, 0);
}

int
pool_deny(void)
{
    return k3_pmp_apply_verified(guard, SBI_PMP_IPI_TYPE_SET, PMP_NO_PERM);
}

/* eid is exclusively ALLOCATED until publication. Release is only called
 * before publication or with the owner in DESTROYING, never while running. */
int
pool_reserve(unsigned int eid, size_t bytes, uintptr_t *base, size_t *size)
{
    unsigned int n, i;
    uint64_t mask;

    if (eid >= ENCL_MAX || !bytes || bytes > POOL_BYTES) {
	return -1;
    }
    n = 1;
    while (n * POOL_BLOCK < bytes) {
	n *= 2;
    }
    mask = ~0ULL >> (64 - n);
    spin_lock(&pool_lock);
    for (i = 0; i < 64; i += n) {
	if (owned[eid] || (used & (mask << i))) {
	    continue;
	}
	owned[eid] = mask << i;
	used |= owned[eid];
	*base = POOL_BASE + i * POOL_BLOCK;
	*size = n * POOL_BLOCK;
	spin_unlock(&pool_lock);
	sbi_memset((void *)*base, 0, *size);
	sbi_printf("[EPM] eid=%u request=%lu first=%u blocks=%u\n",
		   eid, (unsigned long)bytes, i, n);
	return 0;
    }
    spin_unlock(&pool_lock);
    return -1;
}

void
pool_release(unsigned int eid)
{
    uint64_t mask;
    unsigned int i;

    spin_lock(&pool_lock);
    mask = owned[eid];
    spin_unlock(&pool_lock);
    for (i = 0; i < 64; i++) {
	if (mask & (1ULL << i)) {
	    sbi_memset((void *)(POOL_BASE + i * POOL_BLOCK), 0, POOL_BLOCK);
	}
    }
    spin_lock(&pool_lock);
    used &= ~mask;
    owned[eid] = 0;
    spin_unlock(&pool_lock);
    sbi_printf("[EPM] eid=%u released\n", eid);
}
#endif
