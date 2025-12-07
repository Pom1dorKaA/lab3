#pragma once
#include "figure.h"

class Hexagon final : public Figure {
public:
    Hexagon();
    Hexagon(Point vertices[6]);
    Point getGeomitricCenter() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Figure* clone() const override;
    Hexagon& operator=(const Hexagon& r_fig);
    Hexagon& operator=(Hexagon&& r_fig);
    bool operator==(const Hexagon& r_fig) const;
    operator double() const override;
    static constexpr int VERTICIES_COUNT = 6;
    ~Hexagon();

private:
    Point vertex[VERTICIES_COUNT];
};
