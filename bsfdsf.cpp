#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <algorithm>

using namespace std;

const int NUM_NODES = 5;
const char START_NODE = 'A';

int charToIndex(char c) {
    return c - 'A';
}

char indexToChar(int i) {
    return (char)('A' + i);
}

void bfs(const vector<vector<int>>& adjList, int startNodeIndex) {
    queue<int> q;
    vector<bool> visited(NUM_NODES, false);
    
    q.push(startNodeIndex);
    visited[startNodeIndex] = true;
    cout << "\nBFS Traversal (Adjacency List): ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        cout << indexToChar(u) << " ";
        
        for (int v : adjList[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << endl;
}

vector<bool> dfsVisited; 

void dfs(const vector<vector<int>>& adjMatrix, int u) {
    dfsVisited[u] = true;
    cout << indexToChar(u) << " ";

    for (int v = 0; v < NUM_NODES; ++v) {
        if (adjMatrix[u][v] == 1 && !dfsVisited[v]) {
            dfs(adjMatrix, v);
        }
    }
}


int main() {
    int startIndex = charToIndex(START_NODE);

    cout << "--- Graph Traversal Simulation ---" << endl;
    cout << "Locations (Nodes): A, B, C, D, E" << endl;
    cout << "Start Location: " << START_NODE << endl;
    cout << "Routes (Directed Edges): A->B, A->C, B->D, C->D, C->E, D->E" << endl;
    vector<vector<int>> adjList(NUM_NODES);

    adjList[charToIndex('A')].push_back(charToIndex('B')); // A -> B
    adjList[charToIndex('A')].push_back(charToIndex('C')); // A -> C
    adjList[charToIndex('B')].push_back(charToIndex('D')); // B -> D
    adjList[charToIndex('C')].push_back(charToIndex('D')); // C -> D
    adjList[charToIndex('C')].push_back(charToIndex('E')); // C -> E
    adjList[charToIndex('D')].push_back(charToIndex('E')); // D -> E

    bfs(adjList, startIndex);
    vector<vector<int>> adjMatrix(NUM_NODES, vector<int>(NUM_NODES, 0));

    adjMatrix[charToIndex('A')][charToIndex('B')] = 1; // A -> B
    adjMatrix[charToIndex('A')][charToIndex('C')] = 1; // A -> C
    adjMatrix[charToIndex('B')][charToIndex('D')] = 1; // B -> D
    adjMatrix[charToIndex('C')][charToIndex('D')] = 1; // C -> D
    adjMatrix[charToIndex('C')][charToIndex('E')] = 1; // C -> E
    adjMatrix[charToIndex('D')][charToIndex('E')] = 1; // D -> E

    dfsVisited.assign(NUM_NODES, false);
    
    cout << "\nDFS Traversal (Adjacency Matrix): ";
    dfs(adjMatrix, startIndex);
    cout << endl;

    return 0;
}