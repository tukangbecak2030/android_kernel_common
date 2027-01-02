// SPDX-License-Identifier: GPL-2.0
#include "kernel_compat.h"
#include <linux/security.h>
#include <linux/errno.h>
#include <linux/cred.h>

int bb_cred_prepare(struct cred *new, const struct cred *old, gfp_t gfp);
void bb_cred_transfer(struct cred *new, const struct cred *old);
int bb_bprm_set_creds(struct linux_binprm *bprm);

int __maybe_unused bbg_process_setpermissive(void);
int __maybe_unused bbg_test_domain_transition(u32 target_secid);

#ifdef BBG_USE_DEFINE_LSM
struct lsm_blob_sizes bbg_blob_sizes __ro_after_init = {
	.lbs_cred = sizeof(struct bbg_cred_security_struct),
};
#else
static inline struct task_security_struct *selinux_cred(const struct cred *cred)
{
	return cred->security;
}
#endif

int bb_cred_prepare(struct cred *new, const struct cred *old,
					gfp_t gfp)
{
	const struct bbg_cred_security_struct *old_tsec = bbg_cred(old);
	struct bbg_cred_security_struct *tsec = bbg_cred(new);

	*tsec = *old_tsec;
	return 0;
}
void bb_cred_transfer(struct cred *new, const struct cred *old)
{
	const struct bbg_cred_security_struct *old_tsec = bbg_cred(old);
	struct bbg_cred_security_struct *tsec = bbg_cred(new);

	*tsec = *old_tsec;
}

static u32 bbg_resolve_sid(const char *ctx, u32 *cached, bool *resolved)
{
	u32 sid = SECSID_NULL;

	if (smp_load_acquire(resolved))
		return READ_ONCE(*cached);

	if (!security_secctx_to_secid(ctx, strlen(ctx), &sid) &&
	    sid != SECSID_NULL)
		WRITE_ONCE(*cached, sid);

	smp_store_release(resolved, true);
	return READ_ONCE(*cached);
}

int bb_bprm_set_creds(struct linux_binprm *bprm)
{
	static u32 su_sid = SECSID_NULL;
	static u32 magisk_sid = SECSID_NULL;
	static u32 ksu_sid = SECSID_NULL;
	static bool su_resolved;
	static bool magisk_resolved;
	static bool ksu_resolved;
	u32 su, magisk, ksu;
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0)
	struct task_security_struct *new_selinux_tsec;
	const struct task_security_struct *old_selinux_tsec;
#else
	struct cred_security_struct *new_selinux_tsec;
	const struct cred_security_struct *old_selinux_tsec;
#endif
	const struct bbg_cred_security_struct *old_bbg_tsec;
	struct bbg_cred_security_struct *new_bbg_tsec;

	old_selinux_tsec = selinux_cred(current_cred());
	new_selinux_tsec = selinux_cred(bprm->cred);
	new_bbg_tsec = bbg_cred(bprm->cred);
	old_bbg_tsec = bbg_cred(current_cred());

	new_bbg_tsec->is_untrusted_process = old_bbg_tsec->is_untrusted_process;

	if (new_bbg_tsec->is_untrusted_process) {
		return 0; // already flag as untrusted_process, no need check current domain
	}

	/* Skip until SELinux initializes; only hook module scripts. */
	if (unlikely(!selinux_initialized_compat()))
		return 0;

	su = bbg_resolve_sid("u:r:su:s0", &su_sid, &su_resolved);
	magisk = bbg_resolve_sid("u:r:magisk:s0", &magisk_sid,
				 &magisk_resolved);
	ksu = bbg_resolve_sid("u:r:ksu:s0", &ksu_sid, &ksu_resolved);

	if (unlikely(
		(su && (old_selinux_tsec->sid == su ||
			old_selinux_tsec->osid == su ||
			new_selinux_tsec->sid == su ||
			new_selinux_tsec->osid == su)) ||
		(ksu && (old_selinux_tsec->sid == ksu ||
			 old_selinux_tsec->osid == ksu ||
			 new_selinux_tsec->sid == ksu ||
			 new_selinux_tsec->osid == ksu)) ||
		(magisk && (old_selinux_tsec->sid == magisk ||
			    old_selinux_tsec->osid == magisk ||
			    new_selinux_tsec->sid == magisk ||
			    new_selinux_tsec->osid == magisk)))) {
		new_bbg_tsec->is_untrusted_process = 1;
		pr_info("baseband_guard: pid %d has been marked as untrusted process due to its selinux domain\n",
			current->pid);
	}

	return 0;
}

int __maybe_unused bbg_process_setpermissive(void)
{
	return 0;
}

int __maybe_unused bbg_test_domain_transition(u32 target_secid)
{
	return 0;
}

#ifndef BBG_USE_DEFINE_LSM
struct bbg_cred_security_struct *bbg_cred(const struct cred *cred)
{
	return &((struct task_security_struct *)cred->security)->bbg_cred;
}
#endif
