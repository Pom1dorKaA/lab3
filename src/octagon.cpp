#include "octagon.h"
#include <cmath>
#include <format>
#include <iostream>

Octagon::Octagon() {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        vertex[i] = {0.0, 0.0};
    }
}

Octagon::Octagon(Point vertices[VERTICIES_COUNT]) {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        vertex[i] = vertices[i];
    }
}

Figure* Octagon::clone() const {
    Octagon* copy = new Octagon();
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        copy->vertex[i] = this->vertex[i];
    }
    return copy;
}

void Octagon::print(std::ostream& os) const {
    os << "Восьмиугольник:" << std::endl;
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        os << std::format("Вершина {}: ({}, {})", i + 1, vertex[i].x, vertex[i].y);
    }
}

void Octagon::read(std::istream& is) {
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        std::cout << "Enter octagon vertex coordinates (x y): "
                  << std::endl;
        is >> vertex[i].x >> vertex[i].y;
    }
}

Octagon& Octagon::operator=(const Octagon& r_fig) {
    if (this != &r_fig) {
        for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
            vertex[i] = r_fig.vertex[i];
        }
    }
    return *this;
}

Octagon& Octagon::operator=(Octagon&& r_fig) {
    if (this != &r_fig) {
        for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
            vertex[i] = std::move(r_fig.vertex[i]);
        }
    }
    return *this;
}

bool Octagon::operator==(const Octagon& r_fig) const {
    for (size_t i = 0; i < VERTICIES_COUNT; ++i) {
        if ((vertex[i].x != r_fig.vertex[i].x) ||
            (vertex[i].y != r_fig.vertex[i].y)) {
            return false;
        }
    }
    return true;
}

Octagon::operator double() const {
    double area = 0;
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        int next = (i + 1) % VERTICIES_COUNT;
        area += (vertex[i].x * vertex[next].y - vertex[next].x * vertex[i].y);
    }
    return std::abs(area) / 2.0;
}

Point Octagon::getGeomitricCenter() const {
    double centerX = 0, centerY = 0;
    for (int i = 0; i < VERTICIES_COUNT; ++i) {
        centerX += vertex[i].x;
        centerY += vertex[i].y;
    }
    return {centerX / VERTICIES_COUNT, centerY / VERTICIES_COUNT};
}

Octagon::~Octagon() {}
