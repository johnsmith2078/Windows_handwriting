#include "DlgMain.h"
#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QWindow>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    
    QApplication app(argc, argv);
    
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;
        
    // 获取QML窗口
    QObject *qmlObj = engine.rootObjects().first();
    QWindow *qmlWindow = qobject_cast<QWindow *>(qmlObj);
    qmlWindow->setTitle("Windows手写识别");
    WId parent_HWND = qmlWindow->winId();
    
    // 创建DlgMain对话框
    DlgMain *dlgMain = new DlgMain();
    
    // 设置DlgMain的父窗口为QML窗口
    dlgMain->setProperty("_q_embedded_native_parent_handle", QVariant(parent_HWND));
    dlgMain->winId(); // 创建句柄
    dlgMain->windowHandle()->setParent(qmlWindow);
    
    // 设置位置和大小
    dlgMain->setGeometry(0, 100, dlgMain->width(), dlgMain->height());
    
    // 显示对话框
    dlgMain->show();
    
    return app.exec();
}