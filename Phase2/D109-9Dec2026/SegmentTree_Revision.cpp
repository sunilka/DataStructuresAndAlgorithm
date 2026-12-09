/*
Segment tree is used to find out the results of the ranges based query in logN time where N is the number of nodes 
present in the segement tree.
In case of the segment tree we would be representing the tree in the form of a vector. In case there are N nodes then we would
need 4*N to represent a segment tree.
The range that a value of a node holds is represented using the slow and shigh here. 

For the example below (as a revision template) we have shown the min range query with point updates. 
*/

#include<bits/stdc++.h>
using namespace std;

int n;
vector<int> segmentTree;

void constructTree(vector<int> arr, int low, int high, int index){
    if(low == high){
        segmentTree[index] = arr[low];
        return;
    }

    int mid = low + (high - low) / 2;
    constructTree(arr, low, mid, 2*index+1);
    constructTree(arr, mid+1, high, 2*index+2);
    segmentTree[index] = min(segmentTree[2 * index + 1], segmentTree[2 * index + 2]);
}

int query(int slow, int shigh, int qlow, int qhigh, int index){
    // no overlap 
    if(shigh < qlow || slow > qhigh){
        return INT_MAX;
    }

    // Full overlap
    if(slow>= qlow && shigh <= qhigh){
        return segmentTree[index];
    }

    int mid = slow + (shigh - slow) / 2;
    return min(query(slow, mid, qlow, qhigh, 2*index+1), query(mid+1, shigh, qlow, qhigh, 2*index+2));
}

// Point updates
void update(int updateindex, int updateval, int slow, int shigh, int index){
    if(slow == shigh){
        segmentTree[index] = updateval;
        return;
    }
    int mid = slow + (shigh - slow)/2;
    if(updateindex <= mid) update(updateindex, updateval, slow, mid, 2*index+1);
    else update(updateindex, updateval, mid+1, shigh, 2*index+2);
    segmentTree[index] = min(segmentTree[2*index+1], segmentTree[2*index+2]);    
}


/*

Time complexities; 

Build: O(N)
Query time: O(logN)
Update time: O(log N)

Space complexity: O(N) for the segmentTree and O(logN) recursion stack.

*/

