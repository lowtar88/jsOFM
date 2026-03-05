#include "camCtrl.h"

/**
 * @brief Construct a new cam Ctrl::cam Ctrl object
 * 
 * @param camCombo Pointer to the camera selection combo box
 * @param camFmtCombo Pointer to the camera format combo box
 * @param parent Parent QObject
 */
camCtrl::camCtrl(QComboBox *camCombo, QComboBox *camFmtCombo, QObject *parent) : QObject(parent),
    m_camListCombo(camCombo),
    m_camFmtCombo(camFmtCombo)
{
    // connect camera selection change to update video formats
    connect(m_camListCombo, &QComboBox::currentIndexChanged, this, &camCtrl::onCameraChanged);

    // Initialize QMediaDevices to access camera devices
    m_mediaDevices = new QMediaDevices(this);
    // connect signal for camera device changes
    connect(m_mediaDevices, &QMediaDevices::videoInputsChanged, this, &camCtrl::onVideoInputChanged);
}

camCtrl::~camCtrl()
{
    // delete locally allocated camera and format objects
    if (m_selectedCameraDevice) {
        delete m_selectedCameraDevice;
        m_selectedCameraDevice = nullptr;
    }
    if (m_selectedVideoFormat) {
        delete m_selectedVideoFormat;
        m_selectedVideoFormat = nullptr;
    }

    qDebug() << "camCtrl is destroyed safely.";
}

/**
 * @brief Handle changes in available video input devices
 * if cameras are connected or disconnected, then rescan the cameras and update the UI 
 */
void camCtrl::onVideoInputChanged()
{
    qDebug("Video input devices changed, rescanning cameras.");
    
    // rescan available cameras
    scanCameras();

    // emit signal to notify camera input device changes
    emit videoInputChanged();
}

/**
 * @brief scan for available camera devices and update the UI
 * @details This method uses QMediaDevices to get the list of available camera devices
 *          and populates the camera selection combo box in the UI.
 */
void camCtrl::scanCameras()
{
    if (!m_mediaDevices) {
        qDebug("QMediaDevices is not initialized.");
        return;
    }

    // get the list of available camera devices
    m_availableCameras = m_mediaDevices->videoInputs();

    qDebug() << QString("Found %1 camera(s).").arg(m_availableCameras.count());
    
    // update the camera list in the UI
    showCamListUI();
}

void camCtrl::setCamCanvas(QLabel *label)
{
    if (!label) {
        qDebug("Provided QLabel pointer is null.");
        return;
    }
    m_camDisplayLabel = label;

    m_camDisplayLabel->setText("Camera display initialized.");
}

/**
 * @brief Start the camera with specified camera index and format index
 * to start the camera stream, create and configure QCamera and related components and resources.
 * @param camIndex Index of the camera to start, if negative, use the combo box selection
 * @param fmtIndex Index of the format to use, if negative, use the combo box selection
 */
void camCtrl::startCamera(int camIndex, int fmtIndex)
{
    // check if display label is set before starting the camera
    if(!m_camDisplayLabel) {
        qDebug() << "Camera display label is not set.";
        return;
    }
    // select camera based on camIndex argument and if it's not available, use the combo box selection
    if (camIndex >= 0 && camIndex < m_camListCombo->count()) {
        m_selectedCameraDevice = new QCameraDevice(m_availableCameras.at(camIndex));
    } else {
        // use the currently selected camera in the combo box
        m_selectedCameraDevice = new QCameraDevice(m_availableCameras.at(m_camListCombo->currentIndex()));
    }

    // select video format based on fmtIndex argument and if it's not available, use the combo box selection
    if (fmtIndex >= 0 && fmtIndex < m_camFmtCombo->count()) {
        m_selectedVideoFormat = new QCameraFormat(m_camFmtCombo->itemData(fmtIndex).value<QCameraFormat>());
    } else {
        // use the currently selected video format in the combo box
        m_selectedVideoFormat = new QCameraFormat(m_camFmtCombo->itemData(m_camFmtCombo->currentIndex()).value<QCameraFormat>());
    }

    qDebug() << QString("Starting camera: %1 with format index: %2")
                    .arg(m_selectedCameraDevice->description())
                    .arg(fmtIndex >= 0 ? fmtIndex : m_camFmtCombo->currentIndex());

    setupStreaming();
    streamOn();
}

