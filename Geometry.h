#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <cmath>
#include <string>

const double CALCULATION_TOLERANCE = 1e-8;

class Vector3D {
public:
    Vector3D() : x(0.0), y(0.0), z(0.0) {}
    Vector3D(double x_val, double y_val, double z_val) : x(x_val), y(y_val), z(z_val) {}

    // Доступ к координатам
    double getX() const { return x; }
    double getY() const { return y; }
    double getZ() const { return z; }

    // Установка координат
    void setCoordinates(double x_val, double y_val, double z_val) {
        x = x_val; y = y_val; z = z_val;
    }

    // Арифметические операции
    Vector3D add(const Vector3D& other) const {
        return Vector3D(x + other.x, y + other.y, z + other.z);
    }

    Vector3D subtract(const Vector3D& other) const {
        return Vector3D(x - other.x, y - other.y, z - other.z);
    }

    Vector3D multiply(double factor) const {
        return Vector3D(x * factor, y * factor, z * factor);
    }

    Vector3D divide(double divisor) const {
        return Vector3D(x / divisor, y / divisor, z / divisor);
    }

    // Скалярное произведение
    double dotProduct(const Vector3D& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    // Векторное произведение
    Vector3D crossProduct(const Vector3D& other) const {
        double cross_x = y * other.z - z * other.y;
        double cross_y = z * other.x - x * other.z;
        double cross_z = x * other.y - y * other.x;
        return Vector3D(cross_x, cross_y, cross_z);
    }

    // Длина вектора
    double magnitude() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    // Проверка на коллинеарность
    bool isCollinearWith(const Vector3D& other) const {
        Vector3D cross = crossProduct(other);
        return cross.magnitude() < CALCULATION_TOLERANCE;
    }

private:
    double x, y, z;
};

class Line3D {
public:
    Line3D() {}
    Line3D(const Vector3D& start_point, const Vector3D& end_point)
        : start_point(start_point), end_point(end_point) {}

    // Получение характеристик линии
    Vector3D getStart() const { return start_point; }
    Vector3D getEnd() const { return end_point; }
    Vector3D getDirection() const { return end_point.subtract(start_point); }

    // Установка точек линии
    void setStartPoint(const Vector3D& point) { start_point = point; }
    void setEndPoint(const Vector3D& point) { end_point = point; }

    // Смещение линии
    Line3D translate(const Vector3D& translation) const {
        return Line3D(start_point.add(translation), end_point.add(translation));
    }

private:
    Vector3D start_point;
    Vector3D end_point;
};

#endif // GEOMETRY_H
