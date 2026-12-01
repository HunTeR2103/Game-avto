// Specification_Frame.cpp - OOP: Specification (спецификация). Frame.
//
// Принцип: Frame наследует Part и специфицирует его атрибутом weight (масса кузова),
// влияющим на устойчивость автомобиля при заезде.

#include "Classes.h"

Frame::Frame(const std::string& name, int price, int speedBonus, int styleBonus, int weight)
    : Part(name, price, speedBonus, styleBonus), weight(weight) {}

std::string Frame::Type() const { return "Кузов"; }

std::string Frame::InfoText() const {
    return Part::InfoText() + "   Масса: " + std::to_string(weight) + " кг\n";
}

void Frame::PrintInfo() const { std::cout << InfoText(); }
int Frame::GetWeight() const { return weight; }