void camCtrl::closeCamera()
{
    if(!m_camDisplayLabel) {
        qDebug() << "Camera display label is not set.";
        return;
    }
    if(!m_selectedCameraDevice || m_selectedCameraDevice->isNull()) {
        qDebug() << "No camera selected to close.";
        return;
    }
    if(!m_selectedVideoFormat || m_selectedVideoFormat->isNull()) {
        qDebug() << "No video format selected to close.";
        return;
    }

    // because m_selectedCameraDevice will be deleted in streamOff(), capture its description now
    QString closeLog = QString("Camera closed: %1 ").arg(m_selectedCameraDevice->description());

    streamOff();
    cleanUpStreaming();

    qDebug() << closeLog;
}

/**
 * @brief Show the list of available cameras in the UI
 * 
 */
void camCtrl::showCamListUI()
{
    m_camListCombo->clear();
    
    // check if there are available cameras
    if (m_availableCameras.isEmpty()) {
        m_camListCombo->addItem("No cameras available", QVariant::fromValue(0));
        // clear video format list as well
        getVideoFormats(QCameraDevice());
        return;
    }

    // populate the combo box with available camera descriptions
    for (const QCameraDevice &cameraDevice : m_availableCameras) {
        m_camListCombo->addItem(cameraDevice.description(), QVariant::fromValue(cameraDevice));
    }

    // show the first camera on the display label by default
    showSelectedCameraOnDisplayLabel(m_availableCameras.first());
}

/**
 * @brief Handle camera selection change
 * if the selected camera in the m_camListCombo changes, update the video format list accordingly
 */
void camCtrl::onCameraChanged(int index)
{
    // index range check
    if (index < 0 || index >= m_availableCameras.count()) {
        return;
    }
    // get the selected camera device
    QCameraDevice cameraDevice = m_availableCameras.at(index);
    // get and list video formats for the selected camera
    getVideoFormats(cameraDevice);
    // show the selected camera on the display label
    showSelectedCameraOnDisplayLabel(cameraDevice);
}

/**
 * @brief Get and list video formats for the selected camera
 * 
 * @param cameraDevice The selected camera device
 */
void camCtrl::getVideoFormats(const QCameraDevice &cameraDevice)
{
    // Implementation to get and list video formats for the selected camera

    // clear video format list
    m_camFmtCombo->clear();

    // check for null camera device
    if(cameraDevice.isNull()) {
        m_camFmtCombo->addItem("-", QVariant::fromValue(0));
        return;
    }

    // populate video format list with available formats for the selected camera
    const QList<QCameraFormat> formats = cameraDevice.videoFormats();

    for (const QCameraFormat &format : formats) {
        QVideoFrameFormat::PixelFormat pixelFormat = format.pixelFormat();
        QString pixelFormatStr = QVideoFrameFormat::pixelFormatToString(pixelFormat);
        QString formatString = QString("%1 x %2 @ %3 fps, Pixel Format: %4")
                                   .arg(format.resolution().width())
                                   .arg(format.resolution().height())
                                   .arg(format.maxFrameRate())
                                   .arg(pixelFormatStr);
        m_camFmtCombo->addItem(formatString, QVariant::fromValue(format));
    }
}

/**
 * @brief Show the selected camera on the display label
 * 
 */
void camCtrl::showSelectedCameraOnDisplayLabel(const QCameraDevice &cameraDevice)
{
    if(!m_camDisplayLabel) {
        return;
    }

    if(cameraDevice.isNull()) {
        m_camDisplayLabel->setText("** No camera selected **");
        return;
    }

    QString info = QString("** Selected Camera **\n%1").arg(cameraDevice.description());
    m_camDisplayLabel->setText(info);
    qDebug() << info;
}

/**
 * @brief creates and starts the camera stream, if m_captureSession and m_selectedCameraDevice are valid.
 * 
 */
void camCtrl::streamOn()
{
    if(!m_captureSession) {
        qDebug() << "Media capture session is not initialized.";
        return;
    }

    if(!m_selectedCameraDevice || m_selectedCameraDevice->isNull()) {
        qDebug() << "No camera selected for streaming.";
        return;
    }

    // create camera if needed
    if (!m_camera) {
        m_camera = new QCamera(*m_selectedCameraDevice, this);
        qDebug() << "Camera created.";
    }
    // set the camera device to the camera
    if(m_camera->cameraDevice() != *m_selectedCameraDevice) {
        qDebug() << "Setting selected camera device to camera.";
        m_camera->setCameraDevice(*m_selectedCameraDevice);
    }       
    // set the camera format to the camera
    if(m_camera->cameraFormat() != *m_selectedVideoFormat) {
        qDebug() << "Setting selected camera format to camera.";
        m_camera->setCameraFormat(*m_selectedVideoFormat);
    }

    // attach the camera to the capture session
    if(m_captureSession->camera() != m_camera) {
        m_captureSession->setCamera(m_camera);
        qDebug() << "Camera registered to capture session.";
    }

    // start the camera
    if(!m_camera->isActive()) {
        m_camera->start();
        qDebug() << "Camera started.";
        return;
    }

    qDebug() << "Camera is already active.";
}

