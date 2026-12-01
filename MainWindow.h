#pragma once

// MainWindow.h - главное окно Qt: меню, конфигуратор, гараж и заезд.
//
// UI-слой: использует классы Game, Car, Garage (ООП-модель) для экранов
// конфигуратора, гаража и 2D-заезда.

#include "CarPreviewWidget.h"
#include "Classes.h"
#include "RideWidget.h"

#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QTextEdit>
#include <QWidget>

class MainWindow : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(Game& game, QWidget* parent = nullptr);

private slots:
    void ShowMainMenu();
    void ShowConfigurator();
    void ShowGarage();
    void ShowRide();
    void UpdateConfiguratorPreview();
    void SaveToGarage();
    void UpdateGarageSelection();
    void LoadGarageCar(int index);
    void DeleteGarageCar();

private:
    void ApplyAppStyle();
    void FillCombo(QComboBox* combo, const std::vector<std::unique_ptr<Part>>& parts);
    QString PartComboLabel(const Part* part) const;
    QLabel* MakeSectionTitle(const QString& text, QWidget* parent) const;
    QPushButton* MakeMenuButton(const QString& text, const QString& accent, QWidget* parent);
    void RefreshGarageCombo();

    Game& game;

    QStackedWidget* stack = nullptr;
    QLabel* configSummary = nullptr;
    QLabel* configStats = nullptr;
    CarPreviewWidget* configPreview = nullptr;
    QTextEdit* garageView = nullptr;
    CarPreviewWidget* garagePreview = nullptr;
    RideWidget* rideWidget = nullptr;

    QComboBox* engineCombo = nullptr;
    QComboBox* frameCombo = nullptr;
    QComboBox* wheelsCombo = nullptr;
    QComboBox* exhaustCombo = nullptr;
    QComboBox* paintCombo = nullptr;
    QComboBox* garageCombo = nullptr;
};
