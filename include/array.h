#pragma once

#include <vector>
#include <iostream>
#include <stdexcept>
#include "figure.h"

class Array {
public:
    Array();

    void PushItem(Figure* figure);
    void PopItem();
    void DeleteFigure(size_t index);
    size_t getSize() const;
    Figure& operator[](size_t index);
    void PrintFigures() const;
    double TotalArea() const;
    ~Array();

private:
    std::vector<Figure*> figures;
};
