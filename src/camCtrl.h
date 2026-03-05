#ifndef _CAMCTRL_H_
#define _CAMCTRL_H_

#include <QObject>
#include <QComboBox>
#include <QLabel>
#include <QCamera>
#include <QMediaDevices>
#include <QCameraDevice>
#include <QVideoSink>
#include <QMediaCaptureSession>
#include <QCameraFormat>
#include <QVideoFrameFormat>
class camCtrl : public QObject
{
    Q_OBJECT
public:
    explicit camCtrl(QComboBox *camCombo, QComboBox *camFmtCombo, QObject *parent = nullptr);
    ~camCtrl();
    //! scan for available cameras
    void scanCameras();
    //! return the number of available cameras
    int getNumCameras() const { return m_availableCameras.size(); }
    //! set QLabel to display camera output
    void setCamCanvas(QLabel *label);
    //! start camera streaming
    void startCamera(int camIndex = -1, int fmtIndex = -1);
    //! stop camera streaming
    void closeCamera();

signals:
    //! QImage signal emitted when a new video frame is available
    void newFrameAvailable(const QImage &frame);
    //! signal emitted when camera input device changes
    void videoInputChanged();

private:
    //! camera list combo box
    QComboBox *m_camListCombo = nullptr;
    //! camera format combo box
    QComboBox *m_camFmtCombo = nullptr;

    //! QMeidiaDevices object to access camera devices
    QMediaDevices *m_mediaDevices = nullptr;
    /// list of available camera devices
    QList<QCameraDevice> m_availableCameras;
    //! currently selected camera device
    QCameraDevice *m_selectedCameraDevice = nullptr;
    //! currently selected video format
    QCameraFormat *m_selectedVideoFormat = nullptr;
    //! QLabel to display camera output
    QLabel *m_camDisplayLabel = nullptr;
    //! QVideoSink for displaying video frames
    QVideoSink *m_videoSink = nullptr;
    //! QMediaCaptureSession for managing media capture
    QMediaCaptureSession *m_captureSession = nullptr;
    //! QCamera for camera operations
    QCamera *m_camera = nullptr;

    //! show camera list in UI
    void showCamListUI();
    //! get video formats for the selected camera
    void getVideoFormats(const QCameraDevice &cameraDevice);
    //! show a selected camera on the display label
    void showSelectedCameraOnDisplayLabel(const QCameraDevice &cameraDevice);

    //! enable camera streaming
    void streamOn();
    //! disable camera streaming
    void streamOff();
    //! setup streaming components before starting the camera
    void setupStreaming();
    //! clean up streaming components after stopping the camera
    void cleanUpStreaming();


private slots:
    //! handle video input device changes
    void onVideoInputChanged();
    //! handle camera selection change
    void onCameraChanged(int index);
    //! draw video frame onto the label
    void drawFrame(const QVideoFrame &frame);
};

#endif //_CAMCTRL_H_
