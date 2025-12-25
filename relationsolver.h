#ifndef RELATION_SOLVER_H
#define RELATION_SOLVER_H

#include "Geometry.h"
#include <string>

class LineRelationAnalyzer {
public:
    LineRelationAnalyzer() = default;

    // Основной метод анализа
    void analyzeLinesRelationship(const Line3D& line1, const Line3D& line2);

    // Проверка взаимного расположения
    bool checkIfIntersecting(const Line3D& line1, const Line3D& line2);
    bool checkIfParallel(const Line3D& line1, const Line3D& line2);
    bool checkIfSkew(const Line3D& line1, const Line3D& line2);

    // Вычисление характеристик
    Vector3D findIntersection(const Line3D& line1, const Line3D& line2);
    double computeParallelDistance(const Line3D& line1, const Line3D& line2);
    double computeSkewLinesDistance(const Line3D& line1, const Line3D& line2);
    std::string getCommonPerpendicularEquation(const Line3D& line1, const Line3D& line2);

private:
    // Вспомогательные методы
    double computeSkewDistanceInternal(const Line3D& line1, const Line3D& line2) const;
};

#endif // RELATION_SOLVER_H
