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



## Hash Report

### Sample network

```text
Names: 17
Buckets: 23
Load factor: 0.73913
Bucket 0: ## Ava Eli
Bucket 1: # Dani
Bucket 5: # Jade
Bucket 6: # Ivan
Bucket 7: # Milo
Bucket 8: # Priya
Bucket 9: # Luz
Bucket 11: ## Cruz Kai
Bucket 15: ### Ben Fatima Gus
Bucket 17: # Nia
Bucket 18: # Quinn
Bucket 21: ## Hana Omar
Longest chain: 3

### Ted Lasso Network 
Names: 16
Buckets: 23
Load factor: 0.695652
Bucket 1: ## Roy Dani
Bucket 3: # Rupert
Bucket 4: # Trent
Bucket 6: ## Beard Sam
Bucket 8: # Higgins
Bucket 9: # Ted
Bucket 13: # Isaac
Bucket 15: # Keeley
Bucket 16: # Sharon
Bucket 17: ## Jamie Nate
Bucket 19: # Rebecca
Bucket 20: # Jan
Bucket 21: # Colin
Longest chain: 2


Rehashing experiment
Before rehashing, my network had 16 names, 23 buckets, and a load factor of 0.695652. I added 8 more people, bringing the total to 24 names. After rehashing, the table had 47 buckets and a load factor of 0.510638.

Rehashing means the unordered map creates a larger bucket array and redistributes the names into the new buckets. The bucket count increased from 23 to 47, which lowered the load factor and helped keep name lookups efficient.