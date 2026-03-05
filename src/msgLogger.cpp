#include "msgLogger.h"
#include <QApplication>
#include <QScreen>

msgLogger::msgLogger(const QString &windowTitle, QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(windowTitle);

    // set default window size
    setFixedSize(600, 400);

    // create and set up the text edit widget for logging messages
    m_logTextEdit = new QPlainTextEdit(this);
    m_logTextEdit->setReadOnly(true);
    m_logTextEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_logTextEdit->setGeometry(10, 10, width() - 20, height() - 20);

    // position this widget on the right middle side of the full screen
    QRect screenGeometry = QApplication::primaryScreen()->geometry();
    int x = screenGeometry.x() + screenGeometry.width() - width();
    int y = screenGeometry.y() + (screenGeometry.height() - height()) / 2;
    move(x, y);   
}

msgLogger::~msgLogger()
{
}

void msgLogger::putMsg(const QString &html)
{
    if(!m_logTextEdit || !m_logTextEdit->isVisible()) {
        qDebug() << html;
        return;
    }
    if(html.isEmpty()) {
        return;
    }
    
    // increment log line count and append message
    m_logLineCount++;
    QString htmlWithLineNum = QString("<b>[%1]</b> %2").arg(m_logLineCount).arg(html);
    m_logTextEdit->appendHtml(htmlWithLineNum);
}
