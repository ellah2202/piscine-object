#include "Graph.hpp"

Graph::Graph()
{
}

Graph::Graph(const Graph& other)
{
    (void)other;
}

Graph& Graph::operator=(const Graph& other)
{
    if (this != &other)
    {
    }
    return (*this);
}

Graph::~Graph()
{
}

void Graph::read(std::ostream& os) const
{
    (void)os;
}

std::ostream& operator>>(std::ostream& os, const Graph& p_graph)
{
    p_graph.read(os);
    return (os);
}