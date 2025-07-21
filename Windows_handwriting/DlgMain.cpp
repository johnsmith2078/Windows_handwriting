#include "DlgMain.h"
#include "ui_DlgMain.h"
#include <QQuickWindow>

DlgMain::DlgMain(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DlgMain)
{
    ui->setupUi(this);

    //
    WId hShow = ui->label->winId();
    inputs.inputInit((HWND)hShow);
    timer = new QTimer(this);
    connect(timer,SIGNAL(timeout()),this,SLOT(SLOT_timeout()));
    timer->setSingleShot(true);//只触发一次
    autoinput = false;
    m_lastFocusTextEdit = nullptr;
    
    // 设置窗口属性，使其不拦截鼠标事件
    setAttribute(Qt::WA_TransparentForMouseEvents, false);
    setAttribute(Qt::WA_NoMousePropagation, false);
    
    // 设置焦点策略
    setFocusPolicy(Qt::NoFocus);
    
    // 设置所有按钮不获取焦点
    ui->Btn_delete->setFocusPolicy(Qt::NoFocus);
    ui->Btn_clear->setFocusPolicy(Qt::NoFocus);
    ui->Btn_enter->setFocusPolicy(Qt::NoFocus);
    ui->Btn_hide->setFocusPolicy(Qt::NoFocus);
    ui->Btn_word1->setFocusPolicy(Qt::NoFocus);
    ui->Btn_word2->setFocusPolicy(Qt::NoFocus);
    ui->Btn_word3->setFocusPolicy(Qt::NoFocus);
    ui->Btn_word4->setFocusPolicy(Qt::NoFocus);
    ui->Btn_word5->setFocusPolicy(Qt::NoFocus);
    ui->Btn_word6->setFocusPolicy(Qt::NoFocus);
    ui->Btn_left->setFocusPolicy(Qt::NoFocus);
    ui->Btn_right->setFocusPolicy(Qt::NoFocus);
}

DlgMain::~DlgMain()
{
    delete ui;
}

void DlgMain::input_word(QString new_word)
{
    if(!m_lastFocusTextEdit)
        return;
        
    if(ui->Btn_word1->text() == "")
        return;

    if(autoinput == true)//如果已经自动输入，则删掉自动输入的，然后输入点击选择的
        on_Btn_delete_clicked();

    QString str = m_lastFocusTextEdit->property("text").toString();
    int pos = m_lastFocusTextEdit->property("cursorPosition").toInt();
    
    QString str_input = str.left(pos);
    str_input = str_input + new_word + str.right(str.length() - pos);

    m_lastFocusTextEdit->setProperty("text", str_input);
    m_lastFocusTextEdit->setProperty("cursorPosition", pos + 1);

    on_Btn_clear_clicked();
}

void DlgMain::mousePressEvent(QMouseEvent *e)
{
    // Check if the mouse press is within the label (handwriting area)
    QPoint labelPos = ui->label->mapFromGlobal(e->globalPos());
    if (ui->label->rect().contains(labelPos))
    {
        // Stop the timer when user starts writing
        timer->stop();
    }
}

void DlgMain::mouseReleaseEvent(QMouseEvent *e)
{
    // Check if the mouse release is within the label (handwriting area)
    QPoint labelPos = ui->label->mapFromGlobal(e->globalPos());
    if (ui->label->rect().contains(labelPos))
    {
        autoinput = false;
        timer->stop(); // Stop any existing timer
        timer->start(500);
        tempRlt.clear();
        inputs.RegDataEx(tempRlt);
//        qDebug() << tempRlt.size();
        ui->Btn_word1->setText(QString::fromUtf8(QByteArray(tempRlt[0].rlt)));
        ui->Btn_word2->setText(QString::fromUtf8(QByteArray(tempRlt[1].rlt)));
        ui->Btn_word3->setText(QString::fromUtf8(QByteArray(tempRlt[2].rlt)));
        ui->Btn_word4->setText(QString::fromUtf8(QByteArray(tempRlt[3].rlt)));
        ui->Btn_word5->setText(QString::fromUtf8(QByteArray(tempRlt[4].rlt)));
        ui->Btn_word6->setText(QString::fromUtf8(QByteArray(tempRlt[5].rlt)));
    }
}

void DlgMain::on_Btn_delete_clicked()
{
    if(!m_lastFocusTextEdit)
        return;
        
    int pos = m_lastFocusTextEdit->property("cursorPosition").toInt();
    if(pos==0)
        return;

    QString str_old = m_lastFocusTextEdit->property("text").toString();
    QString str_new = "";
    if(!str_old.isEmpty())
    {
        str_new = str_old.left(pos-1) + str_old.right(str_old.length() - pos);
        m_lastFocusTextEdit->setProperty("text", str_new);
        m_lastFocusTextEdit->setProperty("cursorPosition", pos-1);
    }
    forceFocusLastTextEdit();
    clearCandidateButtons();
}

void DlgMain::on_Btn_enter_clicked()
{
    if(!m_lastFocusTextEdit)
        return;
        
    QString str = m_lastFocusTextEdit->property("text").toString();
    int pos = m_lastFocusTextEdit->property("cursorPosition").toInt();
    
    QString newText = str.left(pos) + "\n" + str.right(str.length() - pos);
    m_lastFocusTextEdit->setProperty("text", newText);
    m_lastFocusTextEdit->setProperty("cursorPosition", pos + 1);
    
    forceFocusLastTextEdit();
    clearCandidateButtons();
}

