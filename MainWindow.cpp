// MainWindow.cpp - интерфейс конфигуратора автомобиля.
// Страницы: главное меню, конфигуратор, гараж, заезд.
//
// Связь с ООП-классами:
//   Game        — [Полиморфизм]    каталог деталей, текущий Car, Garage
//   Car         — [Конструирование] сборка и характеристики в конфигураторе
//   Garage      — [Варьирование]   список сохранённых автомобилей
//   Part*       — [Полиморфизм]    FillCombo() работает с любой деталью

#include "MainWindow.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace {

QString AppStyleSheet() {
    return QString::fromUtf8(R"(
        QWidget {
            background-color: #0f1419;
            color: #e8edf5;
            font-family: 'Segoe UI';
            font-size: 13px;
        }
        QStackedWidget, QFrame#Card, QFrame#Panel {
            background-color: #171d26;
            border: 1px solid #2a3342;
            border-radius: 14px;
        }
        QLabel#AppTitle {
            font-size: 30px;
            font-weight: 700;
            color: #f3f6fb;
            letter-spacing: 2px;
        }
        QLabel#AppSubtitle, QLabel#SectionHint {
            color: #9aa8bc;
            font-size: 13px;
        }
        QLabel#SectionTitle {
            font-size: 18px;
            font-weight: 600;
            color: #f0f4fa;
            padding-bottom: 4px;
        }
        QLabel#FieldLabel {
            color: #b8c4d6;
            font-weight: 600;
            margin-top: 6px;
        }
        QLabel#StatsBadge {
            background-color: #1f2733;
            border: 1px solid #334055;
            border-radius: 10px;
            padding: 10px 12px;
            color: #dce4f2;
        }
        QLabel#SummaryBox {
            background-color: #121820;
            border: 1px solid #2d3848;
            border-radius: 12px;
            padding: 14px;
            color: #c9d3e3;
        }
        QPushButton {
            background-color: #243044;
            color: #edf2f8;
            border: 1px solid #3a4a60;
            border-radius: 10px;
            padding: 11px 18px;
            font-weight: 600;
        }
        QPushButton:hover {
            background-color: #2f3f56;
            border-color: #4d6480;
        }
        QPushButton:pressed {
            background-color: #1a2433;
        }
        QPushButton#Primary {
            background-color: #2f6fed;
            border-color: #4a84ff;
            color: white;
        }
        QPushButton#Primary:hover { background-color: #3d7cff; }
        QPushButton#Accent {
            background-color: #d85b2f;
            border-color: #f07a4d;
            color: white;
        }
        QPushButton#Accent:hover { background-color: #ea6d41; }
        QPushButton#Ghost {
            background-color: transparent;
            border-color: #3a4a60;
            color: #aebacc;
        }
        QPushButton#Danger {
            background-color: #8b2f2f;
            border-color: #c24a4a;
            color: white;
        }
        QPushButton#Danger:hover { background-color: #a53a3a; }
        CarPreviewWidget {
            background-color: #121820;
            border: 1px solid #2d3848;
            border-radius: 12px;
        }
        QComboBox {
            background-color: #1a2230;
            color: #edf2f8;
            border: 1px solid #334055;
            border-radius: 8px;
            padding: 8px 10px;
        }
        QComboBox:hover { border-color: #4d6480; }
        QComboBox::drop-down { border: none; width: 24px; }
        QComboBox QAbstractItemView {
            background-color: #1a2230;
            color: #edf2f8;
            selection-background-color: #2f6fed;
            border: 1px solid #334055;
        }
        QTextEdit {
            background-color: #121820;
            color: #d4deec;
            border: 1px solid #2d3848;
            border-radius: 12px;
            padding: 12px;
            font-family: Consolas, 'Courier New', monospace;
            font-size: 12px;
        }
        RideWidget {
            background-color: #0b1018;
            border: 2px solid #2a3342;
            border-radius: 16px;
        }
    )");
}

} // namespace

