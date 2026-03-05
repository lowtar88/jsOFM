#ifndef _OFMALGOTHREADCTRL_H_
#define _OFMALGOTHREADCTRL_H_

#include <QObject>
#include <QThread>
#include <QImage>
#include "ofmAlgoDefs.h"
#include "ofmAlgos.h"
#include "camCtrl.h"

class ofmAlgoThreadCtrl : public QObject
{
    Q_OBJECT
public:
    explicit ofmAlgoThreadCtrl(QObject *parent = nullptr);
    ~ofmAlgoThreadCtrl();
    //! setup and start the algorithm thread
    void setup(OFMAlgoMethod algoType, camCtrl *cameraController);
    //! clean up the algorithm thread and worker
    void cleanUp();

signals:
    //! signal to send stop command to the algorithm worker
    void stopAlgorithm();
    //! signal emitted when the algorithm worker is ready for data
    void readyForData(const std::list<double> &results);
    
private:
    //! set the current OFM algorithm
    void setAlgorithm(OFMAlgoMethod algoType);

    //! current selected OFM algorithm
    OFMAlgoMethod m_currentAlgorithm = OFMAlgoMethod::VarianceOfLaplacian;
    //! thread for running the OFM algorithm
    QThread *m_algoThread = nullptr;
    //! pointer to the current OFM algorithm instance (worker object)
    ofmAlgo *m_algoWorker = nullptr;
};


#endif //_OFMALGOTHREADCTRL_H_