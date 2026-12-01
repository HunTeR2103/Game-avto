// main.cpp - точка входа приложения Avtomobil.
//
// Создаёт объект Game (полиморфизм) и запускает Qt-интерфейс.

#include "Classes.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    Game game;              // [Полиморфизм] центральный класс приложения
    game.Run(argc, argv);   // запуск MainWindow через Game::Run
    return 0;
}
