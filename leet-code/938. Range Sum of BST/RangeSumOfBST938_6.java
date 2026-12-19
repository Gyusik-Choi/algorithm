package com.example.algorithm;

public class RangeSumOfBST938_6 {
    public int rangeSumBST(TreeNode root, int low, int high) {
        if (root == null) return 0;
        int sum = (low <= root.val && root.val <= high) ? root.val : 0;
        if (low < root.val) sum += rangeSumBST(root.left, low, high);
        if (root.val < high) sum += rangeSumBST(root.right, low, high);
        return sum;
    }
}
