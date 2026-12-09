/*
DFS is a traversal technique in which we do deep in a path pf connection vertices. 
*/

#include<bits/stdc++.h>
using namespace std;

int N; // number of vertices in the graph.
vector<bool> visited;
vector<vector<int>> adjList(N);

void dfs(int node){
    visited[node] = true;
    for(int i=0; i<adjList[node].size(); i++){
        if(!visited[adjList[node][i]]) dfs(adjList[node][i]);
    }
}

/*
Time complexity: O(V+E), where V is the number of vertices and E is the number of edges. 
Space complexity: O(V+E) for adjacency list and O(V) for the recusion stack space, so we write that the total 
space complexity would be O(V+E).
*/