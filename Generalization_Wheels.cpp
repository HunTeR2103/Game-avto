// Generalization_Wheels.cpp - OOP: Generalization (обобщение). Wheels.
//
// Принцип: Wheels обобщает Part — общий параметр size (диаметр) описывает
// разные типы колёс: штатные, литые, спортивные.

#include "Classes.h"

Wheels::Wheels(const std::string& name, int price, int speedBonus, int styleBonus, int size)
    : Part(name, price, speedBonus, styleBonus), size(size) {}

std::string Wheels::Type() const { return "Колёса"; }

std::string Wheels::InfoText() const {
    return Part::InfoText() + "   Диаметр: " + std::to_string(size) + " дюймов\n";
}

void Wheels::PrintInfo() const { std::cout << InfoText(); }
int Wheels::GetSize() const { return size; }
