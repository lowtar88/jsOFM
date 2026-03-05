#ifndef OFMALGOS_H
#define OFMALGOS_H

// QObject is included for ofmAlgo to be a worker in a QThread
#include <QObject>
#include <QImage>
#include <opencv2/opencv.hpp>
#include "ofmAlgoDefs.h"
#include <string>
#include <list>

/**
 * @brief Base class for focus measure algorithms
 * 
 */
class ofmAlgo : public QObject
{
    Q_OBJECT
public:
    ofmAlgo(QObject *parent = nullptr);
    virtual ~ofmAlgo() = default;
    //! set algorithm parameters
    virtual void set(int param) = 0;
    //! get algorithm name
    virtual std::string getName() const;

public slots:
    //! slot to initialize the algorithm
    void init();
    //! slot to receive new images for processing
    void run(const QImage &image);
    //! slot to receive stop command
    void stop();

signals:
    void algoFinished();
    void imageProcessed(const std::list<double> &results);

protected:
    //! pure virtual function to be implemented by derived classes
    virtual std::list<double> procOFM(const cv::Mat &inputImage) = 0;
    //! pure virtual function to initialize a local algorithm
    virtual void initAlgo() = 0;
    virtual void qimageToCvMat(const QImage &image, cv::Mat &mat);

private:
    bool m_stopRequested = false;
};

/**
 * @brief Derived class for Variance of Laplacian focus measure algorithm
 * 
 */
class ofmAlgoVarianceOfLaplacian : public ofmAlgo
{
public:
    ofmAlgoVarianceOfLaplacian(QObject *parent = nullptr) : ofmAlgo(parent) {}
    ~ofmAlgoVarianceOfLaplacian();

protected:
    void set(int param) override;
    std::string getName() const override;

protected:
    void initAlgo() override;
    std::list<double> procOFM(const cv::Mat &inputImage) override;

private:
    /* data */  
    int m_dummyParam = 0;
    std::string m_name = "Variance of Laplacian";
};


#endif // OFMALGOS_H