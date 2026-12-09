/*
BFS is like a water drop let that expands its boundaries as it moves.
*/

#include<bits/stdc++.h>
using namespace std;

int N; // number of vertices in the graph.
vector<bool> visited;
vector<vector<int>> adjList(N);

void bfs(int node){
    queue<int> q;
    q.push(node);
    visited[node] = true;

    while(!q.empty()){
        int top_node = q.front();
        q.pop();
        for(int i=0; i<adjList[top_node].size(); i++){
            if(!visited[adjList[top_node][i]]){
                visited[adjList[top_node][i]] = true;
                q.push(adjList[top_node][i]);
            }
        }
    }
}

/*
Time complexity: O(V+E), where V is the number of vertices and E is the number of edges. ]
Space complexity: O(V+E) for the adjcency matrix and O(V) for the queue (Since a vertex is pushed only 1 time in the queue). We 
can write the total time complexity as O(V+E).
*/

/*
Please note that in case of unweighted BFS, the first time that you visit a node we already have the fewest edges from the source.
Marking visited[v] = true on the push of the node into the queue prevents duplicate pushes and gaurentees optimality immediately.

In teh dijikstra's algorithm pushing the {new_dist, v} into the min heap only means you found a path of cost new_dist so far - a 
shorter path to V might still be discovered before (new_dist, v) reaches the top of the heap. Hence, in the Dijikstr's algorithm,
you finalize/ mark the node as settled (visited) when it s popped from the priority queue, not when it is first pushed. 
*/