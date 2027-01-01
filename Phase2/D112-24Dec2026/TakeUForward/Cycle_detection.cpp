#include<bits/stdc++.h>
using namespace std;

/*
UNDIRECTED GRAPH. 

1) USING DFS FOR CYCLE DETECTION
*/

vector<bool> visited;
vector<vector<int>> connections;
bool is_cyclic(int node, int parent){
    visited[node] = true;
    for(int i=0; i<connections[node].size(); i++){
        int next_node = connections[node][i];
        if(visited[next_node] && next_node != parent) return true;
        if(!visited[next_node]){
            if(is_cyclic(next_node, node)) return true;
        }
    }
    return false;
}

/*
1) BFS FOR CYCLE DETECTION.
*/

bool detect_cycle(int node, int parent){
    queue<pair<int, int>> q; // Queue having pair as the node and the parent of the node.
    q.push({node, parent});

    while(!q.empty()){
        auto [node, parent] = q.front();
        q.pop();
        for(int i=0; i<connections[node].size(); i++){
            int next_node = connections[node][i];
            if(visited[next_node] && next_node != parent) return true;
            if(!visited[next_node]){
                visited[next_node] = true;
                q.push({next_node, node});
            }
        }
    }
    return false;
}

bool main_method(){
    int n = 10; // basically the number of nodes in the graph.
    for(int i=0; i<n; i++){
        if(!visited[i]){
            visited[i] = true;
            if(detect_cycle(i, -1)) return true;
        }
    }
    return false;
}

/*
UNION FIND ALGORITHM CAN ALSO BE USED FOR THE CYCLE DETECTION.
*/
vector<int> parent, rank_sz;
int find_parent(int a){
    if(parent[a] == a) return a;
    return parent[a] = find_parent(parent[a]); // Path compression.
}

bool union_of_elements(int a, int b){
    int parent_a = find_parent(a);
    int parent_b = find_parent(b);
    if(parent_a == parent_b) return true;
    if(rank_sz[parent_a] >= rank_sz[parent_b]){
        rank_sz[parent_a]+=rank_sz[parent_b];
        parent[parent_b] = parent_a;
    }
    else{
        rank_sz[parent_b]+=rank_sz[parent_a];
        parent[parent_a] = parent_b;
    }
    return false;
}


/*
Lets now move on the directed graphs.
*/

/*
FOR DIRECTED GRAPHS WE CAN USE THE FOLLOWING METHODS FOR CYCLE DECTECTION.

1. DFS.
2. TOPOLOGICAL SORTING USING DFS 
3. TOPOLOGICAL SORTING USING KHANS ALGORITHM.
*/

/*
DFS FOR CYCLE DETECTION IN DIRECTED GRAPHS.
*/

vector<bool> path_visited;
bool detect_cycle(int node){
    visited[node] = true;
    path_visited[node] = true;
    for(int i=0; i<connections[node].size(); i++){
        int next_node = connections[node][i];
        if(path_visited[next_node]) return true;
        if(!visited[next_node]){
            if(detect_cycle(next_node)) return true;
        }
    }
    path_visited[node] = false;
    return false;
}


/*
KHANS ALGORITHM FOR TOPOLOFGICAL SORTING.
*/

bool detect_cycle(){
    int n = 10;
    vector<vector<int>> edges;
    vector<int> indegree(n, 0); // n is the number of nodes present in the graph.
    vector<int> topo_sort;
    queue<int> q;
    for(auto edge: edges) indegree[edge[1]]+=1;
    for(int i=0; i<n; i++){
        if(indegree[i] == 0) q.push(i);
    }
    while(!q.empty()){
        int node = q.front();
        topo_sort.push_back(node);
        q.pop();
        for(int i=0; i<connections[node].size(); i++){
            int next_node = connections[node][i];
            indegree[next_node]-=1;
            if(indegree[next_node] == 0) q.push(next_node);
        }
    }
    if(topo_sort.size() != n) return true;
    return false;
}

/*
DFS ALGORITHM FOR TOPOLOF=GICAL SORTING.
*/

vector<int> topo_sort;
void dfs(int node){
    visited[node] = true;
    for(auto next_node: connections[node]){
        if(!visited[next_node]) dfs(next_node);
    }
    topo_sort.push_back(node);
}