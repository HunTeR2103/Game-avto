// Construction_Car.cpp - OOP: Construction (конструирование). Car.
//
// Принцип: Car конструирует готовый автомобиль из отдельных деталей (Engine, Frame,
// Wheels, Exhaust, Paint) и вычисляет итоговые характеристики.

#include "Classes.h"

Car::Car()
    : engine("Стандарт 1.6", 500, 20, 5, 90),
      frame("Седан", 300, 10, 5, 1200),
      wheels("Штатные", 200, 10, 5, 16),
      exhaust("Тихий", 150, 5, 5, 2),
      paint("Чёрный", 100, 0, 10, "черный") {}

// Сеттеры — замена отдельных деталей при сборке
void Car::SetEngine(const Engine& v) { engine = v; }
void Car::SetFrame(const Frame& v) { frame = v; }
void Car::SetWheels(const Wheels& v) { wheels = v; }
void Car::SetExhaust(const Exhaust& v) { exhaust = v; }
void Car::SetPaint(const Paint& v) { paint = v; }

const Engine& Car::GetEngine() const { return engine; }
const Frame& Car::GetFrame() const { return frame; }
const Wheels& Car::GetWheels() const { return wheels; }
const Exhaust& Car::GetExhaust() const { return exhaust; }
const Paint& Car::GetPaint() const { return paint; }

// Итоговые характеристики — сумма/комбинация свойств всех деталей
int Car::TotalPrice() const {
    return engine.GetPrice() + frame.GetPrice() + wheels.GetPrice() + exhaust.GetPrice() + paint.GetPrice();
}

int Car::TotalSpeed() const {
    return 80 + engine.GetSpeedBonus() + frame.GetSpeedBonus() + wheels.GetSpeedBonus()
        + exhaust.GetSpeedBonus() + paint.GetSpeedBonus();
}

int Car::TotalStyle() const {
    return engine.GetStyleBonus() + frame.GetStyleBonus() + wheels.GetStyleBonus()
        + exhaust.GetStyleBonus() + paint.GetStyleBonus();
}

std::string Car::ResultText() const {
    if (TotalSpeed() >= 190 && TotalStyle() >= 70) return "Легендарный спорткар";
    if (TotalSpeed() >= 170) return "Очень быстрый автомобиль";
    if (TotalStyle() >= 70) return "Стильный шоу-кар";
    return "Надёжный городской автомобиль";
}

std::string Car::SummaryText() const {
    return "Двигатель: " + engine.GetName() + "\n"
        + "Кузов: " + frame.GetName() + "\n"
        + "Колёса: " + wheels.GetName() + "\n"
        + "Выхлоп: " + exhaust.GetName() + "\n"
        + "Покраска: " + paint.GetName() + "\n"
        + "Цена: " + std::to_string(TotalPrice()) + " тыс. руб.\n"
        + "Макс. скорость: " + std::to_string(TotalSpeed()) + " км/ч\n"
        + "Стиль: " + std::to_string(TotalStyle()) + " очков\n"
        + "Итог: " + ResultText();
}

void Car::PrintCar() const { std::cout << "\n----- ГОТОВЫЙ АВТОМОБИЛЬ -----\n" << SummaryText() << "\n"; }

// Параметры для 2D-заезда — зависят от собранных деталей
double Car::MaxRideSpeed() const { return TotalSpeed() * 0.95; }
double Car::Acceleration() const { return engine.GetPower() * 0.038 + wheels.GetSize() * 0.08; }
double Car::Stability() const {
    return 0.55 + frame.GetWeight() * 0.0004 + wheels.GetSize() * 0.01 - exhaust.GetLoudness() * 0.01;
}
