# LeetCode

## [114. Flatten Binary Tree to Linked List](https://leetcode.com/problems/flatten-binary-tree-to-linked-list/)

### Java

#### FlattenBinaryTreeToLinkedList114

[이 문제](https://leetcode.com/problems/minimum-absolute-difference-in-bst/)를 풀이하다 모리스 순회와 이진 트리의 연결 리스트 평탄화를 접하게 됐다.

모리스 순회를 응용해서 이진 트리를 연결 리스트로 평탄화 하는 이 문제를 풀이하게 됐다.

모리스 순회는 트리의 순회(특히 중위 순회)를 구현할때 활용할 수 있다. 왼쪽 자식노드의 맨 오른쪽 자식 노드를 찾아서 이 노드의 오른쪽 자식으로 현재 노드를 저장해둔다. 현재 노드가 왼쪽 자식노드를 방문하고서 이후에 방문 해야할 노드를 저장해둔 노드를 참조해서 방문할 수 있다. 

별도의 공간을 쓰지 않으면서 참조 만으로 순회를 이어나갈 수 있어서 별도의 스택이나 큐를 쓰지 않아서 공간을 많이 절약할 수 있는 장점이 있다. 단점은 트리 구조를 잠시 바꿨다가 되돌리기 때문에 동시성 이슈가 있을 수 있으나 동시성 이슈와 큰 관계가 없는 알고리즘 풀이에는 해당 사항이 없다고 볼 수 있다.

이 문제는 이 모리스 순회에서 맨 오른쪽 자식 노드를 찾는 것을 활용한다. 왼쪽 자식 노드의 맨 오른쪽 자식노드를 찾아서  오른쪽 자식노드와 연결한다. 부모 노드와 오른쪽 자식 노드 사이에 왼쪽 자식 노드를 끼워 넣는 방식이다.

<br>

<참고>

https://leetcode.com/problems/minimum-absolute-difference-in-bst/

https://kr.linkedin.com/posts/siddharth2006_gfg160-day85-geeksforgeeks-activity-7383886732582113280-r5jA?tl=ko

https://www.reddit.com/r/leetcode/comments/120skvg/how_often_asked_morris_traversal_during_interviews/?tl=ko

