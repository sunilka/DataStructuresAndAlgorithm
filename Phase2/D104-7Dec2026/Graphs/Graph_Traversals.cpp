// /*
// DFS: Depth first search of traversal of graph. Code template.
// */

// #include<bits/stdc++.h>
// using namespace std;

// void dfs(int node){
//     visited[node] = true;
//     for(int i=0; i<adj[node].size(); i++){
//         if(!visited[adj[node][i]]) dfs(adj[node][i]);
//     }
// }

// /*
// Time complexity: O(V+E), where E is the number of edges and V is the number of vertices present in the graph. 
// Space complexity: O(V+E).
// */

// /*
// Disjoint set union
// */

// vector<int> parent, size;

// int find_parent(int x){
//     if(parent[x] == x) return x;
//     return parent[x] = find_parent(parent[x]);
// }

// void union_of_elements(int a, int b){
//     int parenta = find_parent(a);
//     int parentb = find_parent(b);

//     if (parenta == parentb) return;
//     if(size[parenta] >= size[parentb]){
//         parent[parentb] = parenta;
//         size[parenta] += size[parentb];
//     }
//     else{
//         parent[parenta] = parentb;
//         size[parentb] += size[parenta];
//     }
// }

// /*
// Time complexity: O(achermann(N))
// */