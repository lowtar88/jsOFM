#ifndef __OFMCHART_H__
#define __OFMCHART_H__

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QCloseEvent>
#include "jsOscillogram.h"


class ofmChart : public QWidget
{
    Q_OBJECT
public:
    explicit ofmChart(QWidget *parent = nullptr);
    ~ofmChart();
    
public slots:
    void readyForData(const std::list<double> &dataList);

protected slots:
    virtual void closeEvent(QCloseEvent *event) override;
    
private:
    void setupOscillogramView();
    void cleanupOscillogramView();

    QGraphicsView* m_oscillogramView = nullptr;
    QPushButton* m_resetButton = nullptr;
};

#endif // __OFMCHART_H__