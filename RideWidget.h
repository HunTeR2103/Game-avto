#pragma once

// RideWidget.h - 2D-заезд автомобиля по рельефу.
//
// Использует Car::MaxRideSpeed(), Acceleration(), Stability() — [Конструирование].
#include "Classes.h"
#include <QWidget>
class QTimer;
class RideWidget : public QWidget {
    Q_OBJECT
public:
    explicit RideWidget(QWidget* parent = nullptr);
    void SetCar(const Car& car);
    void StartRide();
    void StopRide();
protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
private slots:
    void Tick();
private:
    double TerrainHeight(double worldX) const;
    double TerrainSlope(double worldX) const;
    void ResetRide();
    void UpdatePhysics(double dt);
    Car car;
    QTimer* timer = nullptr;
    double x = 80.0, vx = 0.0, angle = 0.0, distance = 0.0, cameraX = 0.0;
    double maxSpeed = 120.0, acceleration = 2.0, maxLeanAngle = 0.9;
    bool gas = false, brake = false, leanLeft = false, leanRight = false;
    bool crashed = false, riding = false;
};