package com.example;

public class MergeTwoBinaryTrees617_5 {
    public TreeNode mergeTrees(TreeNode root1, TreeNode root2) {
        if (root1 == null) return root2;
        if (root2 == null) return root1;
        TreeNode left = mergeTrees(root1.left, root2.left);
        TreeNode right = mergeTrees(root1.right, root2.right);
        TreeNode cur = new TreeNode(root1.val + root2.val);
        cur.left = left;
        cur.right = right;
        return cur;
    }
}
