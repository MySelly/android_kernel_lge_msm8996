/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Compatibility shim for the removed Android wakelock API, implemented on
 * top of the upstream wakeup_source interface.  Only the subset used by the
 * LG MSM8996 touch driver is provided.  New code should use wakeup sources
 * directly.
 */
#ifndef _LINUX_WAKELOCK_H
#define _LINUX_WAKELOCK_H

#include <linux/pm_wakeup.h>
#include <linux/jiffies.h>

#define WAKE_LOCK_SUSPEND 0

struct wake_lock {
	struct wakeup_source *ws;
};

static inline void wake_lock_init(struct wake_lock *lock, int type,
				  const char *name)
{
	lock->ws = wakeup_source_register(NULL, name);
}

static inline void wake_lock_destroy(struct wake_lock *lock)
{
	wakeup_source_unregister(lock->ws);
	lock->ws = NULL;
}

static inline void wake_lock(struct wake_lock *lock)
{
	__pm_stay_awake(lock->ws);
}

static inline void wake_unlock(struct wake_lock *lock)
{
	__pm_relax(lock->ws);
}

static inline void wake_lock_timeout(struct wake_lock *lock, long timeout)
{
	__pm_wakeup_event(lock->ws, jiffies_to_msecs(timeout));
}

static inline int wake_lock_active(struct wake_lock *lock)
{
	return lock->ws && lock->ws->active;
}

#endif /* _LINUX_WAKELOCK_H */
