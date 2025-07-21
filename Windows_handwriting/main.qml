import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import Qt5Compat.GraphicalEffects

ApplicationWindow {
    id: mainWindow
    visible: true
    width: 1024
    height: 768
    title: qsTr("Windows手写识别 - QML容器")

    onActiveFocusItemChanged: {
        dlgMain.setLastFocusTextEdit(activeFocusItem)
    }
    
    // 背景
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#f5f5f5" }
            GradientStop { position: 1.0; color: "#e8e8e8" }
        }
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
        height: 200
        anchors.top: titleBar.bottom
        anchors.topMargin: 20
        color: "transparent"
        
        Column {
            anchors.centerIn: parent
            spacing: 20
            
            // 自定义样式的输入框1
            Rectangle {
                id: inputBox1
                width: 300
                height: 60
                radius: 30
                color: "white"
                border.color: testInput1.activeFocus ? "#2196F3" : "#e0e0e0"
                border.width: testInput1.activeFocus ? 2 : 1
                
                layer.enabled: true
                layer.effect: DropShadow {
                    horizontalOffset: 0
                    verticalOffset: 2
                    radius: testInput1.activeFocus ? 8 : 4
                    samples: 16
                    color: testInput1.activeFocus ? "#402196F3" : "#20000000"
                    Behavior on radius { NumberAnimation { duration: 200 } }
                }
                
                Behavior on border.color {
                    ColorAnimation { duration: 200 }
                }
                
                TextField {
                    id: testInput1
                    anchors.fill: parent
                    anchors.leftMargin: 20
                    anchors.rightMargin: 20
                    anchors.topMargin: 10
                    anchors.bottomMargin: 10
                    placeholderText: "请输入文本..."
                    font.pixelSize: 18
                    font.family: "Microsoft YaHei"
                    color: "#333333"
                    verticalAlignment: TextInput.AlignVCenter
                    selectByMouse: true
                    
                    background: Rectangle {
                        color: "transparent"
                    }
                    
                    placeholderTextColor: "#999999"
                }
            }
            
            // 自定义样式的输入框2
            Rectangle {
                id: inputBox2
                width: 300
                height: 60
                radius: 30
                color: "white"
                border.color: testInput2.activeFocus ? "#2196F3" : "#e0e0e0"
                border.width: testInput2.activeFocus ? 2 : 1
                
                layer.enabled: true
                layer.effect: DropShadow {
                    horizontalOffset: 0
                    verticalOffset: 2
                    radius: testInput2.activeFocus ? 8 : 4
                    samples: 16
                    color: testInput2.activeFocus ? "#402196F3" : "#20000000"
                    Behavior on radius { NumberAnimation { duration: 200 } }
                }
                
                Behavior on border.color {
                    ColorAnimation { duration: 200 }
                }
                
                TextField {
                    id: testInput2
                    anchors.fill: parent
                    anchors.leftMargin: 20
                    anchors.rightMargin: 20
                    anchors.topMargin: 10
                    anchors.bottomMargin: 10
                    placeholderText: "输入更多内容..."
                    font.pixelSize: 18
                    font.family: "Microsoft YaHei"
                    color: "#333333"
                    verticalAlignment: TextInput.AlignVCenter
                    selectByMouse: true
                    
                    background: Rectangle {
                        color: "transparent"
                    }
                    
                    placeholderTextColor: "#999999"
                }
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
    
    // 浮动按钮
    Rectangle {
        id: floatingButton
        width: 60
        height: 60
        radius: 30
        // color: "#2196F3"
        anchors.right: parent.right
        anchors.bottom: statusBar.top
        anchors.rightMargin: 20
        anchors.bottomMargin: 20
        z: 1000  // 确保始终在最上层
        
        layer.enabled: true
        layer.effect: DropShadow {
            horizontalOffset: 0
            verticalOffset: 3
            radius: 10
            samples: 16
            color: "#40000000"
        }
        
        // 悬停效果
        property bool hovered: false
        color: hovered || floatingButtonMouseArea.pressed ? "#1976D2" : "#2196F3"
        
        Behavior on color {
            ColorAnimation { duration: 200 }
        }
        
        // 向上箭头
        Text {
            anchors.centerIn: parent
            text: "↑"
            color: "white"
            font.pixelSize: 28
            font.bold: true
        }
        
        MouseArea {
            id: floatingButtonMouseArea
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            
            onEntered: parent.hovered = true
            onExited: parent.hovered = false
            
            onClicked: {
                // 切换手写键盘显示状态
                dlgMain.toggleVisibility()
            }
        }
        
        // 点击动画
        scale: floatingButtonMouseArea.pressed ? 0.9 : 1.0
        Behavior on scale {
            NumberAnimation { duration: 100 }
        }
    }
}