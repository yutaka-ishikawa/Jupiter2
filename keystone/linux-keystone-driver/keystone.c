//******************************************************************************
// Copyright (c) 2018, The Regents of the University of California (Regents).
// All Rights Reserved. See LICENSE for license details.
//------------------------------------------------------------------------------
//#include <asm/io.h>
//#include <asm/page.h>
#include "keystone.h"
#include "keystone-sbi.h"

#include <linux/dma-mapping.h>
#include <linux/mm.h>
#include <linux/file.h>
#include <linux/module.h>
#ifdef KEYSTONE_JUPITER2_EPM_POOL
#include <linux/of.h>
#include <linux/of_address.h>
#endif
#include <linux/moduleparam.h>
#include <linux/miscdevice.h>
#include "keystone_user.h"
#define   DRV_DESCRIPTION   "keystone enclave"
#define   DRV_VERSION       "1.0.0"

MODULE_DESCRIPTION(DRV_DESCRIPTION);
MODULE_AUTHOR("Dayeol Lee <dayeol@berkeley.edu>");
MODULE_VERSION(DRV_VERSION);
MODULE_LICENSE("Dual BSD/GPL");

atomic_long_t keystone_backing_bytes = ATOMIC_LONG_INIT(0);

static int backing_bytes_get(char *buffer, const struct kernel_param *param)
{
    return scnprintf(buffer, PAGE_SIZE, "%ld\n",
		     atomic_long_read(&keystone_backing_bytes));
}

static const struct kernel_param_ops backing_bytes_ops = {
    .get = backing_bytes_get,
};
module_param_cb(backing_bytes, &backing_bytes_ops, NULL, 0444);
MODULE_PARM_DESC(backing_bytes, "Bytes of currently owned multimem backing");

static int keystone_open(struct inode *inode, struct file *file)
{
    struct keystone_file *ctx;

    ctx = kzalloc(sizeof *ctx, GFP_KERNEL);
    if (!ctx) {
	return -ENOMEM;
    }
    mutex_init(&ctx->lock);
    file->private_data = ctx;
    return 0;
}

static const struct file_operations keystone_fops = {
    .open = keystone_open,
    .owner = THIS_MODULE,
    .mmap = keystone_mmap,
    .unlocked_ioctl = keystone_ioctl,
    .release = keystone_release};

struct miscdevice keystone_dev = {
  .minor = MISC_DYNAMIC_MINOR,
  .name = "keystone_enclave",
  .fops = &keystone_fops,
  .mode = 0666,
};

static int keystone_mmap_locked(struct file *filp, struct vm_area_struct *vma)
{
    struct utm *utm;
    struct epm *epm;
    struct enclave *enclave;
    unsigned long vsize, psize;
    vaddr_t paddr;
    enclave =
	get_enclave_by_id(((struct keystone_file *)filp->private_data)->ueid);
    if (!enclave) {
	keystone_err("invalid enclave id\n");
	return -EINVAL;
    }

    utm = enclave->utm;
    epm = enclave->epm;
    vsize = vma->vm_end - vma->vm_start;

    if (enclave->is_init) {
	if (vsize > PAGE_SIZE || vma->vm_pgoff >= epm->size >> PAGE_SHIFT) {
	    return -EINVAL;
	}
	paddr = epm->pa + (vma->vm_pgoff << PAGE_SHIFT);
	return remap_pfn_range(vma, vma->vm_start, paddr >> PAGE_SHIFT, vsize,
			vma->vm_page_prot);
    } else {
	psize = utm->size;
	if (vsize > psize) {
	    return -EINVAL;
	}
	return remap_pfn_range(vma, vma->vm_start, __pa(utm->ptr) >> PAGE_SHIFT, vsize,
			vma->vm_page_prot);
    }
    return 0;
}

int keystone_mmap(struct file *file, struct vm_area_struct *vma)
{
    struct keystone_file *ctx;
    int rc;

    ctx = file->private_data;
    mutex_lock(&ctx->lock);
    rc = keystone_mmap_locked(file, vma);
    mutex_unlock(&ctx->lock);
    return rc;
}

struct workqueue_struct *keystone_destroy_wq;

static int __init keystone_dev_init(void)
{
    int ret;

#ifdef KEYSTONE_JUPITER2_EPM_POOL
    struct device_node *node;
    struct resource pool;

    node = of_find_node_by_path("/reserved-memory/epm@160000000");
    if (!node) {
	node = of_find_node_by_path("/reserved-memory/epm@1,60000000");
    }
    if (!node || !of_device_is_available(node) ||
	!of_property_read_bool(node, "no-map") ||
	of_property_read_bool(node, "reusable") ||
	of_address_to_resource(node, 0, &pool) ||
	pool.start != 0x160000000ULL || resource_size(&pool) != 0x10000000ULL) {
	of_node_put(node);
	pr_err("keystone: missing or invalid Jupiter2 EPM reservation\n");
	return -ENODEV;
    }
    of_node_put(node);
    pr_info("keystone: Jupiter2 EPM pool 256 MiB, CREATE SBI 2007\n");
#endif
    keystone_destroy_wq = alloc_workqueue("keystone-destroy", WQ_MEM_RECLAIM, 0);
    if (!keystone_destroy_wq) {
	return -ENOMEM;
    }
    ret = misc_register(&keystone_dev);
    if (ret < 0) {
	pr_err("keystone_enclave: misc_register() failed\n");
	destroy_workqueue(keystone_destroy_wq);
	return ret;
    }
    /* K3 RAM starts above 4 GiB. EPM is not a 32-bit DMA device. */
    ret = dma_coerce_mask_and_coherent(keystone_dev.this_device,
				       DMA_BIT_MASK(64));
    if (ret) {
	misc_deregister(&keystone_dev);
	destroy_workqueue(keystone_destroy_wq);
	return ret;
    }
    pr_info("keystone_enclave: " DRV_DESCRIPTION " v" DRV_VERSION "\n");
    return 0;
}

static void __exit keystone_dev_exit(void)
{
  pr_info("keystone_enclave: keystone_dev_exit()\n");
  misc_deregister(&keystone_dev);
  destroy_workqueue(keystone_destroy_wq);
  return;
}

module_init(keystone_dev_init);
module_exit(keystone_dev_exit);
