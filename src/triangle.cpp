#include "triangle.h"
#include <cmath>
#include <format>
#include <iostream>

Triangle::Triangle() {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        vertex[i] = {0.0, 0.0};
    }
}

Triangle::Triangle(Point vertices[VERTICIES_COUNT]) {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        vertex[i] = vertices[i];
    }
}

Figure* Triangle::clone() const {
    Triangle* copy = new Triangle();
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        copy->vertex[i] = this->vertex[i];
    }
    return copy;
}

void Triangle::print(std::ostream& os) const {
    os << "Треугольник:" << std::endl;
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        os << std::format("Вершина {}: ({}, {})", i + 1, vertex[i].x, vertex[i].y);
    }
}

void Triangle::read(std::istream& is) {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        std::cout << "Enter triangle vertex coordinates (x y): "
                  << std::endl;
        is >> vertex[i].x >> vertex[i].y;
    }
}

Triangle& Triangle::operator=(const Triangle& r_fig) {
    if (this != &r_fig) {
        for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
            vertex[i] = r_fig.vertex[i];
        }
    }
    return *this;
}

Triangle& Triangle::operator=(Triangle&& r_fig) {
    if (this != &r_fig) {
        for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
            vertex[i] = std::move(r_fig.vertex[i]);
        }
    }
    return *this;
}

bool Triangle::operator==(const Triangle& r_fig) const {
    for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
        if ((vertex[i].x != r_fig.vertex[i].x) ||
            (vertex[i].y != r_fig.vertex[i].y)) {
            return false;
        }
    }
    return true;
}

Triangle::operator double() const {
    double a = std::sqrt(std::pow(vertex[1].x - vertex[0].x, 2) +
                         std::pow(vertex[1].y - vertex[0].y, 2));
    double b = std::sqrt(std::pow(vertex[2].x - vertex[1].x, 2) +
                         std::pow(vertex[2].y - vertex[1].y, 2));
    double c = std::sqrt(std::pow(vertex[0].x - vertex[2].x, 2) +
                         std::pow(vertex[0].y - vertex[2].y, 2));
    double s = (a + b + c) / 2;
    return std::sqrt(s * (s - a) * (s - b) * (s - c)); 
}

Point Triangle::getGeomitricCenter() const {
    return {.x = (vertex[0].x + vertex[1].x + vertex[2].x) / 3,
            .y = (vertex[0].y + vertex[1].y + vertex[2].y) / 3};
}

Triangle::~Triangle() {}
