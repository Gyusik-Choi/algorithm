package com.example;

public class ConvertSortedArrayToBinarySearchTree108_5 {
    public TreeNode sortedArrayToBST(int[] nums) {
        return toBST(nums, 0, nums.length - 1);
    }

    private TreeNode toBST(int[] nums, int left, int right) {
        if (left > right) return null;
        if (left == right) return new TreeNode(nums[left]);
        int mid = (right - left) / 2 + left;
        TreeNode node = new TreeNode(nums[mid]);
        node.left = toBST(nums, left, mid - 1);
        node.right = toBST(nums, mid + 1, right);
        return node;
    }
}