MainWindow::MainWindow(Game& gameRef, QWidget* parent)
    : QWidget(parent), game(gameRef) {
    setWindowTitle(QString::fromUtf8("Avtomobil — конфигуратор автомобиля"));
    setMinimumSize(980, 640);
    resize(1040, 680);
    ApplyAppStyle();

    stack = new QStackedWidget(this);
    stack->setObjectName("Stack");
    rideWidget = new RideWidget(this);

    auto* mainPage = new QWidget(this);
    auto* mainOuter = new QVBoxLayout(mainPage);
    mainOuter->setContentsMargins(28, 28, 28, 28);

    auto* mainCard = new QFrame(mainPage);
    mainCard->setObjectName("Card");
    auto* mainLayout = new QVBoxLayout(mainCard);
    mainLayout->setContentsMargins(36, 40, 36, 36);
    mainLayout->setSpacing(14);

    auto* title = new QLabel(QString::fromUtf8("AVTOMOBIL"), mainCard);
    title->setObjectName("AppTitle");
    title->setAlignment(Qt::AlignCenter);
    auto* subtitle = new QLabel(QString::fromUtf8("Собери автомобиль, сохрани в гараж и проедь по холмистой трассе."), mainCard);
    subtitle->setObjectName("AppSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setWordWrap(true);

    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);
    mainLayout->addSpacing(18);
    auto* btnConfig = MakeMenuButton(QString::fromUtf8("Собрать автомобиль"), "primary", mainCard);
    auto* btnGarage = MakeMenuButton(QString::fromUtf8("Гараж"), "accent", mainCard);
    auto* btnRide = MakeMenuButton(QString::fromUtf8("Заезд"), "primary", mainCard);
    auto* btnQuit = MakeMenuButton(QString::fromUtf8("Выход"), "ghost", mainCard);
    mainLayout->addWidget(btnConfig);
    mainLayout->addWidget(btnGarage);
    mainLayout->addWidget(btnRide);
    mainLayout->addStretch();
    mainLayout->addWidget(btnQuit);

    mainOuter->addStretch();
    mainOuter->addWidget(mainCard);
    mainOuter->addStretch();

    auto* configPage = new QWidget(this);
    auto* configOuter = new QVBoxLayout(configPage);
    configOuter->setContentsMargins(24, 24, 24, 24);
    configOuter->addWidget(MakeSectionTitle(QString::fromUtf8("Конфигуратор"), configPage));

    auto* configPanel = new QFrame(configPage);
    configPanel->setObjectName("Panel");
    auto* configHBox = new QHBoxLayout(configPanel);
    configHBox->setContentsMargins(20, 20, 20, 20);
    configHBox->setSpacing(20);

    auto* leftCol = new QWidget(configPanel);
    auto* leftLayout = new QVBoxLayout(leftCol);
    leftLayout->setSpacing(8);

    engineCombo = new QComboBox(leftCol);
    frameCombo = new QComboBox(leftCol);
    wheelsCombo = new QComboBox(leftCol);
    exhaustCombo = new QComboBox(leftCol);
    paintCombo = new QComboBox(leftCol);

    FillCombo(engineCombo, game.GetEngines());
    FillCombo(frameCombo, game.GetFrames());
    FillCombo(wheelsCombo, game.GetWheels());
    FillCombo(exhaustCombo, game.GetExhausts());
    FillCombo(paintCombo, game.GetPaints());

    auto addField = [&](const QString& label, QComboBox* combo) {
        auto* lbl = new QLabel(label, leftCol);
        lbl->setObjectName("FieldLabel");
        leftLayout->addWidget(lbl);
        leftLayout->addWidget(combo);
    };

    addField(QString::fromUtf8("Двигатель"), engineCombo);
    addField(QString::fromUtf8("Кузов"), frameCombo);
    addField(QString::fromUtf8("Колёса"), wheelsCombo);
    addField(QString::fromUtf8("Выхлоп"), exhaustCombo);
    addField(QString::fromUtf8("Покраска"), paintCombo);

    auto* rightCol = new QWidget(configPanel);
    auto* rightLayout = new QVBoxLayout(rightCol);
    rightLayout->setSpacing(12);

    configPreview = new CarPreviewWidget(rightCol);
    configPreview->setMinimumSize(320, 200);

    configStats = new QLabel(rightCol);
    configStats->setObjectName("StatsBadge");
    configStats->setWordWrap(true);

    configSummary = new QLabel(rightCol);
    configSummary->setObjectName("SummaryBox");
    configSummary->setWordWrap(true);
    configSummary->setMinimumWidth(300);

    rightLayout->addWidget(new QLabel(QString::fromUtf8("Превью автомобиля:"), rightCol));
    rightLayout->addWidget(configPreview);
    rightLayout->addWidget(configStats);
    rightLayout->addWidget(configSummary, 1);

    configHBox->addWidget(leftCol, 1);
    configHBox->addWidget(rightCol, 2);
    configOuter->addWidget(configPanel, 1);

    auto* configButtons = new QHBoxLayout();
    auto* btnApply = MakeMenuButton(QString::fromUtf8("Применить"), "primary", configPage);
    auto* btnSave = MakeMenuButton(QString::fromUtf8("В гараж"), "accent", configPage);
    auto* btnBackConfig = MakeMenuButton(QString::fromUtf8("Назад"), "ghost", configPage);
    configButtons->addWidget(btnApply);
    configButtons->addWidget(btnSave);
    configButtons->addStretch();
    configButtons->addWidget(btnBackConfig);
    configOuter->addLayout(configButtons);

    auto* garagePage = new QWidget(this);
    auto* garageOuter = new QVBoxLayout(garagePage);
    garageOuter->setContentsMargins(24, 24, 24, 24);
    garageOuter->addWidget(MakeSectionTitle(QString::fromUtf8("Гараж"), garagePage));

    auto* garagePanel = new QFrame(garagePage);
    garagePanel->setObjectName("Panel");
    auto* garageLayout = new QVBoxLayout(garagePanel);
    garageLayout->setContentsMargins(20, 20, 20, 20);
    garageLayout->setSpacing(12);

    garageCombo = new QComboBox(garagePanel);

    auto* garageContent = new QHBoxLayout();
    garageContent->setSpacing(16);

    garageView = new QTextEdit(garagePanel);
    garageView->setReadOnly(true);

    garagePreview = new CarPreviewWidget(garagePanel);
    garagePreview->setMinimumSize(320, 220);

    garageContent->addWidget(garageView, 2);
    garageContent->addWidget(garagePreview, 1);

    garageLayout->addWidget(new QLabel(QString::fromUtf8("Сохранённые автомобили:"), garagePanel));
    garageLayout->addWidget(garageCombo);
    garageLayout->addLayout(garageContent, 1);

    garageOuter->addWidget(garagePanel, 1);

    auto* btnLoad = MakeMenuButton(QString::fromUtf8("Взять на заезд"), "primary", garagePage);
    auto* btnDelete = MakeMenuButton(QString::fromUtf8("Удалить"), "danger", garagePage);
    auto* btnBackGarage = MakeMenuButton(QString::fromUtf8("Назад"), "ghost", garagePage);

    auto* garageButtons = new QHBoxLayout();
    garageButtons->addWidget(btnLoad);
    garageButtons->addWidget(btnDelete);
    garageButtons->addStretch();
    garageButtons->addWidget(btnBackGarage);
    garageOuter->addLayout(garageButtons);

    auto* ridePage = new QWidget(this);
    auto* rideOuter = new QVBoxLayout(ridePage);
    rideOuter->setContentsMargins(20, 20, 20, 20);
    rideOuter->setSpacing(12);
    rideOuter->addWidget(MakeSectionTitle(QString::fromUtf8("Заезд по трассе"), ridePage));
    rideOuter->addWidget(rideWidget, 1);

    auto* rideButtons = new QHBoxLayout();
    auto* btnStart = MakeMenuButton(QString::fromUtf8("Старт / рестарт"), "accent", ridePage);
    auto* btnBackRide = MakeMenuButton(QString::fromUtf8("Назад в меню"), "ghost", ridePage);
    rideButtons->addWidget(btnStart);
    rideButtons->addStretch();
    rideButtons->addWidget(btnBackRide);
    rideOuter->addLayout(rideButtons);

    stack->addWidget(mainPage);
    stack->addWidget(configPage);
    stack->addWidget(garagePage);
    stack->addWidget(ridePage);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->addWidget(stack);

    connect(btnConfig, &QPushButton::clicked, this, &MainWindow::ShowConfigurator);
    connect(btnGarage, &QPushButton::clicked, this, &MainWindow::ShowGarage);
    connect(btnRide, &QPushButton::clicked, this, &MainWindow::ShowRide);
    connect(btnQuit, &QPushButton::clicked, this, &QWidget::close);
    connect(btnBackConfig, &QPushButton::clicked, this, &MainWindow::ShowMainMenu);
    connect(btnBackGarage, &QPushButton::clicked, this, &MainWindow::ShowMainMenu);
    connect(btnBackRide, &QPushButton::clicked, this, &MainWindow::ShowMainMenu);
    connect(btnApply, &QPushButton::clicked, this, &MainWindow::UpdateConfiguratorPreview);
    connect(btnSave, &QPushButton::clicked, this, &MainWindow::SaveToGarage);
    connect(btnStart, &QPushButton::clicked, rideWidget, &RideWidget::StartRide);
    connect(btnLoad, &QPushButton::clicked, this, [this]() {
        LoadGarageCar(garageCombo->currentIndex());
    });
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::DeleteGarageCar);
    connect(garageCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::UpdateGarageSelection);

    connect(engineCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::UpdateConfiguratorPreview);
    connect(frameCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::UpdateConfiguratorPreview);
    connect(wheelsCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::UpdateConfiguratorPreview);
    connect(exhaustCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::UpdateConfiguratorPreview);
    connect(paintCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::UpdateConfiguratorPreview);

    UpdateConfiguratorPreview();
    ShowMainMenu();
}

