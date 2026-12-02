// SPDX-License-Identifier: GPL-2.0-only
/* Lifox kernel-safe math helpers. */
#include <linux/bitops.h>
#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/unaligned.h>

#include "lifox_math.h"

int lifox_math_random_bytes(void *out, size_t len)
{
	if (!out && len)
		return -EINVAL;

	/* get_random_bytes() is the kernel CSPRNG and never returns weak PRNG data. */
	if (len)
		get_random_bytes(out, len);
	return 0;
}

u32 lifox_math_random_below(u32 upper_bound)
{
	u32 random, threshold;

	if (!upper_bound)
		return 0;

	/* Rejection sampling avoids modulo bias. */
	threshold = -upper_bound % upper_bound;
	do {
		get_random_bytes(&random, sizeof(random));
	} while (unlikely(random < threshold));

	return random % upper_bound;
}

void lifox_math_random_permutation(u32 *items, u32 count)
{
	u32 i;

	if (!items || count < 2)
		return;

	/* Fisher-Yates using unbiased bounded randomness. */
	for (i = count - 1; i > 0; i--) {
		u32 j = lifox_math_random_below(i + 1);

		swap(items[i], items[j]);
	}
}

int lifox_math_make_boot_key(struct lifox_boot_key *material)
{
	int ret;

	if (!material)
		return -EINVAL;

	/*
	 * XTS uses two independent AES-256 keys.  The salt is not secret and
	 * separates swap areas; neither value is ever written to the swap area.
	 */
	ret = lifox_math_random_bytes(material, sizeof(*material));
	if (ret) {
		memzero_explicit(material, sizeof(*material));
		return ret;
	}
	return 0;
}

void lifox_math_clear_boot_key(struct lifox_boot_key *material)
{
	if (material)
		memzero_explicit(material, sizeof(*material));
}

void lifox_math_swap_iv(u8 iv[LIFOX_SWAP_IV_SIZE],
			const u8 salt[LIFOX_SWAP_IV_SIZE], u64 offset, u32 type)
{
	u64 first, second;

	if (WARN_ON_ONCE(!iv || !salt))
		return;

	/* Same slot and area produce the same IV for write and read. */
	first = get_unaligned_le64(salt) ^ offset;
	second = get_unaligned_le64(salt + sizeof(u64)) ^
		 ((u64)type << 32) ^ 0x4c49464f58535750ULL;
	put_unaligned_le64(first, iv);
	put_unaligned_le64(second, iv + sizeof(u64));

	BUILD_BUG_ON(LIFOX_SWAP_IV_SIZE != 2 * sizeof(u64));
}
