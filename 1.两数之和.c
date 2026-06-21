/*
 * @lc app=leetcode.cn id=1 lang=c
 *
 * [1] 两数之和
 */

// @lc code=start
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
	#include <stdlib.h>
	#include <stdint.h>
    
	*returnSize = 2;
	int *ret = (int*)malloc(sizeof(int) * 2);
	if (!ret) return NULL;

	/*
	// 暴力法（注释版） O(n^2)
	for (int i = 0; i < numsSize; ++i) {
		for (int j = i + 1; j < numsSize; ++j) {
			if (nums[i] + nums[j] == target) {
				ret[0] = i;
				ret[1] = j;
				return ret;
			}
		}
	}
	*/

	// 哈希法：使用简单的线性探测哈希表，平均 O(n)
	typedef struct { long long key; int idx; char used; } Entry;

	int cap = 1;
	while (cap < numsSize * 2) cap <<= 1;
	Entry *table = (Entry*)calloc(cap, sizeof(Entry));
	if (!table) { free(ret); return NULL; }

	for (int i = 0; i < numsSize; ++i) {
		long long need = (long long)target - (long long)nums[i];

		// 查找 need
		unsigned long long h = (unsigned long long)need;
		int pos = (int)(h % (unsigned long long)cap);
		while (table[pos].used) {
			if (table[pos].key == need) {
				ret[0] = table[pos].idx;
				ret[1] = i;
				free(table);
				return ret;
			}
			pos = (pos + 1) % cap;
		}

		// 插入当前 nums[i]
		h = (unsigned long long)nums[i];
		pos = (int)(h % (unsigned long long)cap);
		while (table[pos].used) pos = (pos + 1) % cap;
		table[pos].used = 1;
		table[pos].key = nums[i];
		table[pos].idx = i;
	}

	// 按题意不会到这里，但为了安全释放
	free(table);
	free(ret);
	*returnSize = 0;
	return NULL;
}
// @lc code=end

