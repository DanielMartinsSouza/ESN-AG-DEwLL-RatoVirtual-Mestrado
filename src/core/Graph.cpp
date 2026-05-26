#include "Graph.h"
#include <iostream>
#include <list>
using namespace std;

Graph::Graph(int V) {
    this->V = V;
    adj = new list<int>[V];
}

Graph::~Graph() {
    delete [] adj;
}

int Graph::isThereEdge(int v, int w) {
    list<int>::iterator i;

    i = adj[v].begin();
    while (i != adj[v].end() && w != *i)
        i++;

    if (i != adj[v].end())
        return 1;
    else
        return 0;
}

void Graph::addUndirectedEdge(int v, int w) {
    adj[v].push_back(w);
    adj[w].push_back(v);
}

void Graph::DFSUtil(int v, bool visited[], int *connected_v, int comp_index) {
    list<int>::iterator i;

    // Mark the current node as visited
    visited[v] = true;
    //cout << v << " ";
    connected_v[v] = comp_index;

    // Recurrence for all the vertices adjacent to vertex v
    for (i = adj[v].begin(); i != adj[v].end(); i++)
        if (!visited[*i])
            DFSUtil(*i, visited, connected_v, comp_index);
}

void Graph::connectedComponents(int *connected_v) {
    int v, comp_index = 0; // index of the component

    // Mark all the vertices as not visited
    bool *visited = new bool[V];
    for (v = 0; v < V; v++)
        visited[v] = false;

    for (v = 0; v < V; v++) {
        if (visited[v] == false) {
            // find all reachable vertices from v
            DFSUtil(v, visited, connected_v, comp_index);
            comp_index++;
            //cout <<endl;
        }
    }
    delete [] visited;
}
