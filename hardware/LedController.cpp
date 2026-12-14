#include "LedController.h"
#include <QDebug>
#include <vector>

namespace {
constexpr LedController::Rgb COLOR_OFF      {0,   0,   0};
constexpr LedController::Rgb COLOR_AMBER    {255, 70,  0};
constexpr LedController::Rgb COLOR_WHITE    {200, 220, 255};
constexpr LedController::Rgb COLOR_TAIL_RED {180, 0,   0};
constexpr LedController::Rgb COLOR_CYAN     {0,   200, 220};

LedController::Rgb scaleColor(LedController::Rgb c, float factor)
{
    return {
        static_cast<uint8_t>(c.r * factor),
        static_cast<uint8_t>(c.g * factor),
        static_cast<uint8_t>(c.b * factor)
    };
}

void appendEncodedByte(std::vector<char>& buf, uint8_t byte)
{
    for (int bit = 7; bit >= 1; bit -= 2) {
        const uint8_t hi = (byte & (1U << bit))       ? 0xE0U : 0x80U;
        const uint8_t lo = (byte & (1U << (bit - 1))) ? 0x0EU : 0x08U;
        buf.push_back(static_cast<char>(hi | lo));
    }
}
} // namespace

LedController::LedController(int piHandle, QObject* parent)
    : QObject(parent), pi(piHandle)
{
    init();

    connect(&m_signalTimer, &QTimer::timeout, this, &LedController::onSignalStep);
    m_signalTimer.setInterval(WS2812_SIGNAL_STEP_MS);

    connect(&m_introTimer, &QTimer::timeout, this, &LedController::onIntroFrame);
    m_introTimer.setInterval(WS2812_INTRO_FRAME_MS);
}

LedController::~LedController()
{
    allOff();
    if (m_spiHandle >= 0) {
        spi_close(pi, static_cast<unsigned>(m_spiHandle));
        m_spiHandle = -1;
    }
}

void LedController::init()
{
    m_spiHandle = spi_open(pi, WS2812_SPI_CHANNEL, WS2812_SPI_BAUD, 0);
    if (m_spiHandle < 0) {
        qWarning() << "[LedController] Failed to open SPI for WS2812B, code:" << m_spiHandle;
    } else {
        qDebug() << "[LedController] WS2812B SPI initialized (channel"
                 << WS2812_SPI_CHANNEL << "baud" << WS2812_SPI_BAUD
                 << "leds" << WS2812_LED_COUNT << ")";
    }

    clearPixels();
    showPixels();
}

void LedController::setLeftSignal(bool enabled)
{
    if (m_leftSignal == enabled && !m_rightSignal) return;
    m_leftSignal = enabled;
    if (enabled) m_rightSignal = false;
    m_signalStep = 0;
    updateOutputs();
    emit stateChanged();
}

void LedController::setRightSignal(bool enabled)
{
    if (m_rightSignal == enabled && !m_leftSignal) return;
    m_rightSignal = enabled;
    if (enabled) m_leftSignal = false;
    m_signalStep = 0;
    updateOutputs();
    emit stateChanged();
}

void LedController::setHazard(bool enabled)
{
    if (m_leftSignal == enabled && m_rightSignal == enabled) return;
    m_leftSignal = enabled;
    m_rightSignal = enabled;
    m_signalStep = 0;
    updateOutputs();
    emit stateChanged();
}

void LedController::setHeadLight(bool enabled)
{
    if (m_headLight == enabled) return;
    m_headLight = enabled;
    updateOutputs();
    emit stateChanged();
}

void LedController::setIntroActive(bool active)
{
    if (m_introActive == active) return;
    m_introActive = active;
    m_introStep = 0;
    qDebug() << "[LedController] Intro animation:" << (active ? "START" : "STOP");
    updateOutputs();
    emit stateChanged();
}

void LedController::toggleLeftSignal()
{
    setLeftSignal(!m_leftSignal || m_rightSignal);
}

void LedController::toggleRightSignal()
{
    setRightSignal(!m_rightSignal || m_leftSignal);
}

void LedController::toggleHazard()
{
    setHazard(!hazardEnabled());
}

void LedController::toggleHeadLight()
{
    setHeadLight(!m_headLight);
}

void LedController::allOff()
{
    m_introActive = false;
    m_leftSignal = false;
    m_rightSignal = false;
    m_headLight = false;
    m_signalStep = 0;
    m_introStep = 0;
    m_introTimer.stop();
    m_signalTimer.stop();
    clearPixels();
    showPixels();
    emit stateChanged();
}

