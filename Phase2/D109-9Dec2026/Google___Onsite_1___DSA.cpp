/*
Given a network of routers (list of tuples representing coordinates of each router), a source (index in the routers list), a destination and a wireless range limit of the source, determine if a message broadcast from router at index source will reach the router at index destination.

Sample input: [(0,0),(0,8),(0,17),(11,0)], wireless range = 10, source = 0, destination = 3
Sample output: False
*/

#include<bits/stdc++.h>
using namespace std;

int get_distance(vector<int> point1, vector<int> point2){
    return 0;
}

bool isReachable(vector<vector<int>> routers, int source, int destination, int threshold){
    int n = routers.size();
    vector<vector<int>> adj(n);
    for(int i=0; i<routers.size(); i++){
        for(int j=i+1; j<routers.size(); j++){
            if(i == j) continue;
            if(get_distance(routers[i], routers[j]) <= threshold){
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    queue<int> q;
    vector<bool> visited(n, false);
    q.push(source);
    visited[source] = true;
    while(!q.empty()){
        int node = q.front();
        q.pop();
        if(node == destination) return true;
        for(auto nxt: adj[node]){
            if(!visited[nxt]){
                visited[nxt] = true;
                q.push(nxt);
            }
        }
    }
    return false;
}

int main(){
    vector<vector<int>> routers = {{0, 0}, {0, 8}, {0, 17}, {11, 0}};
    bool ans = isReachable(routers, 0, 3, 10);
}

/* 
Time complexity: O(V+E), where V is the number of vertices present and E is the number of edges present. 
Space complexity: O(V+E)
*/