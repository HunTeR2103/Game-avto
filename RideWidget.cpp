// RideWidget.cpp - 2D-заезд: автомобиль едет по холмистой трассе.
//
// Физика заезда зависит от собранного Car [Конструирование]:
// скорость, разгон и устойчивость вычисляются из деталей автомобиля.
#include "RideWidget.h"

#include <QFont>
#include <QKeyEvent>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>
#include <QTimer>
#include <QtMath>

#include <algorithm>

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

void DrawCloud(QPainter& p, const QPointF& center, double scale) {
    p.save();
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 255, 255, 170));
    p.drawEllipse(center, 34 * scale, 18 * scale);
    p.drawEllipse(center + QPointF(-22 * scale, 6 * scale), 24 * scale, 16 * scale);
    p.drawEllipse(center + QPointF(24 * scale, 8 * scale), 26 * scale, 14 * scale);
    p.restore();
}

void DrawCar(QPainter& p, const QPointF& rear, const QPointF& front, double angle, const QColor& body, const QColor& highlight) {
    const double cosA = qCos(angle);
    const double sinA = qSin(angle);
    const QPointF bodyCenter((rear.x() + front.x()) * 0.5, (rear.y() + front.y()) * 0.5);

    auto rot = [&](double lx, double ly) {
        return QPointF(bodyCenter.x() + lx * cosA - ly * sinA, bodyCenter.y() + lx * sinA + ly * cosA);
    };

    const QPointF wheelRear = rear;
    const QPointF wheelFront = front;

    p.setPen(QPen(QColor(20, 20, 20), 2));
    p.setBrush(QColor(25, 25, 28));
    p.drawEllipse(wheelRear, 13, 13);
    p.drawEllipse(wheelFront, 13, 13);
    p.setBrush(QColor(170, 175, 185));
    p.drawEllipse(wheelRear, 7, 7);
    p.drawEllipse(wheelFront, 7, 7);

    QPolygonF chassis;
    chassis << rot(-28, 4) << rot(30, 4) << rot(34, -10) << rot(20, -22) << rot(-18, -22) << rot(-30, -10);
    QLinearGradient bodyGrad(rot(-30, 0), rot(34, 0));
    bodyGrad.setColorAt(0, body.darker(125));
    bodyGrad.setColorAt(0.45, body);
    bodyGrad.setColorAt(1, highlight);
    p.setBrush(bodyGrad);
    p.setPen(QPen(body.darker(160), 2));
    p.drawPolygon(chassis);

    QPolygonF cabin;
    cabin << rot(4, -10) << rot(24, -10) << rot(18, -22) << rot(0, -22);
    p.setBrush(QColor(120, 190, 230, 210));
    p.setPen(QPen(QColor(60, 90, 120), 1.5));
    p.drawPolygon(cabin);

    p.setBrush(QColor(255, 245, 180));
    p.setPen(Qt::NoPen);
    p.drawEllipse(rot(32, -8), 4, 3);

    p.setPen(QPen(QColor(40, 40, 40), 2));
    p.drawLine(rot(-32, 0), rot(36, 0));
}

void DrawHudPanel(QPainter& p, const QRectF& rect) {
    p.save();
    p.setPen(QPen(QColor(255, 255, 255, 40), 1));
    p.setBrush(QColor(10, 14, 24, 185));
    p.drawRoundedRect(rect, 12, 12);
    p.restore();
}

} // namespace

RideWidget::RideWidget(QWidget* parent) : QWidget(parent) {
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(820, 420);
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &RideWidget::Tick);
}

void RideWidget::SetCar(const Car& value) {
    car = value;
    maxSpeed = car.MaxRideSpeed();
    acceleration = car.Acceleration();
    maxLeanAngle = 0.55 + car.Stability() * 0.35;
}

void RideWidget::StartRide() {
    ResetRide();
    riding = true;
    timer->start(16);
    setFocus();
}

void RideWidget::StopRide() {
    riding = false;
    timer->stop();
}

void RideWidget::ResetRide() {
    x = 80.0;
    vx = 0.0;
    angle = 0.0;
    distance = 0.0;
    cameraX = 0.0;
    crashed = false;
    gas = brake = leanLeft = leanRight = false;
}

double RideWidget::TerrainHeight(double worldX) const {
    return height() * 0.74
        - 42.0 * qSin(worldX * 0.012)
        - 24.0 * qSin(worldX * 0.028 + 1.2)
        - 14.0 * qSin(worldX * 0.005);
}

double RideWidget::TerrainSlope(double worldX) const {
    const double eps = 2.0;
    return qAtan2(TerrainHeight(worldX + eps) - TerrainHeight(worldX - eps), eps * 2.0);
}

void RideWidget::UpdatePhysics(double dt) {
    if (crashed) {
        vx *= 0.96;
        x += vx * dt;
        angle += (0.0 - angle) * 2.0 * dt;
        return;
    }

    if (gas) vx += acceleration * dt;
    if (brake) vx -= acceleration * 1.4 * dt;
    if (leanLeft) angle -= 2.2 * dt;
    if (leanRight) angle += 2.2 * dt;

    const double slope = TerrainSlope(x);
    angle += (slope - angle) * 3.5 * dt;

    vx -= vx * 0.12 * dt;
    vx = std::clamp(vx, -maxSpeed * 0.35, maxSpeed);

    const double prevX = x;
    x += vx * dt;
    distance = std::max(distance, x - 80.0);

    if (qAbs(angle) > maxLeanAngle || qAbs(angle - slope) > maxLeanAngle + 0.35) {
        crashed = true;
        vx *= 0.35;
    }

    if (x < prevX && x < 40.0) {
        x = prevX;
        vx = 0.0;
    }
}

