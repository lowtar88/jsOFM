#include "jsOscillogram.h"
#include <QRandomGenerator>
#include <QCloseEvent>
#include <QDebug>

/**
 * @brief Construct a new Oscillogram::Oscillogram object
 * 
 * @param parent Parent QGraphicsItem
 */
Oscillogram::Oscillogram(int maxpoints, bool enableSimulation, QGraphicsItem* parent) : QGraphicsObject(parent),
    currentValue(0.0),
    maxValue(0.0),
    minValue(0.0),
    peakMaxValue(0.0),
    m_width(400),
    m_height(200),
    m_enableSimulation(enableSimulation),
    MAX_POINTS(maxpoints)
{
    // Setup timer to update data every second
    connect(&m_simulTimer, &QTimer::timeout, this, &Oscillogram::updSimulData);
    // Start timer if simulation is enabled
    if (m_enableSimulation)
        m_simulTimer.start(33); // Update every 33ms (~30 FPS)
    
    // Define reset button area (clickable region)
    resetButtonRect = QRectF(10, 10, 100, 30);
}

Oscillogram::~Oscillogram()
{
    // Stop simulation timer if active and simulation is enabled
    if (m_simulTimer.isActive() && m_enableSimulation) {
        m_simulTimer.stop();
    }
    // qDebug() << "Oscillogram destroyed.";
}

/**
 * @brief Set the size of the oscillogram QGraphicsObject
 * 
 * @param width 
 * @param height 
 */
void Oscillogram::setSize(qreal width, qreal height) {
    prepareGeometryChange();
    m_width = width;
    m_height = height;

    // Update reset button rectangle
    resetButtonRect = QRectF(10, 10, qMin(100.0, width / 5), qMin(30.0, height / 10));
}

/**
 * @brief Return the bounding rectangle of the oscillogram QGraphicsObject
 * 
 * @return QRectF 
 */
QRectF Oscillogram::boundingRect() const {
    return QRectF(0, 0, m_width, m_height);
}

/**
 * @brief Slot to handle new incoming data
 * @details This slot is called when new data is ready to be added to the oscillogram.
 * It appends the new data point to the list, updates the min and max values,
 * and triggers a repaint of the oscillogram.
 * @param newData New data point to add
 */
void Oscillogram::on_newDataReady(const double newData) {
    // If stopped, do not add new data
    if (m_stopRunning) {
        return;
    }
    
    // Add new point
    m_dataPoints.append(newData);
    
    // remove oldest point if exceeding MAX_POINTS
    if (m_dataPoints.count() > MAX_POINTS) {
        m_dataPoints.removeFirst();
    }
    
    // Update max and min values
    updateMinMax();
    
    // Trigger repaint
    update();

    // qDebug() << "New data added to Oscillogram:" << newData;
}

/**
 * @brief Update incoming simulated data
 * @details This slot generates simulated data by adding random noise to the current value.
 * It appends the new simulated data point to the list, updates the min and max values,
 * and triggers a repaint of the oscillogram.
 */
void Oscillogram::updSimulData() {
    // Generate random value between -1.0 and 1.0 and bias it slightly positively
    double noise = (QRandomGenerator::global()->generateDouble() * 2.0) - 0.95;
    // add noise to current value
    currentValue += noise;
    
    // Add new point
    m_dataPoints.append(currentValue);
    
    // remove oldest point if exceeding MAX_POINTS
    if (m_dataPoints.count() > MAX_POINTS) {
        m_dataPoints.removeFirst();
    }
    
    // Update max and min values
    updateMinMax();
    
    // Trigger repaint
    update();
}

/**
 * @brief Update the minimum and maximum values among the data points
 * @details This method iterates through the list of data points to find
 * the current minimum and maximum values. It also updates the peak maximum
 * value, which only moves up and never down.
 */
void Oscillogram::updateMinMax() {
    if (m_dataPoints.isEmpty()) {
        maxValue = 0.0;
        minValue = 0.0;
        return;
    }
    
    auto [minIt, maxIt] = std::minmax_element(m_dataPoints.begin(), m_dataPoints.end());
    minValue = *minIt;
    maxValue = *maxIt;    
    
    // Update peak max - only move up, never down
    if (maxValue > peakMaxValue) {
        peakMaxValue = maxValue;
    }
}

/**
 * @brief Reset the oscillogram data and parameters
 * 
 */
void Oscillogram::resetData() {
    // Clear all data points
    m_dataPoints.clear();
    
    // Reset all parameters
    currentValue = 0.0;
    maxValue = 0.0;
    minValue = 0.0;
    peakMaxValue = 0.0;
    
    update();
}

/**
 * @brief Paint the oscillogram on the QGraphicsObject
 * @brief This method overrides the paint method of QGraphicsObject to draw the oscillogram.
 * It draws the background, border, reset button, grid, oscillogram line, peak maximum line, and scale information.
 * @param painter Pointer to the QPainter object used for drawing
 * @param option Style options for the item, but unused here
 * @param widget Optional widget that is being painted on, but unused here
 */
