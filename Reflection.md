# Reflection

## 1. The `[]` trap

If `indexOf` used `index[name]` instead of `count` and `at`, typing a name that is not in the network would insert that missing name into the unordered map. The new key would receive the default integer value `0`, so the program could incorrectly treat the missing person as vertex 0, such as Ted. It would also change the index even though the user was only asking a question.

## 2. Two shortest paths

For Kai and Nia in the sample network, the program prints the shortest path it discovers through BFS. Because every new neighbor is inserted at the front of its adjacency chain, neighbors are visited in reverse order from the friendship lines that added them. BFS records a parent the first time it sees a vertex and does not replace that parent later, so the adjacency order decides which equally short path is printed.

## 3. BFS or DFS

Degrees of separation uses BFS because BFS visits vertices by distance: all people one friendship away, then two away, and so on. Therefore, the first time it reaches the destination is guaranteed to be a shortest path. DFS can follow a long branch before trying a shorter branch. For example, if A connects to B and C, B connects through a long chain to the destination, and C connects directly to it, DFS might print the long route first.

## 4. Big O

One degrees-of-separation call takes O(V + E) time because BFS initializes arrays for V people and can inspect every adjacency entry. Each friendship appears twice in the adjacency lists, but that is still O(E).

Loading takes O(P + F) on average because there are P people and each friendship performs average O(1) unordered-map lookups. If every name lands in the same bucket, lookups become linear in the number of stored names, so loading can become O(PF) in the worst case.

## 5. Double pointers

`adj` and the `choices` array from PA2 are both dynamically allocated arrays of pointers. Each array stores pointers to separately allocated objects, so the destructor must delete the objects and then delete the pointer array.

`adj` is different because each entry points to the beginning of a linked chain of `Node<int>` objects, while each PA2 entry pointed to one scene object. `adj` is sized to the graph capacity because each vertex needs an adjacency-list head, even if it has zero friendships. The number of friendships does not determine how many vertices can exist.

## 6. My network

My network uses characters from *Ted Lasso* and has two separate friend groups: an AFC Richmond group and a second group of players and staff. Ted and Higgins are six degrees apart, and Jamie is a suggestion for Ted with two mutual friends, Beard and Roy.

The group report shows the two connected components. The long path confirms that the Richmond group is connected even though some members are several friendships apart. I expected Ted and Higgins to be connected, but I did not initially expect the shortest path to go through Roy and Jamie.