void MainWindow::ApplyAppStyle() {
    setStyleSheet(AppStyleSheet());
}

QLabel* MainWindow::MakeSectionTitle(const QString& text, QWidget* parent) const {
    auto* label = new QLabel(text, parent);
    label->setObjectName("SectionTitle");
    return label;
}

QPushButton* MainWindow::MakeMenuButton(const QString& text, const QString& accent, QWidget* parent) {
    auto* button = new QPushButton(text, parent);
    if (accent == "primary") {
        button->setObjectName("Primary");
    } else if (accent == "accent") {
        button->setObjectName("Accent");
    } else if (accent == "ghost") {
        button->setObjectName("Ghost");
    } else if (accent == "danger") {
        button->setObjectName("Danger");
    }
    return button;
}

// [Полиморфизм] один метод заполняет список для любого типа детали (Engine, Frame, ...)
void MainWindow::FillCombo(QComboBox* combo, const std::vector<std::unique_ptr<Part>>& parts) {
    combo->clear();
    for (const auto& part : parts) {
        combo->addItem(PartComboLabel(part.get()));
    }
}

// [Полиморфизм] part->Type() — виртуальный вызов, возвращает тип конкретной детали
QString MainWindow::PartComboLabel(const Part* part) const {
    if (!part) {
        return {};
    }
    return QString::fromStdString(part->GetName() + "  |  " + part->Type());
}

