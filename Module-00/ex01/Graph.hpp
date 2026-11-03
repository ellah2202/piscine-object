#include <iostream>

class Graph
{
private:
    int numVertices;

public:
    Graph();
    Graph(const Graph& other);
    Graph& operator=(const Graph& other);
    ~Graph();

    void read(std::ostream& os);
};

std::ostream& operator>>(std::ostream& os, const Graph& obj);
