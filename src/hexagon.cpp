#include "hexagon.h"
#include <cmath>
#include <format>
#include <iostream>

Hexagon::Hexagon() {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        vertex[i] = {0.0, 0.0};
    }
}

Hexagon::Hexagon(Point vertices[VERTICIES_COUNT]) {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        vertex[i] = vertices[i];
    }
}

Figure* Hexagon::clone() const {
    Hexagon* copy = new Hexagon();
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        copy->vertex[i] = this->vertex[i];
    }
    return copy;
}

void Hexagon::print(std::ostream& os) const {
    os << "Шестиугольник:" << std::endl;
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        os << std::format("Вершина {}: ({}, {})", i + 1, vertex[i].x, vertex[i].y);
    }
}

void Hexagon::read(std::istream& is) {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        std::cout << "Enter hexagon vertex coordinates (x y): "
                  << std::endl;
        is >> vertex[i].x >> vertex[i].y;
    }
}

Hexagon& Hexagon::operator=(const Hexagon& r_fig) {
    if (this != &r_fig) {
        for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
            vertex[i] = r_fig.vertex[i];
        }
    }
    return *this;
}

Hexagon& Hexagon::operator=(Hexagon&& r_fig) {
    if (this != &r_fig) {
        for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
            vertex[i] = std::move(r_fig.vertex[i]);
        }
    }
    return *this;
}

bool Hexagon::operator==(const Hexagon& r_fig) const {
    for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
        if ((vertex[i].x != r_fig.vertex[i].x) ||
            (vertex[i].y != r_fig.vertex[i].y)) {
            return false;
        }
    }
    return true;
}

Hexagon::operator double() const {
    double a = std::sqrt(std::pow(vertex[0].x - vertex[1].x, 2) +
                         std::pow(vertex[0].y - vertex[1].y, 2));
    return (pow(a, 2) * 3 * std::sqrt(3)) / 2;
}

Point Hexagon::getGeomitricCenter() const {
    return {.x = (vertex[0].x + vertex[3].x) / 2,
            .y = (vertex[0].y + vertex[3].y) / 2};
}

Hexagon::~Hexagon() {}
