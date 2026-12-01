// Polymorphism_Game.cpp - OOP: Polymorphism (полиморфизм). Game.
//
// Принцип: Game хранит детали как vector<unique_ptr<Part>> — через базовый
// указатель вызываются виртуальные методы Type(), InfoText(); при сборке
// используется dynamic_cast для приведения к конкретному типу.

#include "Classes.h"
#include "MainWindow.h"
#include <QApplication>

Game::Game() {
    // Каталог деталей — каждый элемент полиморфен (Part*, фактически Engine/Frame/...)
    engines.push_back(std::make_unique<Engine>("Стандарт 1.6", 500, 20, 5, 90));
    engines.push_back(std::make_unique<Engine>("Спорт 2.0", 1400, 70, 20, 200));
    engines.push_back(std::make_unique<Engine>("Турбо 3.0", 2600, 110, 25, 350));

    frames.push_back(std::make_unique<Frame>("Седан", 300, 10, 5, 1200));
    frames.push_back(std::make_unique<Frame>("Хэтчбек", 900, 35, 15, 1100));
    frames.push_back(std::make_unique<Frame>("Купе", 1200, 15, 35, 1050));

    wheels.push_back(std::make_unique<Wheels>("Штатные", 200, 10, 5, 16));
    wheels.push_back(std::make_unique<Wheels>("Литые", 700, 35, 15, 18));
    wheels.push_back(std::make_unique<Wheels>("Спортивные", 650, 20, 25, 19));

    exhausts.push_back(std::make_unique<Exhaust>("Тихий", 150, 5, 5, 2));
    exhausts.push_back(std::make_unique<Exhaust>("Спортивный", 600, 25, 20, 7));
    exhausts.push_back(std::make_unique<Exhaust>("Прямоток", 900, 20, 35, 10));

    paints.push_back(std::make_unique<Paint>("Чёрный", 100, 0, 10, "черный"));
    paints.push_back(std::make_unique<Paint>("Красный", 350, 5, 25, "красный"));
    paints.push_back(std::make_unique<Paint>("Металлик", 700, 0, 45, "серебро"));
}

void Game::ShowRules() const {
    std::cout << "Правила: собери автомобиль, проедь трассу, не переворачивайся.\n";
}

Car& Game::CurrentCar() { return current; }
const Car& Game::CurrentCar() const { return current; }
void Game::SetCurrentCar(const Car& car) { current = car; }

// Сборка: dynamic_cast приводит Part* к конкретному типу детали
void Game::ApplyPartChoice(int ei, int fi, int wi, int xi, int pi) {
    current.SetEngine(*dynamic_cast<Engine*>(engines.at(ei).get()));
    current.SetFrame(*dynamic_cast<Frame*>(frames.at(fi).get()));
    current.SetWheels(*dynamic_cast<Wheels*>(wheels.at(wi).get()));
    current.SetExhaust(*dynamic_cast<Exhaust*>(exhausts.at(xi).get()));
    current.SetPaint(*dynamic_cast<Paint*>(paints.at(pi).get()));
}

void Game::SaveCurrentToGarage() { garage.AddCar(current); }

void Game::RemoveFromGarage(int index) {
    if (index >= 0 && index < garage.Count()) {
        garage.RemoveAt(static_cast<std::size_t>(index));
    }
}

const Garage& Game::GetGarage() const { return garage; }
const std::vector<std::unique_ptr<Part>>& Game::GetEngines() const { return engines; }
const std::vector<std::unique_ptr<Part>>& Game::GetFrames() const { return frames; }
const std::vector<std::unique_ptr<Part>>& Game::GetWheels() const { return wheels; }
const std::vector<std::unique_ptr<Part>>& Game::GetExhausts() const { return exhausts; }
const std::vector<std::unique_ptr<Part>>& Game::GetPaints() const { return paints; }

void Game::Run(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Avtomobil");
    MainWindow window(*this);
    window.show();
    (void)app.exec();
}
