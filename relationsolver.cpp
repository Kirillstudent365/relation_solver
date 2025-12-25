#include "RelationSolver.h"
#include <iostream>
#include <cmath>

void LineRelationAnalyzer::analyzeLinesRelationship(const Line3D& line1, const Line3D& line2) {
    if (checkIfIntersecting(line1, line2)) {
        Vector3D intersection = findIntersection(line1, line2);
        std::cout << "Линии пересекаются в точке ("
                  << intersection.getX() << ", "
                  << intersection.getY() << ", "
                  << intersection.getZ() << ")\n";
    }
    else if (checkIfParallel(line1, line2)) {
        double distance = computeParallelDistance(line1, line2);
        std::cout << "Линии параллельны, расстояние: " << distance << "\n";
    }
    else if (checkIfSkew(line1, line2)) {
        double distance = computeSkewLinesDistance(line1, line2);
        std::string perpendicular_eq = getCommonPerpendicularEquation(line1, line2);
        std::cout << "Линии скрещиваются, минимальное расстояние: " << distance << "\n";
        std::cout << "Уравнение общего перпендикуляра: " << perpendicular_eq << "\n";
    }
    else {
        std::cout << "Невозможно определить взаимное расположение линий.\n";
    }
}

bool LineRelationAnalyzer::checkIfIntersecting(const Line3D& line1, const Line3D& line2) {
    // Если линии параллельны, они не пересекаются
    if (checkIfParallel(line1, line2)) {
        return false;
    }

    Vector3D dir1 = line1.getDirection();
    Vector3D dir2 = line2.getDirection();
    Vector3D connecting = line2.getStart().subtract(line1.getStart());

    // Вычисляем смешанное произведение
    Vector3D cross_dir = dir1.crossProduct(dir2);
    double mixed_product = connecting.dotProduct(cross_dir);

    // Если смешанное произведение близко к нулю, линии лежат в одной плоскости
    return std::abs(mixed_product) < CALCULATION_TOLERANCE;
}

bool LineRelationAnalyzer::checkIfParallel(const Line3D& line1, const Line3D& line2) {
    Vector3D dir1 = line1.getDirection();
    Vector3D dir2 = line2.getDirection();
    return dir1.isCollinearWith(dir2);
}

bool LineRelationAnalyzer::checkIfSkew(const Line3D& line1, const Line3D& line2) {
    return !checkIfIntersecting(line1, line2) && !checkIfParallel(line1, line2);
}

Vector3D LineRelationAnalyzer::findIntersection(const Line3D& line1, const Line3D& line2) {
    Vector3D dir1 = line1.getDirection();
    Vector3D dir2 = line2.getDirection();
    Vector3D start_diff = line2.getStart().subtract(line1.getStart());

    // Решаем систему уравнений для нахождения параметра t
    Vector3D cross_dirs = dir1.crossProduct(dir2);
    Vector3D cross_diff = start_diff.crossProduct(dir2);

    double denominator = cross_dirs.dotProduct(cross_dirs);
    double t = cross_diff.dotProduct(cross_dirs) / denominator;

    // Вычисляем точку пересечения
    return line1.getStart().add(dir1.multiply(t));
}

double LineRelationAnalyzer::computeParallelDistance(const Line3D& line1, const Line3D& line2) {
    Vector3D dir1 = line1.getDirection();
    Vector3D connecting = line2.getStart().subtract(line1.getStart());

    // Проекция вектора между точками на направляющий вектор
    double projection_length = connecting.dotProduct(dir1) / dir1.dotProduct(dir1);
    Vector3D projection = dir1.multiply(projection_length);

    // Перпендикулярный компонент
    Vector3D perpendicular = connecting.subtract(projection);
    return perpendicular.magnitude();
}

double LineRelationAnalyzer::computeSkewLinesDistance(const Line3D& line1, const Line3D& line2) {
    return computeSkewDistanceInternal(line1, line2);
}

std::string LineRelationAnalyzer::getCommonPerpendicularEquation(const Line3D& line1, const Line3D& line2) {
    Vector3D dir1 = line1.getDirection();
    Vector3D dir2 = line2.getDirection();

    // Направляющий вектор общего перпендикуляра
    Vector3D perpendicular_dir = dir1.crossProduct(dir2);

    // Формируем уравнение плоскости
    std::string equation = std::to_string(perpendicular_dir.getX()) + "x + " +
                           std::to_string(perpendicular_dir.getY()) + "y + " +
                           std::to_string(perpendicular_dir.getZ()) + "z = 0";
    return equation;
}

double LineRelationAnalyzer::computeSkewDistanceInternal(const Line3D& line1, const Line3D& line2) const {
    Vector3D dir1 = line1.getDirection();
    Vector3D dir2 = line2.getDirection();
    Vector3D connecting = line2.getStart().subtract(line1.getStart());

    // Вектор, перпендикулярный обоим направляющим
    Vector3D normal = dir1.crossProduct(dir2);

    // Расстояние между скрещивающимися прямыми
    double numerator = std::abs(connecting.dotProduct(normal));
    double denominator = normal.magnitude();

    return numerator / denominator;
}
