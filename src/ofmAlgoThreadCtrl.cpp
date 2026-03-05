#include "ofmAlgoThreadCtrl.h"
#include <QCoreApplication>
#include <QDebug>

ofmAlgoThreadCtrl::ofmAlgoThreadCtrl(QObject *parent) : QObject(parent)
{

}

ofmAlgoThreadCtrl::~ofmAlgoThreadCtrl()
{
    cleanUp();
    qDebug() << "ofmAlgoThreadCtrl is destroyed safely.";
}

/**
 * @brief set the current OFM algorithm
 * 
 * @param algoType OFMAlgoMethod enum value
 */
void ofmAlgoThreadCtrl::setAlgorithm(OFMAlgoMethod algoType)
{
    m_currentAlgorithm = algoType;

    if(m_currentAlgorithm == OFMAlgoMethod::VarianceOfLaplacian) {
        if(m_algoWorker) {
            delete m_algoWorker;
        }
        m_algoWorker = new ofmAlgoVarianceOfLaplacian();
    } else {
        qDebug() << "Selected algorithm is not implemented yet.";
        m_currentAlgorithm = OFMAlgoMethod::None;
        m_algoWorker = nullptr;
        return;
    }

    qDebug() << "Current algorithm: " << QString::fromStdString(m_algoWorker->getName());
}

/**
 * @brief setup and start the algorithm thread
 * 
 * @param algoType OFMAlgoMethod enum value
 * @param cameraController Pointer to the camera controller
 */
void ofmAlgoThreadCtrl::setup(OFMAlgoMethod algoType, camCtrl *cameraController)
{
    if(!cameraController) {
        qDebug() << "Camera controller is null.";
        return;
    }

    if(m_algoThread && m_algoThread->isRunning()) {
        qDebug() << "Algorithm thread is already running.";
        return;
    }

    // set the algorithm
    setAlgorithm(algoType);
    if(!m_algoWorker) {
        qDebug() << "No algorithm is set.";
        return;
    }
    // you must not create QThread('this') here, or it will be created in the GUI thread
    m_algoThread = new QThread();
    // move the worker object to the new thread
    m_algoWorker->moveToThread(m_algoThread);

    // [important] signal-slot connections should be done after moving to thread
    // connect thread started signal to algorithm run method
    connect(m_algoThread, &QThread::started, m_algoWorker, &ofmAlgo::init);

    // connect newFrameAvailable signal from cameraController to worker slot
    connect(cameraController, &camCtrl::newFrameAvailable, m_algoWorker, &ofmAlgo::run);
    
    // connect worker imageProcessed signal to relay to readyForData signal
    connect(m_algoWorker, &ofmAlgo::imageProcessed, [this](const std::list<double> &results) {
        emit readyForData(results);
    });

    // connect worker stop signal from this thread controller to worker slot
    // stopAlgorithm signal will be emitted in cleanUp() to delete the worker safely
    connect(this, &ofmAlgoThreadCtrl::stopAlgorithm, m_algoWorker, &ofmAlgo::stop);

    // - clean up thread and worker when thread finishes
    /* step 1: worker finished */
    connect(m_algoWorker, &ofmAlgo::algoFinished, m_algoThread, &QThread::quit);
    /* step 2: thread finished */
    connect(m_algoThread, &QThread::finished, m_algoWorker, &QObject::deleteLater);
    // connect thread finished signal to declare thread pointer null
    connect(m_algoThread, &QThread::finished, [this]() {
        qDebug() << "m_algoThread has been finished and will be deleted.";
    });


    m_algoThread->start();
}

void ofmAlgoThreadCtrl::cleanUp()
{
    // emit stop signal to worker
    if (m_algoWorker) {
        emit stopAlgorithm();
    }
    // m_algoWorker will be deleted by thread finished signal connection
    m_algoWorker = nullptr;

    // run event loop to process pending events: this ensures that stopAlgorithm signal is delivered
    QCoreApplication::processEvents();

    // delete thread
    if (m_algoThread) {
        if (m_algoThread->isRunning()) {
            m_algoThread->quit();
            m_algoThread->wait();
        }
        delete m_algoThread;
        m_algoThread = nullptr;
    }
}
