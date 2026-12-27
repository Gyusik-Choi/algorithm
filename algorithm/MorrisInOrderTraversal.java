package com.example;

import java.util.ArrayList;
import java.util.List;

/**
 * 모리스 중위 순회 <br>
 * 순회 중 트리를 임시로 수정하며 종료 시 복원 <br>
 * 시간 O(n), 추가 공간 O(1) <br>
 * <a href="https://kr.linkedin.com/posts/siddharth2006_gfg160-day85-geeksforgeeks-activity-7383886732582113280-r5jA?tl=ko">참고</a>
 */
public class MorrisInOrderTraversal {
    public List<Integer> traverse(TreeNode node) {
        List<Integer> list = new ArrayList<>();
        while (node != null) {
            if (node.left == null) {
                list.add(node.val);
                node = node.right;
            } else {
                TreeNode predecessor = node.left;
                while (predecessor.right != null && predecessor.right != node) {
                    predecessor = predecessor.right;
                }
                if (predecessor.right == null) {
                    predecessor.right = node;
                    node = node.left;
                } else {
                    predecessor.right = null;
                    list.add(node.val);
                    node = node.right;
                }
            }
        }
        return list;
    }
}
