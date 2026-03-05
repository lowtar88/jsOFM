#ifndef _JSOFM_H_
#define _JSOFM_H_

#include <QMainWindow>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QComboBox>
#include "camCtrl.h"
#include "ofmAlgoThreadCtrl.h"
#include "ofmChart.h"
#include "msgLogger.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class jsOFM;
}
QT_END_NAMESPACE

class jsOFM : public QMainWindow
{
    Q_OBJECT

public:
    jsOFM(QWidget *parent = nullptr);
    ~jsOFM();


protected slots:
    void resizeEvent(QResizeEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    //! debug html output
    void on_dbgMsgArrived(const QString &html);

protected:

private:
    //! Pointer to the UI components
    Ui::jsOFM *ui;
    //! QPlainTextEdit for displaying OFM debug/results
    msgLogger *m_msgLoggerWidget = nullptr;
    //! camera controller to manage camera devices, formats, streaming, and display
    camCtrl *m_camController = nullptr;
    //! ofm algorithm thread controller
    ofmAlgoThreadCtrl *m_ofmAlgoThreadCtrl = nullptr;
    //! oscillogram to display real-time data
    ofmChart *m_ofmChart = nullptr;

    //! additioal ui setup functions
    void setupAdditionalUIComponents();
    //! clean up the OFM debug/results text edit widget
    void cleanupOFMDebugMsg();
    //! clean up the oscillogram chart view
    void cleanupChartView();

private slots:
    //! handle start camera button click
    void on_m_camStartButton_clicked();
    //! handle stop camera button click
    void on_m_camStopButton_clicked();
    //! handle OFM results ready signal
    void on_ofmResultsReady(const std::list<double> &results);
    //! handle new camera frame arrival for inspection
    void onNewFrameArrived(const QImage &frame);
};

#endif //_JSOFM_H_
