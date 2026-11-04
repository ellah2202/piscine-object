#include <iostream>
#include "Graph.hpp"


int main(void)
{
    Graph g(Vector2(10.0f, 10.0f));
    g.addPoint(Vector2(1.0f, 1.0f));
    g.addPoint(Vector2(5.0f, 5.0f));
    std::cout << g;
    return (0);
}
