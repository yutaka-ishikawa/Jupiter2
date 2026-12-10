/* SPDX-License-Identifier: BSD-2-Clause */
#include <sbi/riscv_asm.h>
#include <sbi/riscv_barrier.h>
#include <sbi/k3_measured_boot.h>
#include <sbi/sbi_domain.h>
#include <sbi/sbi_ecall.h>
#include <sbi/sbi_error.h>
#include <sbi/sbi_string.h>
#include <sbi/sbi_trap.h>

#define K3_MB_EVENT_SIZE 50

static const struct sbi_domain *boot_domain;
static u32 log_length;
static unsigned int next_event;
static const struct {
    u8 pcr;
    u8 type;
    const char *name;
} events[] = {
    { 8, 0x0c, "linux" },
    { 9, 0x0c, "initrd" },
    { 1, 0x0b, "linux-dtb" },
    { 1, 0x0a, "bootargs" },
};

int sbi_k3_mb_enable_linux_events(const struct sbi_domain *domain, u32 size)
{
    unsigned int i;
    u32 end = size;

    for (i = 0; i < sizeof(events) / sizeof(events[0]); i++) {
	end += K3_MB_EVENT_SIZE + sbi_strlen(events[i].name) + 1;
    }
    if (end > K3_MB_LOG_CAPACITY - sizeof(u32)) {
	return SBI_EINVAL;
    }
    *(volatile u32 *)(K3_MB_LOG_BASE + K3_MB_LOG_CAPACITY - sizeof(u32)) = 0;
    log_length = size;
    boot_domain = domain;
    return 0;
}

static void put_le32(u8 *p, u32 value)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
	p[i] = value >> (8 * i);
    }
}

static int add_linux_event(unsigned long extid, unsigned long funcid,
			   struct sbi_trap_regs *regs,
			   struct sbi_ecall_return *out)
{
    const unsigned long words[] = { regs->a0, regs->a1, regs->a2, regs->a3 };
    u8 *record;
    unsigned int i;
    unsigned int block;
    u32 name_len;

    if (!boot_domain || sbi_domain_thishart_ptr() != boot_domain ||
	current_hartid() != boot_domain->boot_hartid) {
	return SBI_EDENIED;
    }
    if (funcid != next_event || next_event >= sizeof(events) / sizeof(events[0])) {
	return SBI_EINVAL;
    }
    record = (u8 *)K3_MB_LOG_BASE + log_length;
    name_len = sbi_strlen(events[next_event].name) + 1;
    put_le32(record, events[next_event].pcr);
    put_le32(record + 4, events[next_event].type);
    put_le32(record + 8, 1);
    record[12] = 0x0b;
    record[13] = 0;
    for (block = 0; block < 4; block++) {
	for (i = 0; i < 8; i++) {
	    record[14 + block * 8 + i] = (u64)words[block] >> (8 * i);
	}
    }
    put_le32(record + 46, name_len);
    sbi_memcpy(record + K3_MB_EVENT_SIZE, events[next_event].name, name_len);
    log_length += K3_MB_EVENT_SIZE + name_len;
    next_event++;
    if (next_event == sizeof(events) / sizeof(events[0])) {
	smp_wmb();
	*(volatile u32 *)(K3_MB_LOG_BASE + K3_MB_LOG_CAPACITY - sizeof(u32)) =
	    log_length;
    }
    return 0;
}

static int register_extension(void);
struct sbi_ecall_extension ecall_k3_measured_boot = {
    .name = "k3-mboot",
    .extid_start = K3_MB_SBI_EXT,
    .extid_end = K3_MB_SBI_EXT,
    .experimental = true,
    .register_extensions = register_extension,
    .handle = add_linux_event,
};

static int register_extension(void)
{
    return sbi_ecall_register_extension(&ecall_k3_measured_boot);
}
