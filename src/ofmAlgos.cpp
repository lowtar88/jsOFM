#include "ofmAlgos.h"

ofmAlgo::ofmAlgo(QObject *parent) : QObject(parent)
{
}

void ofmAlgo::init()
{
    m_stopRequested = false;
    initAlgo();

    std::cout << getName() << " algorithm thread started." << std::endl;
    std::cout << std::flush;
}

void ofmAlgo::run(const QImage &image)
{
    if (m_stopRequested)
        return;

    // check if image is valid
    if (image.isNull()) {
        std::cerr << "Input QImage is null." << std::endl;
        return;
    }

    // convert QImage to cv::Mat
    cv::Mat inputImage;
    qimageToCvMat(image, inputImage);

    // process the image using the specific focus measure algorithm
    std::list<double> results = procOFM(inputImage);

    // emit the results
    emit imageProcessed(results);
}

void ofmAlgo::stop()
{
    std::cout << getName() << " algorithm received stop command." << std::endl;
    std::cout << std::flush;

    m_stopRequested = true;

    emit algoFinished();
}

void ofmAlgo::qimageToCvMat(const QImage &image, cv::Mat &mat)
{
    if(image.isNull()) {
        mat = cv::Mat();
        std::cerr << "Input QImage is null. Cannot convert to cv::Mat." << std::endl;
        return;
    }

    switch (image.format()) {
        case QImage::Format_RGB32:
        case QImage::Format_ARGB32:
        case QImage::Format_ARGB32_Premultiplied:
            mat = cv::Mat(image.height(), image.width(), CV_8UC4,
                          const_cast<uchar*>(image.bits()), image.bytesPerLine()).clone();
            cv::cvtColor(mat, mat, cv::COLOR_BGRA2BGR);
            break;
        case QImage::Format_RGBA8888:
        case QImage::Format_RGBA8888_Premultiplied:
            mat = cv::Mat(image.height(), image.width(), CV_8UC4,
                          const_cast<uchar*>(image.bits()), image.bytesPerLine()).clone();
            cv::cvtColor(mat, mat, cv::COLOR_RGBA2BGR);
            break;
        case QImage::Format_RGB888:
            mat = cv::Mat(image.height(), image.width(), CV_8UC3,
                          const_cast<uchar*>(image.bits()), image.bytesPerLine()).clone();
            cv::cvtColor(mat, mat, cv::COLOR_RGB2BGR);
            break;
        case QImage::Format_Grayscale8:
            mat = cv::Mat(image.height(), image.width(), CV_8UC1,
                          const_cast<uchar*>(image.bits()), image.bytesPerLine()).clone();
            break;
        
        default:
            mat = cv::Mat();
            std::cerr << "Unsupported QImage format for conversion to cv::Mat." << std::endl;
            break;
    }
}

std::string ofmAlgo::getName() const
{
    return "Base ofmAlgo";
}

/**
 * @brief Destroy the ofm Algo Variance Of Laplacian::ofm Algo Variance Of Laplacian object
 * 
 */
ofmAlgoVarianceOfLaplacian::~ofmAlgoVarianceOfLaplacian()
{
    std::cout << getName() << " algorithm is destroyed successfully." << std::endl;
    std::cout << std::flush;
}

/**
 * @brief Initialize the Variance of Laplacian algorithm
 * 
 */
void ofmAlgoVarianceOfLaplacian::initAlgo()
{
    // any initialization specific to Variance of Laplacian can be done here
    std::cout << getName() << " algorithm initialized." << std::endl;
    std::cout << std::flush;
}

/// @brief Calculate the variance of the Laplacian for each of the 9 sections of the input image
/// @param inputImage The input image in cv::Mat format
/// @return A std::list of double values representing the variance of Laplacian for each section (first 9 values) 
/// and the entire image (last value)
std::list<double> ofmAlgoVarianceOfLaplacian::procOFM(const cv::Mat &inputImage)
{
    // Convert to grayscale if the input image is not already grayscale
    cv::Mat grayImage;
    if (inputImage.channels() == 3) {
        cv::cvtColor(inputImage, grayImage, cv::COLOR_BGR2GRAY);
    } else {
        grayImage = inputImage;
    }
    // Check for empty image
    if( grayImage.empty() ) {
        std::cerr << "Input image for Variance of Laplacian is empty." << std::endl;
        return std::list<double>{0.0};
    }

    // divide the image into 9 sections and calculate the variance of Laplacian for each section
    int rows = grayImage.rows;;
    int cols = grayImage.cols;
    int sectionRows = rows / 3;
    int sectionCols = cols / 3;
    std::list<double> focusMeasures;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            // Define the ROI for the current section
            cv::Rect sectionRect(j * sectionCols, i * sectionRows,
                                 (j == 2) ? (cols - j * sectionCols) : sectionCols,
                                 (i == 2) ? (rows - i * sectionRows) : sectionRows);
            // Extract the section
            cv::Mat section = grayImage(sectionRect);
            // Compute the Laplacian and its variance
            cv::Mat laplacian;
            cv::Laplacian(section, laplacian, CV_64F);
            cv::Scalar mu, sigma;
            cv::meanStdDev(laplacian, mu, sigma);
            double variance = sigma.val[0] * sigma.val[0];
            focusMeasures.push_back(variance);
        }
    }

    // calculate Laplacian variance for entire image as well
    cv::Mat laplacianFull;
    cv::Laplacian(grayImage, laplacianFull, CV_64F);
    cv::Scalar muFull, sigmaFull;
    cv::meanStdDev(laplacianFull, muFull, sigmaFull);
    double varianceFull = sigmaFull.val[0] * sigmaFull.val[0];
    focusMeasures.push_back(varianceFull);

    return focusMeasures;    
}

void ofmAlgoVarianceOfLaplacian::set(int param)
{
    m_dummyParam = param;
}

std::string ofmAlgoVarianceOfLaplacian::getName() const
{
    return m_name;
}
