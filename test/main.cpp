#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>
#include "TestBackend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    TestBackend backend;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("testBackend"), &backend);

    const QUrl url(QStringLiteral("qrc:/TestQtApp/Main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection
    );

    qInfo() << "[TestQtApp] Starting Qt" << QT_VERSION_STR
            << "on" << QSysInfo::currentCpuArchitecture();

    engine.load(url);
    return app.exec();
}



