// Extension_Exhaust.cpp - OOP: Extension (расширение). Exhaust.
//
// Принцип: Exhaust расширяет базовый Part новым свойством loudness (громкость),
// не меняя общую структуру детали (цена, бонусы скорости и стиля).

#include "Classes.h"

Exhaust::Exhaust(const std::string& name, int price, int speedBonus, int styleBonus, int loudness)
    : Part(name, price, speedBonus, styleBonus), loudness(loudness) {}

std::string Exhaust::Type() const { return "Выхлоп"; }

std::string Exhaust::InfoText() const {
    return Part::InfoText() + "   Громкость: " + std::to_string(loudness) + "/10\n";
}

void Exhaust::PrintInfo() const { std::cout << InfoText(); }
int Exhaust::GetLoudness() const { return loudness; }
