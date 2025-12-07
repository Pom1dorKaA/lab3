#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>

#include "array.h"
#include "hexagon.h"
#include "triangle.h"
#include "octagon.h"

TEST(TriangleTest, CenterAndAreaCalculation) {
  Point vertices[3] = {{0, 0}, {4, 0}, {2, 3.464}};
  Triangle t(vertices);

  Point center = t.getGeomitricCenter();
  ASSERT_NEAR(center.x, 2.0, 1e-3);
  ASSERT_NEAR(center.y, 1.154, 1e-3);

  double expected_area = 6.928;
  ASSERT_NEAR(static_cast<double>(t), expected_area, 1e-3);
}

TEST(TriangleTest, EqualityOperator) {
  Point v1[3] = {{0, 0}, {4, 0}, {2, 3.464}};
  Point v2[3] = {{0, 0}, {4, 0}, {2, 3.464}};
  Point v3[3] = {{0, 0}, {2, 0}, {1, 1.732}};
  Triangle t1(v1);
  Triangle t2(v2);
  Triangle t3(v3);

  ASSERT_TRUE(t1 == t2);
  ASSERT_FALSE(t1 == t3);
}

TEST(HexagonTest, CenterAndAreaCalculation) {
  Point vertices[6] = {{1, 0},  {0.5, 0.866},   {-0.5, 0.866},
                       {-1, 0}, {-0.5, -0.866}, {0.5, -0.866}};
  Hexagon h(vertices);

  Point center = h.getGeomitricCenter();
  ASSERT_NEAR(center.x, 0.0, 1e-3);
  ASSERT_NEAR(center.y, 0.0, 1e-3);

  double expected_area = (3 * std::sqrt(3)) / 2.0;
  ASSERT_NEAR(static_cast<double>(h), expected_area, 1e-3);
}

TEST(HexagonTest, EqualityOperator) {
  Point v1[6] = {{1, 0},  {0.5, 0.866},   {-0.5, 0.866},
                 {-1, 0}, {-0.5, -0.866}, {0.5, -0.866}};
  Point v2[6] = {{1, 0},  {0.5, 0.866},   {-0.5, 0.866},
                 {-1, 0}, {-0.5, -0.866}, {0.5, -0.866}};
  Point v3[6] = {{0.5, 0},  {0.25, 0.433},   {-0.25, 0.433},
                 {-0.5, 0}, {-0.25, -0.433}, {0.25, -0.433}};
  Hexagon h1(v1);
  Hexagon h2(v2);
  Hexagon h3(v3);

  ASSERT_TRUE(h1 == h2);
  ASSERT_FALSE(h1 == h3);
}

TEST(OctagonTest, CenterAndAreaCalculation) {
  double angle = 0;
  double radius = 1.0;
  Point vertices[8];
  for (int i = 0; i < 8; ++i) {
    angle = i * 2 * M_PI / 8;
    vertices[i].x = radius * std::cos(angle);
    vertices[i].y = radius * std::sin(angle);
  }
  
  Octagon o(vertices);

  Point center = o.getGeomitricCenter();
  ASSERT_NEAR(center.x, 0.0, 0.01);
  ASSERT_NEAR(center.y, 0.0, 0.01);

  double expected_area = 2.0 * std::sqrt(2);
  ASSERT_NEAR(static_cast<double>(o), expected_area, 0.2);
}

TEST(ArrayTest, AllOperations) {
  Array arr;
  ASSERT_EQ(arr.getSize(), 0);

  Point t_verts[3] = {{0, 0}, {4, 0}, {2, 3.464}};
  Point h_verts[6] = {{1, 0},  {0.5, 0.866},   {-0.5, 0.866},
                      {-1, 0}, {-0.5, -0.866}, {0.5, -0.866}};
  Point o_verts[8] = {{1, 0.414},
                      {0.707, 0.707},
                      {0.414, 1},
                      {0, 1.414},
                      {-0.414, 1},
                      {-0.707, 0.707},
                      {-1, 0.414},
                      {-1.414, 0}};

  arr.PushItem(new Triangle(t_verts));
  arr.PushItem(new Hexagon(h_verts));

  ASSERT_EQ(arr.getSize(), 2);

  double expected_total_area = 6.928 + (3 * std::sqrt(3)) / 2.0;
  ASSERT_NEAR(arr.TotalArea(), expected_total_area, 1e-2);

  arr.PopItem();
  ASSERT_EQ(arr.getSize(), 1);
  ASSERT_NEAR(arr.TotalArea(), 6.928, 1e-3);

  arr.PushItem(new Hexagon(h_verts));
  ASSERT_EQ(arr.getSize(), 2);

  arr.DeleteFigure(0);
  ASSERT_EQ(arr.getSize(), 1);

  double hexagon_area = (3 * std::sqrt(3)) / 2.0;
  ASSERT_NEAR(arr.TotalArea(), hexagon_area, 1e-3);

  ASSERT_THROW(arr.DeleteFigure(10), std::out_of_range);
  ASSERT_THROW(arr[10], std::out_of_range);
}

TEST(ArrayTest, MixedFigures) {
  Array arr;

  Point t_verts[3] = {{0, 0}, {2, 0}, {1, 1.732}};
  Point h_verts[6] = {{1, 0},  {0.5, 0.866},   {-0.5, 0.866},
                      {-1, 0}, {-0.5, -0.866}, {0.5, -0.866}};

  arr.PushItem(new Triangle(t_verts));
  arr.PushItem(new Hexagon(h_verts));

  ASSERT_EQ(arr.getSize(), 2);

  double total_area = arr.TotalArea();
  ASSERT_GT(total_area, 0);

  arr.PrintFigures();
}