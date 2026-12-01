// CarPreviewWidget.cpp - отрисовка автомобиля с учётом деталей Car.
//
// Визуализация ООП-модели: Frame (кузов), Wheels (колёса), Exhaust (выхлоп), Paint (цвет).

#include "CarPreviewWidget.h"

#include <QFont>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

#include <cmath>
#include <functional>

namespace {

QColor PaintToQColor(const Paint& paint) {
    const std::string color = paint.GetColor();
    if (color == "красный") return QColor(210, 45, 45);
    if (color == "серебро") return QColor(175, 182, 195);
    return QColor(28, 32, 38);
}

QColor PaintToHighlight(const Paint& paint) {
    const std::string color = paint.GetColor();
    if (color == "красный") return QColor(255, 110, 110);
    if (color == "серебро") return QColor(245, 248, 255);
    return QColor(70, 76, 88);
}

enum class FrameKind { Sedan, Hatchback, Coupe };
enum class WheelKind { Stock, Alloy, Sport };
enum class ExhaustKind { Quiet, Sport, Straight };

FrameKind FrameFrom(const Frame& frame) {
    const std::string name = frame.GetName();
    if (name == "Хэтчбек") return FrameKind::Hatchback;
    if (name == "Купе") return FrameKind::Coupe;
    return FrameKind::Sedan;
}

WheelKind WheelsFrom(const Wheels& wheels) {
    const std::string name = wheels.GetName();
    if (name == "Литые") return WheelKind::Alloy;
    if (name == "Спортивные") return WheelKind::Sport;
    return WheelKind::Stock;
}

ExhaustKind ExhaustFrom(const Exhaust& exhaust) {
    const std::string name = exhaust.GetName();
    if (name == "Спортивный") return ExhaustKind::Sport;
    if (name == "Прямоток") return ExhaustKind::Straight;
    return ExhaustKind::Quiet;
}

struct BodyShape {
    QPolygonF chassis;
    QPolygonF cabin;
    QPointF headlight;
    QPointF rearWindowTop;
    bool hatchLine = false;
    bool coupeRoof = false;
};

BodyShape BodyForFrame(FrameKind kind, const std::function<QPointF(double, double)>& pt) {
    BodyShape shape;
    switch (kind) {
    case FrameKind::Hatchback:
        shape.chassis << pt(-54, 8) << pt(56, 8) << pt(60, -4) << pt(52, -30)
                      << pt(18, -30) << pt(-8, -22) << pt(-58, -4);
        shape.cabin << pt(-6, -6) << pt(34, -6) << pt(28, -30) << pt(-8, -22);
        shape.headlight = pt(56, -8);
        shape.rearWindowTop = pt(18, -30);
        shape.hatchLine = true;
        break;
    case FrameKind::Coupe:
        shape.chassis << pt(-58, 6) << pt(68, 6) << pt(70, -18) << pt(48, -30)
                      << pt(14, -30) << pt(-10, -24) << pt(-62, -10);
        shape.cabin << pt(16, -14) << pt(44, -14) << pt(38, -30) << pt(14, -30);
        shape.headlight = pt(66, -12);
        shape.rearWindowTop = pt(14, -30);
        shape.coupeRoof = true;
        break;
    case FrameKind::Sedan:
    default:
        shape.chassis << pt(-62, 8) << pt(66, 8) << pt(72, -14) << pt(42, -34)
                      << pt(-38, -34) << pt(-66, -14);
        shape.cabin << pt(8, -14) << pt(48, -14) << pt(38, -34) << pt(0, -34);
        shape.headlight = pt(64, -10);
        shape.rearWindowTop = pt(0, -34);
        break;
    }
    return shape;
}

void DrawWheel(QPainter& p, const QPointF& center, double scale, WheelKind kind, int size) {
    const double radius = (8.5 + (size - 16) * 0.9) * scale;
    const double rimRadius = radius * 0.55;

    p.setPen(QPen(QColor(20, 20, 20), qMax(1.5, 2.0 * scale)));
    p.setBrush(QColor(22, 22, 26));
    p.drawEllipse(center, radius, radius);

    switch (kind) {
    case WheelKind::Alloy: {
        QRadialGradient rim(center, rimRadius);
        rim.setColorAt(0, QColor(220, 225, 235));
        rim.setColorAt(0.7, QColor(150, 158, 170));
        rim.setColorAt(1, QColor(95, 102, 112));
        p.setBrush(rim);
        p.setPen(QPen(QColor(70, 76, 86), 1.2 * scale));
        p.drawEllipse(center, rimRadius, rimRadius);
        p.setPen(QPen(QColor(180, 188, 200), 1.0 * scale));
        for (int i = 0; i < 5; ++i) {
            const double a = i * (2.0 * M_PI / 5.0);
            p.drawLine(center,
                       QPointF(center.x() + qCos(a) * rimRadius * 0.85,
                               center.y() + qSin(a) * rimRadius * 0.85));
        }
        break;
    }
    case WheelKind::Sport: {
        p.setBrush(QColor(35, 38, 44));
        p.setPen(QPen(QColor(210, 55, 55), 1.5 * scale));
        p.drawEllipse(center, rimRadius, rimRadius);
        p.setBrush(QColor(210, 55, 55));
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(center.x(), center.y()), 3.5 * scale, 3.5 * scale);
        break;
    }
    case WheelKind::Stock:
    default:
        p.setBrush(QColor(170, 175, 185));
        p.setPen(QPen(QColor(120, 125, 135), 1.0 * scale));
        p.drawEllipse(center, rimRadius, rimRadius);
        break;
    }
}