void Oscillogram::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    painter->setRenderHint(QPainter::Antialiasing);
    
    // draw background
    QRectF rect = boundingRect();
    painter->fillRect(rect, Qt::white);
    
    // draw border one pixel inside
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(rect.adjusted(1, 1, -1, -1));
    
    // draw reset button
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(Qt::lightGray);
    painter->drawRect(resetButtonRect);
    painter->setFont(QFont("Arial", 10));
    painter->drawText(resetButtonRect, Qt::AlignCenter, "Reset");

    // we need at least 2 points to draw the oscillogram
    if (m_dataPoints.count() < 2) {
        return;
    }
    
    // Calculate drawing area (leave margin for max value text)
    const int margin = 40;
    QRectF drawArea = rect.adjusted(margin*3/2, margin, -margin, -margin);
    
    // Draw grid
    painter->setPen(QPen(Qt::lightGray, 1, Qt::DotLine));
    const int nr_grids = 10;
    for (int i = 0; i <= nr_grids; ++i) {
        qreal y = drawArea.top() + (drawArea.height() * i / nr_grids);
        painter->drawLine(drawArea.left(), y, drawArea.right(), y);
    }
    
    // Calculate scale with 10% margin
    double dataRange = maxValue - minValue;
    if (dataRange < 0.01) dataRange = 1.0; // Avoid division by zero for flat data
    
    // Add 10% margin above and below
    double margin_percent = 0.10;
    double displayMin = minValue - (dataRange * margin_percent);
    double displayMax = maxValue + (dataRange * margin_percent);
    double displayRange = displayMax - displayMin;
    
    // calculate x step for every point
    double xStep = static_cast<double>(drawArea.width()) / (MAX_POINTS - 1);
    
    // Draw the oscillogram line
    painter->setPen(QPen(Qt::blue, 2));
    
    int startIndex = (m_dataPoints.count() > MAX_POINTS) ? m_dataPoints.count() - MAX_POINTS : 0;
    
    for (int i = 0; i < m_dataPoints.count() - 1; ++i) {
        double x1 = drawArea.left() + i * xStep;
        double y1 = drawArea.bottom() - ((m_dataPoints[i] - displayMin) / displayRange) * drawArea.height();
        
        double x2 = drawArea.left() + (i + 1) * xStep;
        double y2 = drawArea.bottom() - ((m_dataPoints[i + 1] - displayMin) / displayRange) * drawArea.height();
        
        painter->drawLine(QPointF(x1, y1), QPointF(x2, y2));
    }
    
    // Draw horizontal line for peak maximum value (only moves up, never down)
    if (peakMaxValue >= displayMin && peakMaxValue <= displayMax) {
        double peakY = drawArea.bottom() - ((peakMaxValue - displayMin) / displayRange) * drawArea.height();
        painter->setPen(QPen(Qt::red, 2, Qt::DashLine));
        painter->drawLine(QPointF(drawArea.left(), peakY), QPointF(drawArea.right(), peakY));
        
        // Label for peak value
        painter->setPen(Qt::red);
        painter->setFont(QFont("Arial", 10, QFont::Bold));
        QString peakText = QString("Peak: %1").arg(peakMaxValue, 0, 'f', 2);
        // center the text above the line
        painter->drawText(QPointF(drawArea.right() - 80, peakY - 5), peakText);
    }
    
    // Draw current value (last point)
    painter->setPen(QColor("darkGreen"));
    painter->setFont(QFont("Arial", 11, QFont::Bold));
    if (!m_dataPoints.isEmpty()) {
        QString currentText = QString("Current: %1").arg(m_dataPoints.last(), 0, 'f', 2);
        painter->drawText(drawArea.bottomRight() + QPointF(-100, 0), currentText);
    }
    
    // Show display Y range at left top and bottom
    painter->setPen(Qt::darkGray);
    painter->setFont(QFont("Arial", 10));
    QString rangeMaxText = QString("%1").arg(displayMax, 0, 'f', 1);
    QString rangeMinText = QString("%1").arg(displayMin, 0, 'f', 1);
    painter->drawText(drawArea.topLeft() + QPointF(-margin + 5, 5), rangeMaxText);
    painter->drawText(drawArea.bottomLeft() + QPointF(-margin + 5, 0), rangeMinText);

    // show title at top center if m_title is set
    if (!m_title.isEmpty()) {
        painter->setFont(QFont("Arial", 12, QFont::Bold));
        painter->drawText(QPointF(rect.width() / 2 - 50, 20), m_title);
    }
}

// Handle mouse clicks for reset button
void Oscillogram::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (resetButtonRect.contains(event->pos())) {
        resetData();
    }
    QGraphicsObject::mousePressEvent(event);
}