void MainWindow::ShowMainMenu() {
    rideWidget->StopRide();
    stack->setCurrentIndex(0);
}

void MainWindow::ShowConfigurator() {
    stack->setCurrentIndex(1);
    UpdateConfiguratorPreview();
}

void MainWindow::ShowGarage() {
    RefreshGarageCombo();
    UpdateGarageSelection();
    stack->setCurrentIndex(2);
}

void MainWindow::RefreshGarageCombo() {
    garageCombo->blockSignals(true);
    garageCombo->clear();
    const Garage& garage = game.GetGarage();
    for (int i = 0; i < garage.Count(); ++i) {
        const Car& car = garage.At(static_cast<size_t>(i));
        garageCombo->addItem(QString::fromUtf8("Автомобиль %1 — %2")
            .arg(i + 1)
            .arg(QString::fromStdString(car.ResultText())));
    }
    garageCombo->blockSignals(false);
}

void MainWindow::UpdateGarageSelection() {
    const Garage& garage = game.GetGarage();
    if (garage.Empty()) {
        garageView->setPlainText(QString::fromUtf8(
            "Гараж пуст.\n\nСобери автомобиль в конфигураторе и нажми «В гараж»."));
        garagePreview->ClearPreview();
        return;
    }

    int index = garageCombo->currentIndex();
    if (index < 0 || index >= garage.Count()) {
        index = 0;
        garageCombo->setCurrentIndex(0);
    }

    const Car& selected = garage.At(static_cast<size_t>(index));
    garageView->setPlainText(QString::fromStdString(selected.SummaryText()));
    garagePreview->SetCar(selected);
}

