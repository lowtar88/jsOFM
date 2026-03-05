#include "jsOFM.h"
#include "ui_jsOFM.h"
#include <QApplication>
#include <QScreen>
#include <QGuiApplication>
#include <QCursor>
#include <QDebug>
#include <QMetaEnum>

/**
 * @brief Construct a new jsOFM::jsOFM object
 * 
 * @param parent Parent QWidget
 */
jsOFM::jsOFM(QWidget *parent) : QMainWindow(parent), ui(new Ui::jsOFM)
{
    ui->setupUi(this);

    setWindowTitle("jsOFM - Out-of-Focus Inspector 1.0");

    // setup additional UI components
    setupAdditionalUIComponents();

    // setup OFM debug message logger widget
    m_msgLoggerWidget = new msgLogger("OFM Debug/Results Logger");
    m_msgLoggerWidget->show();
    m_msgLoggerWidget->putMsg("jsOFM application started.");

    // initialize camera controller
    m_camController = new camCtrl(ui->m_camListCombo, ui->m_camFmtCombo, this);
    // set the display label for camera output
    m_camController->setCamCanvas(ui->m_camDisplayLabel);
    // scan for available cameras and populate the UI
    m_camController->scanCameras();
    // connect camera input changed signal to handle changes
    connect(m_camController, &camCtrl::videoInputChanged, this, &jsOFM::on_m_camStopButton_clicked);
    // [debug purpose] connect camera new frame arrived signal to image inspection slot
    // connect(m_camController, &camCtrl::newFrameAvailable, this, &jsOFM::onNewFrameArrived);

    // setup oscillogram chart view
    m_ofmChart = new ofmChart();
    m_ofmChart->show();

    // OFM algorithm thread controller
    m_ofmAlgoThreadCtrl = new ofmAlgoThreadCtrl(this);
    // setup the OFM algorithm thread with a specific algorithm and camera controller's new frame signal
    m_ofmAlgoThreadCtrl->setup(OFMAlgoMethod::VarianceOfLaplacian, m_camController);
    // connect the OFM results ready signal to the appropriate slot
    connect(m_ofmAlgoThreadCtrl, &ofmAlgoThreadCtrl::readyForData, this, &jsOFM::on_ofmResultsReady);

}

/**
 * @brief Destroy the jsOFM::jsOFM object
 * 
 */
jsOFM::~jsOFM()
{
    // Explicitly disconnect all signals to prevent issues during destruction
    if (m_ofmAlgoThreadCtrl) {
        disconnect(m_ofmAlgoThreadCtrl, nullptr, nullptr, nullptr);
    }
    if (m_camController) {
        disconnect(m_camController, nullptr, nullptr, nullptr);
    }
    if (m_ofmChart) {
        disconnect(m_ofmChart, nullptr, nullptr, nullptr);
    }
    if (m_msgLoggerWidget) {
        disconnect(m_msgLoggerWidget, nullptr, nullptr, nullptr);
    }

    // Stop the OFM algorithm thread before deleting connected objects
    if (m_ofmAlgoThreadCtrl) {
        m_ofmAlgoThreadCtrl->cleanUp();
        delete m_ofmAlgoThreadCtrl;
        m_ofmAlgoThreadCtrl = nullptr;
    }

    // Stop camera before cleanup
    if (m_camController) {
        m_camController->closeCamera();
        delete m_camController;
        m_camController = nullptr;
    }

    // Now safe to delete objects that received signals
    cleanupChartView();
    cleanupOFMDebugMsg();
    
    delete ui;
}

/**
 * @brief Handle the close event for the main window
 * 
 * @param event Pointer to the close event
 */
void jsOFM::closeEvent(QCloseEvent *event)
{
    // // clean up camera controller
    // if (m_camController) {
    //     m_camController->closeCamera();
    //     delete m_camController;
    //     m_camController = nullptr;
    // }

    // clean up OFM algorithm thread controller
    if (m_ofmAlgoThreadCtrl) {
        m_ofmAlgoThreadCtrl->cleanUp();
    }

    // clean up oscillogram view
    cleanupChartView();

    // clean up m_ofmDebugMsg
    cleanupOFMDebugMsg();

    QMainWindow::closeEvent(event);
}

/**
 * @brief Handle Start Camera button click
 * 
 */
void jsOFM::on_m_camStartButton_clicked()
{
    if (!m_camController) {
        m_msgLoggerWidget->putMsg("Camera controller is not initialized.");
        return;
    }

    m_msgLoggerWidget->putMsg("<b>Selected camera:</b> " + ui->m_camListCombo->currentText());
    m_msgLoggerWidget->putMsg("<b>Selected format:</b> " + ui->m_camFmtCombo->currentText());

    if (m_camController->getNumCameras() == 0) {
        m_msgLoggerWidget->putMsg("No camera available to start.");
        return;
    }

    ui->m_camStartButton->setEnabled(false);
    ui->m_camStopButton->setEnabled(true);

    // start the camera with selected indices
    m_camController->startCamera();

}   

void jsOFM::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

}

