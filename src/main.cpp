#include <iostream>
#include "hexagon.h"
#include "octagon.h"
#include "triangle.h"
#include "array.h" 

int main() {
    Array figures;

    Triangle* tri = new Triangle();
    std::cin >> *tri;
    figures.PushItem(tri);

    Octagon* oct = new Octagon();
    std::cin >> *oct;
    figures.PushItem(oct);

    Hexagon* hex = new Hexagon();
    std::cin >> *hex;
    figures.PushItem(hex);

    std::cout << "All figures:" << std::endl;
    figures.PrintFigures();

    std::cout << "Total area: " << figures.TotalArea() << std::endl;

    figures.DeleteFigure(0);

    std::cout << "After deletion:" << std::endl;
    figures.PrintFigures();

    return 0;
}
