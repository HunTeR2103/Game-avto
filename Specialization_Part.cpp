// Specialization_Part.cpp - OOP: Specialization (специализация). Part, Engine.
//
// Принцип: общий класс Part описывает все детали; наследник Engine уточняет
// тип «Двигатель» и добавляет своё поле power.

#include "Classes.h"

// --- Part: базовая специализация детали ---

Part::Part(const std::string& name, int price, int speedBonus, int styleBonus)
    : name(name), price(price), speedBonus(speedBonus), styleBonus(styleBonus) {}

std::string Part::InfoText() const {
    return Type() + ": " + name + " | цена: " + std::to_string(price)
        + " | скорость: +" + std::to_string(speedBonus)
        + " | стиль: +" + std::to_string(styleBonus) + "\n";
}

void Part::PrintInfo() const { std::cout << InfoText(); }
std::string Part::GetName() const { return name; }
int Part::GetPrice() const { return price; }
int Part::GetSpeedBonus() const { return speedBonus; }
int Part::GetStyleBonus() const { return styleBonus; }

// --- Engine: специализация Part для двигателя ---

Engine::Engine(const std::string& name, int price, int speedBonus, int styleBonus, int power)
    : Part(name, price, speedBonus, styleBonus), power(power) {}

std::string Engine::Type() const { return "Двигатель"; }

std::string Engine::InfoText() const {
    return Part::InfoText() + "   Мощность: " + std::to_string(power) + " л.с.\n";
}

void Engine::PrintInfo() const { std::cout << InfoText(); }
int Engine::GetPower() const { return power; }
