#include <iostream>

class Graph
{
private:

public:
    Graph();
    Graph(const Graph& other);
    Graph& operator=(const Graph& other);
    ~Graph();

    void read(std::ostream& os) const;
};

std::ostream& operator>>(std::ostream& os, const Graph& p_graph);