void DrawExhaust(QPainter& p, const std::function<QPointF(double, double)>& pt,
                 double scale, ExhaustKind kind) {
    const QPointF base = pt(-58, 10);

    switch (kind) {
    case ExhaustKind::Straight: {
        const double pipeW = 5.5 * scale;
        const double pipeH = 3.5 * scale;
        const QPointF left = QPointF(base.x() + 4 * scale, base.y());
        const QPointF right = QPointF(base.x() + 14 * scale, base.y());
        QLinearGradient chrome(left, right);
        chrome.setColorAt(0, QColor(170, 175, 185));
        chrome.setColorAt(0.5, QColor(245, 248, 255));
        chrome.setColorAt(1, QColor(130, 136, 148));
        p.setBrush(chrome);
        p.setPen(QPen(QColor(80, 86, 96), 1.2 * scale));
        p.drawRoundedRect(QRectF(left.x() - pipeW, left.y() - pipeH * 0.5, pipeW * 2, pipeH), 2, 2);
        p.drawRoundedRect(QRectF(right.x() - pipeW, right.y() - pipeH * 0.5, pipeW * 2, pipeH), 2, 2);

        QLinearGradient smoke(base, pt(-72, -8));
        smoke.setColorAt(0, QColor(180, 185, 195, 90));
        smoke.setColorAt(1, QColor(180, 185, 195, 0));
        p.setBrush(smoke);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(base.x() - 8 * scale, base.y() - 6 * scale), 10 * scale, 6 * scale);
        break;
    }
    case ExhaustKind::Sport: {
        const double pipeR = 3.2 * scale;
        const QPointF left = QPointF(base.x() + 6 * scale, base.y());
        const QPointF right = QPointF(base.x() + 16 * scale, base.y());
        p.setBrush(QColor(190, 195, 205));
        p.setPen(QPen(QColor(70, 74, 82), 1.2 * scale));
        p.drawEllipse(left, pipeR, pipeR);
        p.drawEllipse(right, pipeR, pipeR);
        p.setBrush(QColor(120, 125, 135));
        p.setPen(Qt::NoPen);
        p.drawEllipse(left, pipeR * 0.55, pipeR * 0.55);
        p.drawEllipse(right, pipeR * 0.55, pipeR * 0.55);
        break;
    }
    case ExhaustKind::Quiet:
    default:
        p.setBrush(QColor(55, 58, 64));
        p.setPen(QPen(QColor(35, 38, 42), 1.0 * scale));
        p.drawRoundedRect(QRectF(base.x(), base.y() - 2 * scale, 10 * scale, 4 * scale), 2, 2);
        break;
    }
}

