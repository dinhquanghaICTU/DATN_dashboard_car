import QtQuick
import QtQuick.Controls

Window {
    id: root
    width: 800
    height: 480
    visible: true
    color: "#0D1117"
    title: "Qt6 Core & Quick/QML Verification"

    property int frameCount: 0
    property int currentFps: 0

    Timer {
        interval: 1000
        running: true
        repeat: true
        onTriggered: {
            root.currentFps = root.frameCount
            root.frameCount = 0
        }
    }

    FrameAnimation {
        running: true
        onTriggered: root.frameCount++
    }

    Rectangle {
        anchors.fill: parent
        anchors.margins: 20
        radius: 16
        color: "#161B22"
        border.color: "#30363D"
        border.width: 2

        Column {
            anchors.fill: parent
            anchors.margins: 24
            spacing: 16

            Row {
                width: parent.width
                spacing: 16

                Text {
                    text: "QT6 CORE & QUICK/QML TEST"
                    color: "#58A6FF"
                    font.pixelSize: 24
                    font.bold: true
                }

                Item { width: 120; height: 1 }

                Rectangle {
                    width: 110
                    height: 34
                    radius: 8
                    color: "#238636"
                    Text {
                        anchors.centerIn: parent
                        text: root.currentFps + " FPS"
                        color: "white"
                        font.pixelSize: 16
                        font.bold: true
                    }
                }
            }

            Rectangle {
                width: parent.width
                height: 1
                color: "#30363D"
            }

            Row {
                width: parent.width
                height: 240
                spacing: 24

                // Ben trai: Thong tin he thong + QThread tu C++
                Rectangle {
                    width: 430
                    height: parent.height
                    radius: 12
                    color: "#0D1117"
                    border.color: "#30363D"

                    Column {
                        anchors.fill: parent
                        anchors.margins: 18
                        spacing: 12

                        Text {
                            text: "Qt Version:  " + testBackend.qtVersion
                            color: "#E6EDF3"
                            font.pixelSize: 18
                        }
                        Text {
                            text: "CPU Arch:    " + testBackend.cpuArch
                            color: "#7EE787"
                            font.pixelSize: 18
                            font.bold: true
                        }
                        Text {
                            text: "OS:          " + testBackend.osName
                            color: "#C9D1D9"
                            font.pixelSize: 15
                            elide: Text.ElideRight
                            width: parent.width
                        }
                        Text {
                            text: "QThread Tick: " + testBackend.tickCount
                            color: "#FFA657"
                            font.pixelSize: 18
                            font.bold: true
                        }
                        Text {
                            text: "Sim Speed:    " + testBackend.simSpeed.toFixed(0) + " km/h"
                            color: "#79C0FF"
                            font.pixelSize: 18
                        }
                        Text {
                            text: "QML -> C++ Clicks: " + testBackend.buttonClicks
                            color: "#D2A8FF"
                            font.pixelSize: 18
                        }
                    }
                }

                // Ben phai: Do hoa dong kiem tra tang toc GPU (EGLFS)
                Rectangle {
                    width: parent.width - 430 - 24
                    height: parent.height
                    radius: 12
                    color: "#0D1117"
                    border.color: "#30363D"

                    Item {
                        anchors.centerIn: parent
                        width: 170
                        height: 170

                        Rectangle {
                            id: spinner
                            anchors.centerIn: parent
                            width: 150
                            height: 150
                            radius: 75
                            color: "transparent"
                            border.color: "#1F6FEB"
                            border.width: 8

                            Rectangle {
                                width: 22
                                height: 22
                                radius: 11
                                color: "#58A6FF"
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.top
                                anchors.topMargin: -7
                            }

                            RotationAnimator {
                                target: spinner
                                from: 0
                                to: 360
                                duration: 2000
                                loops: Animation.Infinite
                                running: true
                            }
                        }

                        Column {
                            anchors.centerIn: parent
                            spacing: 2
                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: testBackend.simSpeed.toFixed(0)
                                color: "white"
                                font.pixelSize: 38
                                font.bold: true
                            }
                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: "km/h"
                                color: "#8B949E"
                                font.pixelSize: 14
                            }
                        }
                    }
                }
            }

            Row {
                spacing: 16
                anchors.horizontalCenter: parent.horizontalCenter

                Button {
                    text: "Test C++ <-> QML"
                    width: 220
                    height: 46
                    font.pixelSize: 16
                    onClicked: testBackend.onQmlButtonClicked()
                }

                Button {
                    text: "Thoat (Exit)"
                    width: 160
                    height: 46
                    font.pixelSize: 16
                    onClicked: Qt.quit()
                }
            }
        }
    }
}