void jsOFM::on_m_camStopButton_clicked()
{
    
    m_msgLoggerWidget->putMsg("<font color='red'>Stopping camera.</font>");

    if(!m_camController) {
        m_msgLoggerWidget->putMsg("Camera controller is not initialized.");
        return;
    }

    ui->m_camStartButton->setEnabled(true);
    ui->m_camStopButton->setEnabled(false);

    // stop the camera
    m_camController->closeCamera();
}

/**
 * @brief Handle OFM results ready signal
 * @details Pass the OFM results to ofmChart.
 * @param results List of double values representing OFM results
 */
void jsOFM::on_ofmResultsReady(const std::list<double> &results)
{
    // // show debug message if needed
    // m_msgLoggerWidget->putMsg("OFM results received with " + QString::number(results.size()) + " values.");
    // // print the results
    // QString resultStr = "OFM Results: ";
    // for (const double& val : results) {
    //     resultStr += QString::number(val, 'f', 2) + " ";
    // }
    // m_msgLoggerWidget->putMsg(resultStr);

    // pass results to oscillogram
    if(!m_ofmChart) {
        return;
    }
    m_ofmChart->readyForData(results);
}

void jsOFM::setupAdditionalUIComponents()
{
    // Center the window on the screen (Primary, Secondary, ...) containing the cursor
    QScreen *screen = QGuiApplication::screenAt(QCursor::pos());
    if (!screen) {
        screen = qApp->primaryScreen();
    }

    // resize main window to 2/3 of screen size
    QRect screenGeometry = screen->availableGeometry();
    QSize newSize(screenGeometry.width() * 2 / 3, screenGeometry.height() * 2 / 3);
    this->resize(newSize);

    // place the window at the center of the screen
    int x = screenGeometry.x() + (screenGeometry.width() - this->width()) / 2;
    int y = screenGeometry.y() + (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);


    // setup m_camDisplayLabel at startup
    ui->m_camDisplayLabel->setText("");
    ui->m_camDisplayLabel->setAlignment(Qt::AlignCenter);
    ui->m_camDisplayLabel->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);

    // Configure camera information text and combo box
    ui->m_camText->setText("Camera:");
    ui->m_camText->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ui->m_camListCombo->setEditable(false);
    ui->m_camListCombo->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Fixed);
    ui->m_camListCombo->setStyleSheet(
        "QComboBox {"
        "   color: black;"
        "   background-color: #f0f0f0;"
        "}"
    );
    
    ui->m_fmtText->setText("Video Format:");
    ui->m_fmtText->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ui->m_camListCombo->setEditable(false);
    ui->m_camFmtCombo->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Fixed);
    ui->m_camFmtCombo->setStyleSheet(
        "QComboBox {"
        "   color: black;"
        "   background-color: #f0f0f0;"
        "}"
    );

    // Set initial button states
    ui->m_camStartButton->setEnabled(true);
    ui->m_camStartButton->setStyleSheet(
        "QPushButton:disabled {"
        "   background-color: lightgray;"
        "   color: gray;"
        "}"
    );
    ui->m_camStopButton->setEnabled(false);
    ui->m_camStopButton->setStyleSheet(
        "QPushButton:disabled {"
        "   background-color: lightgray;"
        "   color: gray;"
        "}"
    );

    // show m_ofmDebugMsg as a separate window
    // m_ofmDebugMsg = new QPlainTextEdit();
    // m_ofmDebugMsg->setWindowTitle("OFM Debug/Results");
    // m_ofmDebugMsg->setReadOnly(true);
    // m_ofmDebugMsg->appendHtml("<i>OFM Results will be displayed here.</i>");
    // m_ofmDebugMsg->resize(480, 640);
    // m_ofmDebugMsg->show();

    // Note: Slots on_m_camStartButton_clicked and on_m_camStopButton_clicked
    // are auto-connected by Qt's naming convention - no manual connect() needed
}

/**
 * @brief Clean up the OFM results label and its resources
 * 
 */
void jsOFM::cleanupOFMDebugMsg()
{
    if(m_msgLoggerWidget) {
        m_msgLoggerWidget->close();
        delete m_msgLoggerWidget;
        m_msgLoggerWidget = nullptr;
    }
}

void jsOFM::cleanupChartView()
{
    if(m_ofmChart) {
        delete m_ofmChart;
        m_ofmChart = nullptr;
    }
}

/**
 * @brief Slot to handle new camera frame arrival for inspection
 * @param frame The new camera frame as a QImage
 */
void jsOFM::onNewFrameArrived(const QImage &frame)
{
    // show QImage format and size for inspection
    QString formatName = QMetaEnum::fromType<QImage::Format>().valueToKey(frame.format());
    QString info = QString("New camera frame received. Size: %1x%2, Format: %3")
                       .arg(frame.width())
                       .arg(frame.height())
                       .arg(formatName);
    m_msgLoggerWidget->putMsg(info);
}

/**
 * @brief Output debug HTML information to the OFM debug message window
 * @details If the m_ofmDebugMsg widget is not initialized, output to qDebug().
 * @param html The debug HTML to output
 */
void jsOFM::on_dbgMsgArrived(const QString &html)
{
    if(!m_msgLoggerWidget) {
        qDebug() << html;
        return;
    }
    m_msgLoggerWidget->putMsg(html);
}

