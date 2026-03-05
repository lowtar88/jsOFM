#ifndef __JSOSCILLOGRAM_H__
#define __JSOSCILLOGRAM_H__

#include <QList>
#include <QGraphicsObject>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QTimer>

/**
 * @brief Oscillogram class to display a simple oscillogram
 * @details This class inherits from QGraphicsObject and overrides the paint method to draw an oscillogram.
 * The oscillogram has maximum 256 points and the point is updated every second.
 * The maximum value is overlaid on the oscillogram.
 *  
 */
class Oscillogram : public QGraphicsObject {
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)

public slots:
    void on_newDataReady(const double newData);
    void resetData();
    void stopRunning() { m_stopRunning = true; }

public:
    //! enum to define the type of the graphics item for use in qgraphicsitem_cast<Oscillogram>
    enum { Type = UserType + 1 };
    //! Returns the type of the graphics item for use in qgraphicsitem_cast<Oscillogram>
    int type() const override { return Type; }

    Oscillogram(int maxpoints = 256, bool enableSimulation = false, QGraphicsItem* parent = nullptr);
    virtual ~Oscillogram() noexcept;
    QRectF boundingRect() const override;
    void setSize(qreal width, qreal height);
    QString title() const { return m_title; }
    void setTitle(const QString &title) { m_title = title; }

protected slots:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private slots:
    //! update incoming simulated data
    void updSimulData();

private:
    const int MAX_POINTS = 256;
    QList<double> m_dataPoints;
    QTimer m_simulTimer;
    QRectF resetButtonRect;
    double currentValue;
    double maxValue;
    double minValue;
    double peakMaxValue;  // Maximum value that only moves up
    qreal m_width;
    qreal m_height;
    bool m_enableSimulation = false;
    bool m_stopRunning = false;
    //! Title of the oscillogram
    QString m_title;

    void updateMinMax();
};

#endif // __JSOSCILLOGRAM_H__
