class Solution(object):
    def twoSum(self, nums, target):
        """
        :type nums: List[int]
        :type target: int
        :rtype: List[int]
        """
        # 原始暴力解（保留为注释）
        # for i in range(len(nums)):
        #     for j in range(i + 1, len(nums)):
        #         if nums[i] + nums[j] == target:
        #             return [i, j]
        # return []

        # 哈希表法：一次遍历，时间复杂度 O(n)，空间复杂度 O(n)
        seen = {}
        for i, num in enumerate(nums):
            complement = target - num
            if complement in seen:
                return [seen[complement], i]
            seen[num] = i
        return []

  # 测试
s = Solution()
print(s.twoSum([2, 7, 11, 15], 9))  # [0, 1]
print(s.twoSum([3, 2, 4], 6))        # [1, 2]
print(s.twoSum([3, 3], 6))           # [0, 1]