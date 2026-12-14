#pragma once

#include <QObject>
#include <QTimer>
#include <array>
#include <cstdint>
#include "PigpioCompat.h"
#include "AppConfig.h"

class LedController : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool leftSignal READ leftSignal NOTIFY stateChanged)
    Q_PROPERTY(bool rightSignal READ rightSignal NOTIFY stateChanged)
    Q_PROPERTY(bool hazardActive READ hazardActive NOTIFY stateChanged)
    Q_PROPERTY(bool headLight READ headLight NOTIFY stateChanged)
    Q_PROPERTY(bool introActive READ introActive NOTIFY stateChanged)

public:
    struct Rgb {
        uint8_t r = 0;
        uint8_t g = 0;
        uint8_t b = 0;
    };

    explicit LedController(int piHandle, QObject* parent = nullptr);
    ~LedController() override;

    bool leftSignal() const { return m_leftSignal; }
    bool rightSignal() const { return m_rightSignal; }
    bool hazardActive() const { return m_leftSignal && m_rightSignal; }
    bool headLight() const { return m_headLight; }
    bool introActive() const { return m_introActive; }

public slots:
    Q_INVOKABLE void setLeftSignal(bool enabled);
    Q_INVOKABLE void setRightSignal(bool enabled);
    Q_INVOKABLE void setHazard(bool enabled);
    Q_INVOKABLE void setHeadLight(bool enabled);
    Q_INVOKABLE void setIntroActive(bool active);
    Q_INVOKABLE void toggleLeftSignal();
    Q_INVOKABLE void toggleRightSignal();
    Q_INVOKABLE void toggleHazard();
    Q_INVOKABLE void toggleHeadLight();
    Q_INVOKABLE void allOff();

signals:
    void stateChanged();

private slots:
    void onSignalStep();
    void onIntroFrame();

private:
    void init();
    void updateOutputs();
    void renderNormalFrame();
    void renderIntroFrame();
    void clearPixels();
    void showPixels();
    bool hazardEnabled() const { return m_leftSignal && m_rightSignal; }

    int pi;
    int m_spiHandle = -1;
    bool m_leftSignal = false;
    bool m_rightSignal = false;
    bool m_headLight = false;
    bool m_introActive = false;
    int m_signalStep = 0;
    int m_introStep = 0;
    QTimer m_signalTimer;
    QTimer m_introTimer;
    std::array<Rgb, WS2812_LED_COUNT> m_pixels {};
};
