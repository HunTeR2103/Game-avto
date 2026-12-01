// Restriction_Paint.cpp - OOP: Restriction (ограничение). Paint.
//
// Принцип: Paint ограничивает выбор цвета фиксированным набором значений
// (черный, красный, серебро) — нельзя задать произвольный цвет.

#include "Classes.h"

Paint::Paint(const std::string& name, int price, int speedBonus, int styleBonus, const std::string& color)
    : Part(name, price, speedBonus, styleBonus), color(color) {}

std::string Paint::Type() const { return "Покраска"; }

std::string Paint::InfoText() const {
    return Part::InfoText() + "   Цвет: " + color + "\n";
}

void Paint::PrintInfo() const { std::cout << InfoText(); }
std::string Paint::GetColor() const { return color; }
