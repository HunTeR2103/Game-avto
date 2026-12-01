#pragma once

// Classes.h - объявления всех классов предметной области Avtomobil.
//
// Конфигуратор автомобиля + 2D-заезд по рельефу.
// 10 основных классов (имя файла = принцип ООП + класс):
//   1) Part     - Specialization_Part.cpp   (специализация)
//   2) Engine   - Specialization_Part.cpp
//   3) Frame    - Specification_Frame.cpp   (спецификация)
//   4) Wheels   - Generalization_Wheels.cpp (обобщение)
//   5) Exhaust  - Extension_Exhaust.cpp     (расширение)
//   6) Paint    - Restriction_Paint.cpp     (ограничение)
//   7) Car      - Construction_Car.cpp      (конструирование)
//   8) Garage   - Variation_Garage.cpp      (варьирование)
//   9) Menu     - Combination_Menu.cpp      (комбинирование)
//  10) Game     - Polymorphism_Game.cpp     (полиморфизм)

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// --- Детали автомобиля (наследники Part) ---

// [Специализация] Базовый класс детали: общие поля name, price, speedBonus, styleBonus.
// Наследники (Engine, Frame, Wheels...) уточняют тип через переопределение Type() и InfoText().
class Part {
public:
    Part(const std::string& name, int price, int speedBonus, int styleBonus);
    virtual ~Part() = default;

    virtual std::string Type() const = 0;   // чисто виртуальный — каждый наследник задаёт свой тип
    virtual std::string InfoText() const;
    virtual void PrintInfo() const;

    std::string GetName() const;
    int GetPrice() const;
    int GetSpeedBonus() const;
    int GetStyleBonus() const;

protected:
    std::string name;
    int price;
    int speedBonus;
    int styleBonus;
};

// [Специализация] Двигатель — частный случай Part с дополнительным полем power (мощность).
class Engine : public Part {
public:
    Engine(const std::string& name, int price, int speedBonus, int styleBonus, int power);
    std::string Type() const override;
    std::string InfoText() const override;
    void PrintInfo() const override;
    int GetPower() const;

private:
    int power;
};

// [Спецификация] Кузов — уточняет Part, добавляя специфичный атрибут weight (масса кузова).
class Frame : public Part {
public:
    Frame(const std::string& name, int price, int speedBonus, int styleBonus, int weight);
    std::string Type() const override;
    std::string InfoText() const override;
    void PrintInfo() const override;
    int GetWeight() const;

private:
    int weight;
};

// [Обобщение] Колёса — обобщённая деталь Part с параметром size (диаметр диска).
class Wheels : public Part {
public:
    Wheels(const std::string& name, int price, int speedBonus, int styleBonus, int size);
    std::string Type() const override;
    std::string InfoText() const override;
    void PrintInfo() const override;
    int GetSize() const;

private:
    int size;
};

// [Расширение] Выхлоп — расширяет Part новым свойством loudness (громкость выхлопа).
class Exhaust : public Part {
public:
    Exhaust(const std::string& name, int price, int speedBonus, int styleBonus, int loudness);
    std::string Type() const override;
    std::string InfoText() const override;
    void PrintInfo() const override;
    int GetLoudness() const;

private:
    int loudness;
};

// [Ограничение] Покраска — ограничивает выбор фиксированным набором цветов (color).
class Paint : public Part {
public:
    Paint(const std::string& name, int price, int speedBonus, int styleBonus, const std::string& color);
    std::string Type() const override;
    std::string InfoText() const override;
    void PrintInfo() const override;
    std::string GetColor() const;

private:
    std::string color;
};

// --- Собранный автомобиль и гараж ---

// [Конструирование] Car — композитный объект: собирает Engine, Frame, Wheels, Exhaust, Paint.
class Car {
public:
    Car();

    void SetEngine(const Engine& engine);
    void SetFrame(const Frame& frame);
    void SetWheels(const Wheels& wheels);
    void SetExhaust(const Exhaust& exhaust);
    void SetPaint(const Paint& paint);

    const Engine& GetEngine() const;
    const Frame& GetFrame() const;
    const Wheels& GetWheels() const;
    const Exhaust& GetExhaust() const;
    const Paint& GetPaint() const;

    int TotalPrice() const;
    int TotalSpeed() const;
    int TotalStyle() const;
    std::string ResultText() const;
    std::string SummaryText() const;
    void PrintCar() const;

    double MaxRideSpeed() const;
    double Acceleration() const;
    double Stability() const;

private:
    Engine engine;
    Frame frame;
    Wheels wheels;
    Exhaust exhaust;
    Paint paint;
};

// [Варьирование] Garage — коллекция разных вариантов Car (добавление, удаление, выбор).
class Garage {
public:
    void AddCar(const Car& car);
    void RemoveAt(std::size_t index);
    void ShowGarage() const;
    int Count() const;
    bool Empty() const;
    const Car& At(std::size_t index) const;

private:
    std::vector<Car> cars;
};

// --- Вспомогательные классы приложения ---

// [Комбинирование] Menu — объединяет Part и консольный интерфейс (форматирование, выбор).
class Menu {
public:
    static std::string FormatPart(const Part* part);
    static int ChoosePartIndex(const std::string& title, const std::vector<std::unique_ptr<Part>>& parts);
};

// [Полиморфизм] Game — хранит детали как vector<unique_ptr<Part>> и вызывает виртуальные методы.
class Game {
public:
    Game();
    void Run(int argc, char* argv[]);

    Car& CurrentCar();
    const Car& CurrentCar() const;
    void SetCurrentCar(const Car& car);
    void ApplyPartChoice(int engineIdx, int frameIdx, int wheelsIdx, int exhaustIdx, int paintIdx);
    void SaveCurrentToGarage();
    void RemoveFromGarage(int index);
    const Garage& GetGarage() const;

    const std::vector<std::unique_ptr<Part>>& GetEngines() const;
    const std::vector<std::unique_ptr<Part>>& GetFrames() const;
    const std::vector<std::unique_ptr<Part>>& GetWheels() const;
    const std::vector<std::unique_ptr<Part>>& GetExhausts() const;
    const std::vector<std::unique_ptr<Part>>& GetPaints() const;

private:
    void ShowRules() const;

    Car current;
    Garage garage;
    std::vector<std::unique_ptr<Part>> engines;
    std::vector<std::unique_ptr<Part>> frames;
    std::vector<std::unique_ptr<Part>> wheels;
    std::vector<std::unique_ptr<Part>> exhausts;
    std::vector<std::unique_ptr<Part>> paints;
};
