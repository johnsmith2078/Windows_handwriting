import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    id: mainWindow
    visible: true
    width: 1024
    height: 768
    title: qsTr("Windows手写识别 - QML容器")

    onActiveFocusItemChanged: {
        dlgMain.setLastFocusTextEdit(activeFocusItem)
        console.log("activeFocusItem changed:", activeFocusItem)
    }
    
    // 背景
    Rectangle {
        anchors.fill: parent
        color: "#f0f0f0"
    }
    
    // 标题栏
    Rectangle {
        id: titleBar
        width: parent.width
        height: 40
        color: "#2196F3"
        
        Text {
            anchors.centerIn: parent
            text: "手写识别应用 (嵌入式Widget)"
            color: "white"
            font.pixelSize: 18
            font.bold: true
        }
    }
    
    // 测试输入区域
    Rectangle {
        id: inputArea
        width: parent.width
        height: 80
        anchors.top: titleBar.bottom
        anchors.topMargin: 10
        color: "transparent"
        
        Row {
            anchors.centerIn: parent
            spacing: 20
            
            TextField {
                id: testInput1
                width: 200
                height: 40
                placeholderText: "测试输入框 1"
                font.pixelSize: 14
            }
            
            TextField {
                id: testInput2
                width: 200
                height: 40
                placeholderText: "测试输入框 2"
                font.pixelSize: 14
            }
        }
    }
    
    // 状态栏
    Rectangle {
        id: statusBar
        width: parent.width
        height: 30
        anchors.bottom: parent.bottom
        color: "#e0e0e0"
        
        Text {
            anchors.left: parent.left
            anchors.leftMargin: 10
            anchors.verticalCenter: parent.verticalCenter
            text: "就绪"
            color: "#666"
            font.pixelSize: 14
        }
    }
}