/*
Graph cycle detection using DFS in Undirected graph.
*/

#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;

bool isCyclic(int node, int parent_node){
    visited[node] = true;
    for(auto nxt: adj[node]){
        if(!visited[nxt]){
            if(isCyclic(nxt, node)) return true;
        }
        else if(nxt!=parent_node) return true;
    }
    return false;
}

/*
Time complexity: O(V+E)
Space complexity: O(V+E)
*/


/*
Directed graph
*/

vector<bool> pathVisited;

bool isCyclic(int node){
    visited[node] = true;
    pathVisited[node] = true;

    for(auto nxt: adj[node]){
        if(pathVisited[nxt]) return true;
        if(!visited[nxt]){
            if(isCyclic(nxt)) return true;
        }
    }
    pathVisited[node] = false;
    return false;
}

/*
Time complexity: O(V+E)
Space complexity: O(V+E)
*/
