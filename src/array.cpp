#include "array.h"

Array::Array() {}

void Array::PushItem(Figure* figure) {
    figures.push_back(figure);
}

void Array::PopItem() {
    if (!figures.empty()) {
        delete figures.back(); 
        figures.pop_back();
    }
}

void Array::DeleteFigure(size_t index) {
    if (index >= figures.size()) {
        throw std::out_of_range("Index out of range");
    }
    delete figures[index];
    figures.erase(figures.begin() + index);
}

size_t Array::getSize() const {
    return figures.size();
}

Figure& Array::operator[](size_t index) {
    if (index >= figures.size()) {
        throw std::out_of_range("Index out of range");
    }
    return *figures[index];
}

void Array::PrintFigures() const {
    for (const auto& figure : figures) {
        std::cout << *figure << std::endl;
        std::cout << "Geometric center: (" 
                  << figure->getGeomitricCenter().x << ", " 
                  << figure->getGeomitricCenter().y << ")" << std::endl;
        std::cout << "Area: " << (double)(*figure) << std::endl;
    }
}

double Array::TotalArea() const {
    double totalArea = 0.0;
    for (const auto& figure : figures) {
        totalArea += (double)(*figure);
    }
    return totalArea;
}

Array::~Array() {
    for (auto figure : figures) {
        delete figure;
    }
}
