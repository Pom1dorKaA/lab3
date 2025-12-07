#pragma once
#include "figure.h"

class Triangle final : public Figure {
public:
    Triangle();
    Triangle(Point vertices[3]);
    Point getGeomitricCenter() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Figure* clone() const override;
    Triangle& operator=(const Triangle& r_fig);
    Triangle& operator=(Triangle&& r_fig);
    bool operator==(const Triangle& r_fig) const;
    operator double() const override;
    ~Triangle();
    static constexpr int VERTICIES_COUNT = 3;

private:
    Point vertex[VERTICIES_COUNT];
};
