// Combination_Menu.cpp - OOP: Combination (комбинирование). Menu.
//
// Принцип: Menu комбинирует класс Part с консольным интерфейсом —
// единый способ форматирования и выбора любой детали через указатель Part*.

#include "Classes.h"

std::string Menu::FormatPart(const Part* part) {
    if (!part) return {};
    return part->InfoText();  // полиморфный вызов — сработает нужный InfoText()
}

int Menu::ChoosePartIndex(const std::string& title, const std::vector<std::unique_ptr<Part>>& parts) {
    std::cout << "\n=== " << title << " ===\n";
    for (size_t i = 0; i < parts.size(); ++i) {
        std::cout << i + 1 << ") " << parts[i]->InfoText();
    }
    return 0;
}
