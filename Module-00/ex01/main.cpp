#include <iostream>
#include "Graph.hpp"

static int tests_passed = 0;
static int tests_failed = 0;

static void check(const char *label, bool expectation, bool reality)
{
	if (expectation == reality)
	{
		std::cout << "  ✅ " << label << std::endl;
		tests_passed++;
	}
	else
	{
		std::cout << "  ❌ " << label << " (expected " << expectation << ", got " << reality << ")" << std::endl;
		tests_failed++;
	}
}

int main(void)
{
    Graph g(Vector2(10, 10));
    Graph g2;
    
    check("addPoint (1,1) inside graph", true, g.addPoint(Vector2(1.0f, 1.0f)));
    check("addPoint (5,5) on boundary", true, g.addPoint(Vector2(5.0f, 5.0f)));
    // check("addPoint (0,0) on origin", true, g.addPoint(Vector2(0.0f, 0.0f)));

    // check("addPoint (-1,1) negative x", false, g.addPoint(Vector2(-1.0f, 1.0f)));
    // check("addPoint (1,-1) negative y", false, g.addPoint(Vector2(1.0f, -1.0f)));
    // check("addPoint (-1,-1) both negative", false, g.addPoint(Vector2(-1.0f, -1.0f)));

    // check("addPoint (6,1) x out of bounds", false, g.addPoint(Vector2(6.0f, 1.0f)));
    // check("addPoint (1,6) y out of bounds", false, g.addPoint(Vector2(1.0f, 6.0f)));
    // check("addPoint (6,6) both out of bounds", false, g.addPoint(Vector2(6.0f, 6.0f)));

    // check("getSize x after clamp", true, g.getSize().x == 5.0f);
    // check("getSize y after clamp", true, g.getSize().y == 5.0f);

    // check("addPoint float (2.5f, 3.5f)", true, g.addPoint(Vector2(2.5f, 3.5f)));
    // check("addPoint float (5.0f, 5.0f)", true, g.addPoint(Vector2(5.0f, 5.0f)));
    // check("addPoint float (4.9f, 0.1f)", true, g.addPoint(Vector2(4.9f, 0.1f)));

    // check("addPoint float (5.1f, 2)", false, g.addPoint(Vector2(5.1f, 2.0f)));
    // check("addPoint float (2, 5.1f)", false, g.addPoint(Vector2(2.0f, 5.1f)));
    // check("addPoint float (-0.1f, 2)", false, g.addPoint(Vector2(-0.1f, 2.0f)));

    // check("addPoint (4,5) boundary y", true, g.addPoint(Vector2(4.0f, 5.0f)));
    // check("addPoint (5,4) boundary x", true, g.addPoint(Vector2(5.0f, 4.0f)));

    check("getPoints non-empty", true, !g.getPoints().empty());

    std::cout << g << std::endl;
    std::cout << g2 << std::endl;

    std::cout << "Tests passed: " << tests_passed << std::endl;
    std::cout << "Tests failed: " << tests_failed << std::endl;

    return (tests_failed > 0 ? 1 : 0);
}