void DlgMain::on_Btn_hide_clicked()
{
    clearCandidateButtons();
    // Hide the entire dialog window
    this->hide();
    
    // Restore focus to the last text edit if available
    if (m_lastFocusTextEdit) {
        forceFocusLastTextEdit();
    }
}

void DlgMain::on_Btn_word1_clicked()
{
    input_word(QString::fromUtf8(QByteArray(tempRlt[0].rlt)));
    forceFocusLastTextEdit();
}

void DlgMain::on_Btn_word2_clicked()
{
    input_word(QString::fromUtf8(QByteArray(tempRlt[1].rlt)));
    forceFocusLastTextEdit();
}

void DlgMain::on_Btn_word3_clicked()
{
    input_word(QString::fromUtf8(QByteArray(tempRlt[2].rlt)));
    forceFocusLastTextEdit();
}

void DlgMain::on_Btn_word4_clicked()
{
    input_word(QString::fromUtf8(QByteArray(tempRlt[3].rlt)));
    forceFocusLastTextEdit();
}

void DlgMain::on_Btn_word5_clicked()
{
    input_word(QString::fromUtf8(QByteArray(tempRlt[4].rlt)));
    forceFocusLastTextEdit();
}

void DlgMain::on_Btn_word6_clicked()
{
    input_word(QString::fromUtf8(QByteArray(tempRlt[5].rlt)));
    forceFocusLastTextEdit();
}

void DlgMain::on_Btn_left_clicked()
{
    if(!m_lastFocusTextEdit)
        return;
        
    int pos = m_lastFocusTextEdit->property("cursorPosition").toInt();
    if(pos > 0)
    {
        m_lastFocusTextEdit->setProperty("cursorPosition", pos - 1);
    }
    forceFocusLastTextEdit();
    clearCandidateButtons();
}

void DlgMain::on_Btn_right_clicked()
{
    if(!m_lastFocusTextEdit)
        return;
        
    int pos = m_lastFocusTextEdit->property("cursorPosition").toInt();
    QString str = m_lastFocusTextEdit->property("text").toString();
    
    if(pos < str.length())
    {
        m_lastFocusTextEdit->setProperty("cursorPosition", pos + 1);
    }
    forceFocusLastTextEdit();
    clearCandidateButtons();
}

void DlgMain::on_Btn_clear_clicked()
{
    inputs.clear();// Only 删除笔触
    ui->label->clear();

    ui->Btn_word1->setText("");
    ui->Btn_word2->setText("");
    ui->Btn_word3->setText("");
    ui->Btn_word4->setText("");
    ui->Btn_word5->setText("");
    ui->Btn_word6->setText("");

    tempRlt.clear();
    forceFocusLastTextEdit();
}

void DlgMain::SLOT_timeout()
{
    if(!m_lastFocusTextEdit)
        return;
        
    if(ui->Btn_word1->text() == "")
        return;
        
    QString str = m_lastFocusTextEdit->property("text").toString();
    QString str1 = QString::fromUtf8(QByteArray(tempRlt[0].rlt));

    int pos = m_lastFocusTextEdit->property("cursorPosition").toInt();

    QString newText = str.left(pos) + str1 + str.right(str.length() - pos);
    m_lastFocusTextEdit->setProperty("text", newText);
    m_lastFocusTextEdit->setProperty("cursorPosition", pos + 1);

    inputs.clear();// Only 删除笔触
    ui->label->clear();

    autoinput = true;
    forceFocusLastTextEdit();
}

void DlgMain::setLastFocusTextEdit(QQuickItem *item)
{
    // 如果有文本输入框相应属性，则设置为焦点对象
    if (item && item->property("text").isValid() && item->property("cursorPosition").isValid()) {
        // 如果焦点改变到不同的输入框，清空候选字
        if (m_lastFocusTextEdit != item) {
            clearCandidateButtons();
        }
        m_lastFocusTextEdit = item;
    }
}

void DlgMain::forceFocusLastTextEdit()
{
    if (m_lastFocusTextEdit) {
        // 使用QTimer延迟恢复焦点，避免与QWidget事件冲突
        QTimer::singleShot(50, [this]() {
            if (m_lastFocusTextEdit) {
                // 首先激活QML窗口
                if (m_lastFocusTextEdit->window()) {
                    m_lastFocusTextEdit->window()->requestActivate();
                }
                
                // 然后设置焦点到文本框
                m_lastFocusTextEdit->setProperty("focus", true);
                m_lastFocusTextEdit->forceActiveFocus();
                
                // 确保光标可见
                if (m_lastFocusTextEdit->property("cursorVisible").isValid()) {
                    m_lastFocusTextEdit->setProperty("cursorVisible", true);
                }
                
                // qDebug() << "焦点已恢复到:" << m_lastFocusTextEdit->objectName();
            }
        });
    }
}

void DlgMain::clearCandidateButtons()
{
    ui->Btn_word1->setText("");
    ui->Btn_word2->setText("");
    ui->Btn_word3->setText("");
    ui->Btn_word4->setText("");
    ui->Btn_word5->setText("");
    ui->Btn_word6->setText("");
}

void DlgMain::toggleVisibility()
{
    if (isVisible()) {
        hide();
    } else {
        show();
        if (m_lastFocusTextEdit) {
            forceFocusLastTextEdit();
        }
    }
}