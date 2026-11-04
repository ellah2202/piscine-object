#include "Graph.hpp"
#define INT_MAX 2147483647
#define SIZE_MAX 9

Graph::Graph() :
    size(0.0f, 0.0f)
{
}

Graph::Graph(Vector2 v) :
    size(v)
{
    if (size.y < 0)
        size.y = 0;
    if (size.x > SIZE_MAX)
        size.x = SIZE_MAX;
    if (size.x < 0)
        size.x = 0;
    if (size.y > SIZE_MAX)
        size.y = SIZE_MAX;
}

Graph::Graph(const Graph& other) : 
    size(other.size),
    points(other.points)
{
    (void)other;
}

Graph& Graph::operator=(const Graph& other)
{
    if (this != &other)
    {
        size = other.size;
        points = other.points;
    }
    return (*this);
}

Graph::~Graph()
{
}

void Graph::print(std::ostream& os) const
{
    // os << "Graph size: (" << size.x << ", " << size.y << ")\n";
    // os << "Points:\n";
    // for (size_t i = 0; i < points.size(); ++i)
    // {
    //     os << "Point " << i + 1 
    //         << ": (" << points[i].x << ", " 
    //         << points[i].y << ")\n";
    // }

    std::vector<std::vector<char> > grid = createGrid();

    placePoints(grid);

    for (size_t i = size.y + 1; i > 0; --i)
    {
        size_t y = i - 1;

        os << y << " ";

        for (size_t x = 0; x <= size.x; ++x)
            os << grid[y][x] << " ";

        os << "\n";
    }
    for (size_t x = 0; x <= size.x; ++x)
    {
        if (x == 0)
            os << "  ";
        os << x << " ";
    }
}

std::ostream& operator << (std::ostream& os, const Graph& p_graph)
{
    p_graph.print(os);
    return (os);
}

const Vector2 &Graph::getSize(void) const
{
    return(size);
}

const std::vector<Vector2> &Graph::getPoints(void) const
{
    return (points);
}

bool Graph::addPoint(const Vector2 &vect)
{
    if (vect.x < 0 || vect.y < 0)
        return (false);
    if (vect.x > size.x || vect.y > size.y)
        return (false);
    points.push_back(vect);
    return (true);
}

std::vector<std::vector<char> > Graph::createGrid(void) const
{
    return std::vector<std::vector<char> >(
        size.y + 1,
        std::vector<char>(size.x + 1, '.')
    );
}

void Graph::placePoints(std::vector<std::vector<char> > &grid) const
{
    for (size_t i = 0; i < points.size(); ++i)
    {
        size_t x = points[i].x;
        size_t y = points[i].y;

        if (x <= size.x && y <= size.y)
            grid[y][x] = 'X';
    }
}