void MainWindow::DeleteGarageCar() {
    const int index = garageCombo->currentIndex();
    if (index < 0 || index >= game.GetGarage().Count()) {
        return;
    }

    game.RemoveFromGarage(index);
    RefreshGarageCombo();
    UpdateGarageSelection();
}

void MainWindow::ShowRide() {
    rideWidget->SetCar(game.CurrentCar());
    stack->setCurrentIndex(3);
    rideWidget->StartRide();
}

// [Конструирование] собирает Car из выбранных деталей и обновляет превью
void MainWindow::UpdateConfiguratorPreview() {
    game.ApplyPartChoice(
        engineCombo->currentIndex(),
        frameCombo->currentIndex(),
        wheelsCombo->currentIndex(),
        exhaustCombo->currentIndex(),
        paintCombo->currentIndex());

    const Car& currentCar = game.CurrentCar();

    configStats->setText(QString::fromUtf8(
        "Цена: %1 тыс. руб.   |   Скорость: %2 км/ч   |   Стиль: %3\n%4")
        .arg(currentCar.TotalPrice())
        .arg(currentCar.TotalSpeed())
        .arg(currentCar.TotalStyle())
        .arg(QString::fromStdString(currentCar.ResultText())));

    QString details = QString::fromUtf8("Детали конфигурации\n\n");

    const Part* parts[] = {
        game.GetEngines().at(static_cast<size_t>(engineCombo->currentIndex())).get(),
        game.GetFrames().at(static_cast<size_t>(frameCombo->currentIndex())).get(),
        game.GetWheels().at(static_cast<size_t>(wheelsCombo->currentIndex())).get(),
        game.GetExhausts().at(static_cast<size_t>(exhaustCombo->currentIndex())).get(),
        game.GetPaints().at(static_cast<size_t>(paintCombo->currentIndex())).get()
    };

    for (const Part* part : parts) {
        details += QString::fromStdString(Menu::FormatPart(part));
    }

    details += "\n" + QString::fromStdString(currentCar.SummaryText());
    configSummary->setText(details);
    configPreview->SetCar(currentCar);
}

// [Варьирование] сохраняет текущий Car как новый вариант в Garage
void MainWindow::SaveToGarage() {
    UpdateConfiguratorPreview();
    game.SaveCurrentToGarage();
}

void MainWindow::LoadGarageCar(int index) {
    if (index < 0 || index >= game.GetGarage().Count()) {
        return;
    }
    game.SetCurrentCar(game.GetGarage().At(static_cast<size_t>(index)));
    rideWidget->SetCar(game.CurrentCar());
    ShowRide();
}
