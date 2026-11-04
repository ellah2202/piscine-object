#include <iostream>
#include "Vector2.hpp"
#include <vector>

class Graph
{
private:
    Vector2 size;
    std::vector<Vector2> points;

public:
    Graph();
    Graph(Vector2 v);
    Graph(const Graph& other);
    Graph& operator=(const Graph& other);
    ~Graph();

    const Vector2 &getSize(void) const;
    const std::vector<Vector2> &getPoints(void) const;

    bool addPoint(const Vector2 &vect);

    void print(std::ostream& os) const;
    std::vector<std::vector<char> > createGrid(void) const;
    void placePoints(std::vector<std::vector<char> > &grid) const;

};

std::ostream& operator << (std::ostream& os, const Graph& p_graph);
