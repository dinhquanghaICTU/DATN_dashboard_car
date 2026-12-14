#ifndef TESTBACKEND_H
#define TESTBACKEND_H

#include <QObject>
#include <QThread>
#include <QTimer>
#include <QSysInfo>
#include <QString>
#include <atomic>

class WorkerThread : public QThread
{
    Q_OBJECT
public:
    explicit WorkerThread(QObject *parent = nullptr) : QThread(parent) {}

    void stop() { m_running.store(false); }

signals:
    void tickGenerated(int tickCount, double simSpeed);

protected:
    void run() override
    {
        int count = 0;
        while (m_running.load()) {
            ++count;
            double speed = (count * 3) % 121;
            emit tickGenerated(count, speed);
            msleep(200);
        }
    }

private:
    std::atomic<bool> m_running{true};
};

class TestBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString qtVersion READ qtVersion CONSTANT)
    Q_PROPERTY(QString cpuArch READ cpuArch CONSTANT)
    Q_PROPERTY(QString osName READ osName CONSTANT)
    Q_PROPERTY(int tickCount READ tickCount NOTIFY dataChanged)
    Q_PROPERTY(double simSpeed READ simSpeed NOTIFY dataChanged)
    Q_PROPERTY(int buttonClicks READ buttonClicks NOTIFY buttonClicksChanged)

public:
    explicit TestBackend(QObject *parent = nullptr)
        : QObject(parent)
    {
        m_worker = new WorkerThread(this);
        connect(m_worker, &WorkerThread::tickGenerated,
                this, &TestBackend::onTickGenerated,
                Qt::QueuedConnection);
        m_worker->start();
    }

    ~TestBackend() override
    {
        if (m_worker) {
            m_worker->stop();
            m_worker->wait();
        }
    }

    QString qtVersion() const { return QStringLiteral(QT_VERSION_STR); }
    QString cpuArch() const { return QSysInfo::currentCpuArchitecture(); }
    QString osName() const { return QSysInfo::prettyProductName(); }
    int tickCount() const { return m_tickCount; }
    double simSpeed() const { return m_simSpeed; }
    int buttonClicks() const { return m_buttonClicks; }

    Q_INVOKABLE void onQmlButtonClicked()
    {
        ++m_buttonClicks;
        emit buttonClicksChanged();
    }

signals:
    void dataChanged();
    void buttonClicksChanged();

private slots:
    void onTickGenerated(int tickCount, double simSpeed)
    {
        m_tickCount = tickCount;
        m_simSpeed = simSpeed;
        emit dataChanged();
    }

private:
    WorkerThread *m_worker = nullptr;
    int m_tickCount = 0;
    double m_simSpeed = 0.0;
    int m_buttonClicks = 0;
};

#endif // TESTBACKEND_H
