package com.example;

public class MinimumAbsoluteDifferenceInBST530_4 {
    public int getMinimumDifference(TreeNode root) {
        int minDiff = 100000;
        int prev = 200000;
        TreeNode cur = root;
        while (cur != null) {
            if (cur.right == null) {
                minDiff = Math.min(minDiff, prev - cur.val);
                prev = cur.val;
                cur = cur.left;
            } else {
                TreeNode pred = cur.right;
                while (pred.left != null && pred.left != cur) {
                    pred = pred.left;
                }
                if (pred.left == null) {
                    pred.left = cur;
                    cur = cur.right;
                } else {
                    pred.left = null;
                    minDiff = Math.min(minDiff, prev - cur.val);
                    prev = cur.val;
                    cur = cur.left;
                }
            }
        }
        return minDiff;
    }
}
