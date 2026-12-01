#pragma once

// CarPreviewWidget.h - превью автомобиля (конфигуратор и гараж).
//
// Отображает собранный Car: кузов [Спецификация], колёса [Обобщение],
// выхлоп [Расширение], цвет [Ограничение].

#include "Classes.h"

#include <QWidget>

class CarPreviewWidget : public QWidget {
    Q_OBJECT

public:
    explicit CarPreviewWidget(QWidget* parent = nullptr);

    void SetCar(const Car& car);
    void ClearPreview();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    bool hasCar = false;
    Car car;
};
