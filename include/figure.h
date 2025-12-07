#pragma once

#include <ostream>
#include <istream>
#include "point.h"

class Figure {
public:
    Figure() = default;
    virtual Figure* clone() const = 0;
    virtual Point getGeomitricCenter() const = 0;
    virtual operator double() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual ~Figure() = default;
};

inline std::ostream& operator<<(std::ostream& os, const Figure& fig) {
    fig.print(os);
    return os;
}

inline std::istream& operator>>(std::istream& is, Figure& fig) {
    fig.read(is);
    return is;
}