void DrawSideCar(QPainter& p, const QRectF& area, const Car& car) {
    const QColor body = PaintToQColor(car.GetPaint());
    const QColor highlight = PaintToHighlight(car.GetPaint());
    const FrameKind frameKind = FrameFrom(car.GetFrame());
    const WheelKind wheelKind = WheelsFrom(car.GetWheels());
    const ExhaustKind exhaustKind = ExhaustFrom(car.GetExhaust());
    const int wheelSize = car.GetWheels().GetSize();

    const QPointF center(area.center().x(), area.bottom() - 42);
    const double scale = qMin(area.width() / 280.0, area.height() / 120.0);

    auto pt = [&](double x, double y) {
        return QPointF(center.x() + x * scale, center.y() + y * scale);
    };

    double rearX = -55;
    double frontX = 55;
    if (frameKind == FrameKind::Hatchback) {
        rearX = -48;
        frontX = 50;
    } else if (frameKind == FrameKind::Coupe) {
        rearX = -52;
        frontX = 60;
    }

    const QPointF wheelRear = pt(rearX, 18);
    const QPointF wheelFront = pt(frontX, 18);

    DrawWheel(p, wheelRear, scale, wheelKind, wheelSize);
    DrawWheel(p, wheelFront, scale, wheelKind, wheelSize);

    const BodyShape shape = BodyForFrame(frameKind, pt);

    QLinearGradient bodyGrad(pt(-66, 0), pt(72, 0));
    bodyGrad.setColorAt(0, body.darker(125));
    bodyGrad.setColorAt(0.45, body);
    bodyGrad.setColorAt(1, highlight);
    p.setBrush(bodyGrad);
    p.setPen(QPen(body.darker(160), 2));
    p.drawPolygon(shape.chassis);

    QColor glassColor(120, 190, 230, 220);
    if (frameKind == FrameKind::Coupe) {
        glassColor = QColor(90, 150, 210, 215);
    }
    p.setBrush(glassColor);
    p.setPen(QPen(QColor(60, 90, 120), 1.5));
    p.drawPolygon(shape.cabin);

    if (shape.hatchLine) {
        p.setPen(QPen(QColor(40, 48, 58), 1.5));
        p.drawLine(shape.rearWindowTop, pt(52, -4));
    }

    if (shape.coupeRoof) {
        p.setPen(QPen(body.darker(140), 1.5));
        p.drawLine(pt(14, -30), pt(-10, -24));
    }

    p.setBrush(QColor(255, 245, 180));
    p.setPen(Qt::NoPen);
    p.drawEllipse(shape.headlight, 5 * scale, 4 * scale);

    p.setPen(QPen(QColor(50, 50, 50), 2));
    p.drawLine(pt(rearX - 8, 4), pt(frontX + 8, 4));

    DrawExhaust(p, pt, scale, exhaustKind);
}

} // namespace

CarPreviewWidget::CarPreviewWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumSize(300, 200);
}

void CarPreviewWidget::SetCar(const Car& value) {
    car = value;
    hasCar = true;
    update();
}

void CarPreviewWidget::ClearPreview() {
    hasCar = false;
    update();
}

void CarPreviewWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QLinearGradient floor(0, height() * 0.55, 0, height());
    floor.setColorAt(0, QColor(28, 34, 44));
    floor.setColorAt(1, QColor(18, 22, 30));
    p.fillRect(rect(), floor);

    QLinearGradient wall(0, 0, 0, height() * 0.55);
    wall.setColorAt(0, QColor(48, 58, 76));
    wall.setColorAt(1, QColor(30, 38, 52));
    p.fillRect(QRect(0, 0, width(), static_cast<int>(height() * 0.55)), wall);

    p.setPen(QPen(QColor(255, 255, 255, 25), 1));
    for (int x = 20; x < width(); x += 36) {
        p.drawLine(x, 20, x, static_cast<int>(height() * 0.5));
    }

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 255, 255, 18));
    p.drawEllipse(QRectF(width() * 0.15, height() * 0.62, width() * 0.7, 28));

    const QRectF carArea(16, height() * 0.28, width() - 32, height() * 0.58);

    if (!hasCar) {
        p.setPen(QColor(140, 150, 165));
        p.setFont(QFont("Segoe UI", 11));
        p.drawText(rect(), Qt::AlignCenter, QString::fromUtf8("Выберите автомобиль\nили добавьте в гараж"));
        return;
    }

    DrawSideCar(p, carArea, car);

    p.setPen(QColor(230, 236, 245));
    p.setFont(QFont("Segoe UI", 10, QFont::Bold));
    p.drawText(14, 22, QString::fromStdString(car.ResultText()));
}
