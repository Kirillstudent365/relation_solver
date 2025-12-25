#include <iostream>
#include "RelationSolver.h"

int main() {


    // Ввод координат
    double coords[12];
    std::string point_names[] = {"A1", "A2", "B1", "B2"};

    for (int i = 0; i < 4; i++) {
        std::cout << "Введите координаты точки " << point_names[i] << " (x y z): ";
        std::cin >> coords[i*3] >> coords[i*3+1] >> coords[i*3+2];
    }

    // Создание точек и линий
    Vector3D point1(coords[0], coords[1], coords[2]);
    Vector3D point2(coords[3], coords[4], coords[5]);
    Vector3D point3(coords[6], coords[7], coords[8]);
    Vector3D point4(coords[9], coords[10], coords[11]);

    Line3D line1(point1, point2);
    Line3D line2(point3, point4);

    // Анализ взаимного расположения
    LineRelationAnalyzer analyzer;
    analyzer.analyzeLinesRelationship(line1, line2);


    return 0;
}
