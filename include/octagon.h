#pragma once
#include "figure.h"

class Octagon final : public Figure {
public:
    Octagon();
    Octagon(Point vertices[8]);
    Point getGeomitricCenter() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Figure* clone() const override;
    Octagon& operator=(const Octagon& r_fig);
    Octagon& operator=(Octagon&& r_fig);
    bool operator==(const Octagon& r_fig) const;
    operator double() const override;
    static constexpr int VERTICIES_COUNT = 8;
    ~Octagon();

private:
    Point vertex[VERTICIES_COUNT];
};