void RideWidget::Tick() {
    if (!riding) {
        return;
    }
    UpdatePhysics(0.016);
    cameraX = x - width() * 0.28;
    update();
}

void RideWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QLinearGradient sky(0, 0, 0, height());
    sky.setColorAt(0, QColor(35, 58, 110));
    sky.setColorAt(0.55, QColor(92, 145, 210));
    sky.setColorAt(1, QColor(255, 196, 140));
    p.fillRect(rect(), sky);

    QRadialGradient sun(width() * 0.78, height() * 0.18, 70);
    sun.setColorAt(0, QColor(255, 245, 190));
    sun.setColorAt(0.6, QColor(255, 210, 90, 180));
    sun.setColorAt(1, QColor(255, 210, 90, 0));
    p.setBrush(sun);
    p.setPen(Qt::NoPen);
    p.drawEllipse(QPointF(width() * 0.78, height() * 0.18), 48, 48);

    DrawCloud(p, QPointF(120 - cameraX * 0.05, 70), 1.0);
    DrawCloud(p, QPointF(360 - cameraX * 0.03, 48), 0.8);
    DrawCloud(p, QPointF(620 - cameraX * 0.04, 90), 1.1);

    QPolygonF grass;
    grass << QPointF(0, height());
    for (int sx = 0; sx <= width(); sx += 6) {
        grass << QPointF(sx, TerrainHeight(cameraX + sx));
    }
    grass << QPointF(width(), height());

    QLinearGradient grassGrad(0, height() * 0.5, 0, height());
    grassGrad.setColorAt(0, QColor(72, 140, 62));
    grassGrad.setColorAt(1, QColor(38, 82, 38));
    p.setBrush(grassGrad);
    p.setPen(Qt::NoPen);
    p.drawPolygon(grass);

    QPainterPath road;
    road.moveTo(0, TerrainHeight(cameraX));
    for (int sx = 1; sx <= width(); sx += 4) {
        road.lineTo(sx, TerrainHeight(cameraX + sx) - 2);
    }
    p.setPen(QPen(QColor(55, 58, 64), 18, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawPath(road);

    p.setPen(QPen(QColor(220, 190, 60), 2, Qt::DashLine));
    for (int sx = 0; sx < width(); sx += 40) {
        const double wx = cameraX + sx;
        const QPointF a(sx, TerrainHeight(wx) - 2);
        const QPointF b(sx + 18, TerrainHeight(wx + 18) - 2);
        p.drawLine(a, b);
    }

    const double y = TerrainHeight(x);
    const double screenX = x - cameraX;
    const double wheelBase = 54.0;
    const double cosA = qCos(angle);
    const double sinA = qSin(angle);
    const QPointF rear(screenX - wheelBase * 0.5 * cosA, y - wheelBase * 0.5 * sinA);
    const QPointF front(screenX + wheelBase * 0.5 * cosA, y + wheelBase * 0.5 * sinA);

    const QColor bodyColor = PaintToQColor(car.GetPaint());
    DrawCar(p, rear, front, angle, bodyColor, PaintToHighlight(car.GetPaint()));

    if (!crashed && qAbs(vx) > 25.0) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(180, 150, 90, 90));
        for (int i = 0; i < 5; ++i) {
            p.drawEllipse(rear + QPointF(-18 - i * 7, 4 + i * 2), 4, 2);
        }
    }

    DrawHudPanel(p, QRectF(12, 12, 250, 118));

    p.setPen(QColor(230, 235, 245));
    p.setFont(QFont("Segoe UI", 10, QFont::Bold));
    p.drawText(24, 36, QString::fromUtf8("Дистанция: %1 м").arg(static_cast<int>(distance)));

    const int speed = static_cast<int>(qAbs(vx));
    p.drawText(24, 58, QString::fromUtf8("Скорость: %1 км/ч").arg(speed));

    const double speedRatio = maxSpeed > 0 ? qMin(1.0, qAbs(vx) / maxSpeed) : 0.0;
    QRectF barBg(24, 68, 200, 10);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 255, 255, 35));
    p.drawRoundedRect(barBg, 5, 5);
    QRectF barFill = barBg;
    barFill.setWidth(barBg.width() * speedRatio);
    QLinearGradient barGrad(barFill.topLeft(), barFill.topRight());
    barGrad.setColorAt(0, QColor(80, 180, 255));
    barGrad.setColorAt(1, QColor(255, 120, 60));
    p.setBrush(barGrad);
    p.drawRoundedRect(barFill, 5, 5);

    p.setPen(QColor(255, 220, 120));
    p.drawText(24, 104, QString::fromStdString(car.ResultText()));

    DrawHudPanel(p, QRectF(12, height() - 44, width() - 24, 32));
    p.setPen(QColor(210, 218, 230));
    p.setFont(QFont("Segoe UI", 9));
    if (crashed) {
        p.setPen(QColor(255, 110, 110));
        p.drawText(24, height() - 22, QString::fromUtf8("Переворот! Enter — заново"));
    } else {
        p.drawText(24, height() - 22, QString::fromUtf8("→ газ   ← тормоз   ↑↓ баланс"));
    }
}

void RideWidget::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Right:
    case Qt::Key_D:
        gas = true;
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        brake = true;
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        leanLeft = true;
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        leanRight = true;
        break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
        if (crashed) {
            ResetRide();
        }
        break;
    default:
        QWidget::keyPressEvent(event);
        return;
    }
    event->accept();
}

void RideWidget::keyReleaseEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Right:
    case Qt::Key_D:
        gas = false;
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        brake = false;
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        leanLeft = false;
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        leanRight = false;
        break;
    default:
        QWidget::keyReleaseEvent(event);
        return;
    }
    event->accept();
}