/**
 * @brief Stops the camera stream and releases resources, if m_camera is valid.
 * 
 */
void camCtrl::streamOff()
{
    // if m_camera is null, nothing to do
    if (!m_camera) {
        return;
    }

    // stop the camera
    m_camera->stop();
    qDebug() << "Camera stopped.";

    // delete the camera object BEFORE deleting device/format
    delete m_camera;
    m_camera = nullptr;
    qDebug() << "Camera object deleted.";

    // now safe to delete device and format
    if(m_selectedVideoFormat) {
        delete m_selectedVideoFormat;
        m_selectedVideoFormat = nullptr;
    }
    if(m_selectedCameraDevice) {
        delete m_selectedCameraDevice;
        m_selectedCameraDevice = nullptr;
    }
    qDebug() << "Camera resources released.";
}

/**
 * @brief Sets up the streaming components including media capture session, video sink, and camera.
 * this method should be called after m_selectedCameraDevice is set.
 */
void camCtrl::setupStreaming()
{
    if(!m_selectedCameraDevice || m_selectedCameraDevice->isNull()) {
        qDebug() << "No camera selected for streaming.";
        return;
    }

    // create media capture session if needed
    if (!m_captureSession) {
        m_captureSession = new QMediaCaptureSession(this);
        qDebug() << "Media capture session created.";
    }
    // create video sink if neccessary
    if (!m_videoSink) {
        qDebug() << "Video sink created.";
        m_videoSink = new QVideoSink(this);
    }
    // set the video sink to the capture session
    m_captureSession->setVideoSink(m_videoSink);

    // ensure only one connection exists by disconnecting first
    disconnect(m_videoSink, &QVideoSink::videoFrameChanged, this, nullptr);
    connect(m_videoSink, &QVideoSink::videoFrameChanged, this, &camCtrl::drawFrame);
}
    
/**
 * @brief Cleans up the streaming components and releases resources.
 */
void camCtrl::cleanUpStreaming()
{
    // stop the camera if it exists
    if (m_camera && m_camera->isActive()) {
        m_camera->stop();
        qDebug() << "Camera stopped.";
    }

    // unregister the camera from the capture session
    if (m_captureSession) {
        m_captureSession->setCamera(nullptr);
        qDebug() << "Camera unregistered from capture session.";
    }

    // unregister and delete the video sink
    if(m_videoSink) {
        disconnect(m_videoSink, &QVideoSink::videoFrameChanged, this, nullptr);
        delete m_videoSink;
        m_videoSink = nullptr;  
        qDebug() << "Video sink unregistered and deleted.";
    }

    // delete the media capture session
    if(m_captureSession) {
        delete m_captureSession;
        m_captureSession = nullptr;
        qDebug() << "Media capture session deleted.";
    }
}

/**
 * @details **Details**<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; 
 * draw the video frame onto the label.
 * This slot is connected to QVideoSink::videoFrameChanged signal.
 * @param frame QVideoFrame object containing the video frame data passed by the signal.
 */
void camCtrl::drawFrame(const QVideoFrame &frame)
{
    // check if display label is set
    if(m_camDisplayLabel == nullptr) {
        qDebug() << "Camera display label is not set.";
        return;
    }

    // convert QVideoFrame to QImage
    QImage image = frame.toImage();
    // display the image in the label
    if (image.isNull() || !m_camDisplayLabel) {
        qDebug() << "Received null image or display label is not set.";
        return;
    }

    // emit the new frame available signal
    emit newFrameAvailable(image);

    // if image is smaller than the label, do not scale up
    if (image.size().width() < m_camDisplayLabel->size().width() &&
        image.size().height() < m_camDisplayLabel->size().height()) {
        m_camDisplayLabel->setPixmap(QPixmap::fromImage(image));
        return;
    }
    // scale the image to fit the label while maintaining aspect ratio and using fast transformation
    // smoothTransformation is not appropriate for out of focus measurement applications
    m_camDisplayLabel->setPixmap(QPixmap::fromImage(image).scaled(
        m_camDisplayLabel->size(), Qt::KeepAspectRatio, Qt::FastTransformation));
}