void LedController::onSignalStep()
{
    m_signalStep = (m_signalStep + 1) % 2;
    if (!m_introActive) {
        renderNormalFrame();
    }
}

void LedController::onIntroFrame()
{
    if (!m_introActive) return;
    renderIntroFrame();
    m_introStep = (m_introStep + 1) % 16;
}

void LedController::updateOutputs()
{
    if (m_introActive) {
        m_signalTimer.stop();
        if (!m_introTimer.isActive()) {
            m_introStep = 0;
            renderIntroFrame();
            m_introStep = 1;
            m_introTimer.start();
        }
        return;
    }

    m_introTimer.stop();

    const bool blinking = m_leftSignal || m_rightSignal;
    if (blinking && !m_signalTimer.isActive()) {
        m_signalTimer.start();
    } else if (!blinking && m_signalTimer.isActive()) {
        m_signalTimer.stop();
        m_signalStep = 0;
    }

    renderNormalFrame();
}

void LedController::renderNormalFrame()
{
    clearPixels();

    // Base headlight (front white) / taillight (rear red) state
    if (m_headLight) {
        m_pixels[LED_FR] = COLOR_WHITE;
        m_pixels[LED_FL] = COLOR_WHITE;
        m_pixels[LED_RR] = COLOR_TAIL_RED;
        m_pixels[LED_RL] = COLOR_TAIL_RED;
    }

    // Turn signals / hazard (1 LED per corner): step 0 = Amber ON, step 1 = OFF
    const Rgb signalColor = (m_signalStep == 0) ? COLOR_AMBER : COLOR_OFF;

    if (m_rightSignal) {
        m_pixels[LED_FR] = signalColor;
        m_pixels[LED_RR] = signalColor;
    }

    if (m_leftSignal) {
        m_pixels[LED_FL] = signalColor;
        m_pixels[LED_RL] = signalColor;
    }

    showPixels();
}

void LedController::renderIntroFrame()
{
    clearPixels();

    if (m_introStep < WS2812_LED_COUNT) {
        // Phase 1 (0..3): Amber comet chase around the car (LED 1 -> 4)
        const int head = m_introStep;
        m_pixels[head] = COLOR_AMBER;
        if (head >= 1) m_pixels[head - 1] = scaleColor(COLOR_AMBER, 0.30f);
    } else if (m_introStep < WS2812_LED_COUNT * 2) {
        // Phase 2 (4..7): Reverse cyan comet sweep (LED 4 -> 1)
        const int head = (WS2812_LED_COUNT * 2 - 1) - m_introStep;
        m_pixels[head] = COLOR_CYAN;
        if (head + 1 < WS2812_LED_COUNT) m_pixels[head + 1] = scaleColor(COLOR_CYAN, 0.30f);
    } else {
        // Phase 3 (8..15): Symmetrical welcome flash on all 4 corners
        const int sub = m_introStep - WS2812_LED_COUNT * 2;
        if (sub == 0 || sub == 1) {
            for (int i = 0; i < WS2812_LED_COUNT; ++i) {
                m_pixels[i] = COLOR_AMBER;
            }
        } else if (sub == 3 || sub == 4) {
            // Welcome DRL: Front White + Rear Red
            m_pixels[LED_FR] = COLOR_WHITE;
            m_pixels[LED_FL] = COLOR_WHITE;
            m_pixels[LED_RR] = COLOR_TAIL_RED;
            m_pixels[LED_RL] = COLOR_TAIL_RED;
        }
        // sub == 2, 5, 6, 7: brief pause OFF
    }

    showPixels();
}

void LedController::clearPixels()
{
    m_pixels.fill(COLOR_OFF);
}

void LedController::showPixels()
{
    if (m_spiHandle < 0) return;

    // 80-byte zero prefix + 12 bytes/LED (GRB, 4 SPI bits per WS2812B bit) + 80-byte zero reset
    constexpr std::size_t RESET_BYTES = 80;
    std::vector<char> buf;
    buf.reserve(RESET_BYTES * 2 + WS2812_LED_COUNT * 12);

    buf.insert(buf.end(), RESET_BYTES, 0);
    for (const Rgb& c : m_pixels) {
        appendEncodedByte(buf, c.g);
        appendEncodedByte(buf, c.r);
        appendEncodedByte(buf, c.b);
    }
    buf.insert(buf.end(), RESET_BYTES, 0);

    spi_write(pi, static_cast<unsigned>(m_spiHandle),
              buf.data(), static_cast<unsigned>(buf.size()));
}
