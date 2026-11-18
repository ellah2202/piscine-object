#include "Graph.hpp"
#define INT_MAX 2147483647
#define SIZE_MAX 100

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

static int count_digits(int c)
{
    int i=0;
    if(c <= 0) return 1;
    while(c){
        c /= 10;
        i++;
    }
    return i;
}

static std::string getpad(size_t n, size_t max){
    std::string s;
    while(s.size() + count_digits(n) < max)
        s+=" ";
    return s;
}


void Graph::print(std::ostream& os) const
{
    std::vector<std::string> grid(size.y + 1, std::string(size.x + 1, '.'));

    int mw=size.x > size.y ? size.x : size.y;
    int space=count_digits(mw);

    os<<space<<'\n';
    for(size_t i=0; i< points.size();i++){
        grid[points[i].y][points[i].x]='X';
    }

    for(int y= size.y; y>=0; y--){
        os<<getpad(y,space) <<y;
        for(int x=0; x<=size.x ; x++){
            os<<" "<<getpad(1,space) <<grid[y][x];
        }
        os<<"\n";
    }
    os<<getpad(1,space)<<" ";
    for(int x=0; x<=size.x ; x++){
        os<<" "<< getpad(x,space) << x;
    }
    os<<"\n";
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
