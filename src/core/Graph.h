#ifndef ESN_AG_DEWLL_RATOVIRTUAL_GRAPH_H
#define ESN_AG_DEWLL_RATOVIRTUAL_GRAPH_H
#include <list>


class Graph {
private:
    int V; // Number of vertices
    std::list<int> *adj; // Points to adjacency list
    void DFSUtil(int v, bool visited[], int *connected_v, int comp_index);

public:
    Graph(int V);

    ~Graph();

    int isThereEdge(int v, int w);

    void addUndirectedEdge(int v, int w);

    void connectedComponents(int *connected_v);
};


#endif //ESN_AG_DEWLL_RATOVIRTUAL_GRAPH_H
