// Variation_Garage.cpp - OOP: Variation (варьирование). Garage.
//
// Принцип: Garage хранит множество вариантов собранных Car — можно добавлять,
// удалять и выбирать разные конфигурации автомобилей.

#include "Classes.h"

void Garage::AddCar(const Car& car) { cars.push_back(car); }

void Garage::RemoveAt(std::size_t index) {
    if (index < cars.size()) {
        cars.erase(cars.begin() + static_cast<std::ptrdiff_t>(index));
    }
}

void Garage::ShowGarage() const {
    if (cars.empty()) { std::cout << "\nГараж пуст. Сначала собери автомобиль.\n"; return; }
    std::cout << "\n===== МОЙ ГАРАЖ =====\n";
    for (size_t i = 0; i < cars.size(); ++i) {
        std::cout << "\nАвтомобиль #" << i + 1;
        cars[i].PrintCar();
    }
}

int Garage::Count() const { return static_cast<int>(cars.size()); }
bool Garage::Empty() const { return cars.empty(); }
const Car& Garage::At(std::size_t index) const { return cars.at(index); }
