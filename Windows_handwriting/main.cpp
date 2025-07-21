#include "DlgMain.h"
#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QWindow>
#include <QDebug>
#include <QTimer>

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    
    QApplication app(argc, argv);
    
    QQmlApplicationEngine engine;
    
    // 创建DlgMain对话框
    DlgMain *dlgMain = new DlgMain();
    
    // 注册dlgMain到QML上下文作为单例 - 必须在加载QML之前
    engine.rootContext()->setContextProperty("dlgMain", dlgMain);
    
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;
        
    // 获取QML窗口
    QObject *qmlObj = engine.rootObjects().first();
    QWindow *qmlWindow = qobject_cast<QWindow *>(qmlObj);
    qmlWindow->setTitle("Windows手写识别");
    WId parent_HWND = qmlWindow->winId();
    
    // 设置DlgMain的父窗口为QML窗口
    dlgMain->setProperty("_q_embedded_native_parent_handle", QVariant(parent_HWND));
    dlgMain->winId(); // 创建句柄
    dlgMain->windowHandle()->setParent(qmlWindow);
    
    // 设置无边框窗口样式
    dlgMain->setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    
    // 定义位置和大小更新函数
    auto updateDialogGeometry = [qmlWindow, dlgMain]() {
        int windowWidth = qmlWindow->width();
        int windowHeight = qmlWindow->height();
        int dialogHeight = windowHeight / 3; // 1/3 of window height
        int titleBarHeight = 40; // QML title bar height
        int inputAreaHeight = 90; // Input area height (80 + 10 margin)
        int statusBarHeight = 30; // QML status bar height
        int yPosition = windowHeight - dialogHeight - statusBarHeight;
        
        dlgMain->setGeometry(0, yPosition, windowWidth, dialogHeight);
    };
    
    // 初始设置
    updateDialogGeometry();
    
    // 监听窗口大小变化
    QObject::connect(qmlWindow, &QWindow::widthChanged, updateDialogGeometry);
    QObject::connect(qmlWindow, &QWindow::heightChanged, updateDialogGeometry);
    
    // 初始隐藏对话框
    dlgMain->hide();
    
    return app.exec();
}