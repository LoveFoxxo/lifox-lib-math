/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef LIFOX_LIB_MATH_H
#define LIFOX_LIB_MATH_H

#include <linux/random.h>
#include <linux/types.h>

#define LIFOX_SWAP_XTS_KEY_SIZE 64
#define LIFOX_SWAP_IV_SIZE 16

struct lifox_boot_key {
	u8 key[LIFOX_SWAP_XTS_KEY_SIZE];
	u8 salt[LIFOX_SWAP_IV_SIZE];
};

/*
 * Kernel CSPRNG boundary.  No userspace PRNG, floating point code, or
 * home-grown cryptographic construction is used in ring 0.
 */
int lifox_math_random_bytes(void *out, size_t len);
u32 lifox_math_random_below(u32 upper_bound);
void lifox_math_random_permutation(u32 *items, u32 count);
int lifox_math_make_boot_key(struct lifox_boot_key *material);
void lifox_math_clear_boot_key(struct lifox_boot_key *material);
void lifox_math_swap_iv(u8 iv[LIFOX_SWAP_IV_SIZE],
			const u8 salt[LIFOX_SWAP_IV_SIZE], u64 offset, u32 type);

#endif /* LIFOX_LIB_MATH_H */
