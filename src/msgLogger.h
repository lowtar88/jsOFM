#ifndef _MSGLOGGER_H_
#define _MSGLOGGER_H_

#include <QWidget>
#include <QPlainTextEdit>

class msgLogger : public QWidget
{
    Q_OBJECT
public:
    explicit msgLogger(const QString &windowTitle, QWidget *parent = nullptr);
    virtual ~msgLogger();
    void putMsg(const QString &html);

private:
    QPlainTextEdit *m_logTextEdit = nullptr;
    int m_logLineCount = 0;
};

#endif // _MSGLOGGER_H_