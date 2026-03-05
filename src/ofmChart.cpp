#include "ofmChart.h"

ofmChart::ofmChart(QWidget *parent) : QWidget(parent)
{
    // Initialize the oscillogram view and items
    setupOscillogramView();

    // Set layout
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(m_oscillogramView);
    setLayout(layout);

    // setup reset all oscillograms push button
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    m_resetButton = new QPushButton("Reset all Oscillograms", this);
    buttonLayout->addWidget(m_resetButton);
    layout->addLayout(buttonLayout);    

    // Connect reset button signal to all oscillograms in the scene
    connect(m_resetButton, &QPushButton::clicked, [this]() {
        if (m_oscillogramView && m_oscillogramView->scene()) {
            for (QGraphicsItem* item : m_oscillogramView->scene()->items()) {
                Oscillogram* oscillo = qgraphicsitem_cast<Oscillogram*>(item);
                if (oscillo) {
                    oscillo->resetData();   
                }
            }
        }
    });

    // resize the main widget to fit the oscillogram view
    resize(m_oscillogramView->width() + 20, m_oscillogramView->height() + 60);

    // set window title
    setWindowTitle("OFM Chart with Oscillograms");
}

ofmChart::~ofmChart()
{
    cleanupOscillogramView();
}

void ofmChart::closeEvent(QCloseEvent *event)
{
    cleanupOscillogramView();
    event->accept();
}

/**
 * @brief Slot to receive new data and pass it to oscillograms
 * @details This slot receives a list of OFM (Out Of Focus) values and distributes them to the oscillogram items
 *          in the QGraphicsView scene.
 * @param dataList List of double values representing new data for oscillograms
 */
void ofmChart::readyForData(const std::list<double> &dataList)
{
    if (!m_oscillogramView || !m_oscillogramView->scene()) {
        return;
    }
    // Get items and reverse them (items() returns in descending stacking order)
    // Qt's QGraphicsScene::items() returns items in descending stacking order (last added first))
    // so we reverse the dataList to match the order of oscillograms added.
    std::list<double> reversedDataList(dataList.rbegin(), dataList.rend());

    // Get all items in the scene
    QList<QGraphicsItem*> items = m_oscillogramView->scene()->items();

    // Distribute data to oscillograms in the scene
    int index = 0;
    auto it = reversedDataList.begin();
    for (QGraphicsItem* item : items) {
        // type cast to Oscillogram
        Oscillogram* oscillo = qgraphicsitem_cast<Oscillogram*>(item);
        if (!oscillo) {
            continue; // skip non-oscillogram items
        }
        if (it == reversedDataList.end()) {
            break; // no more data to send
        }
        oscillo->on_newDataReady(*it);
        ++it;
    }
}

/**
 * @brief Set up the oscillogram view and populate it with oscillogram items
 * @details This function creates a QGraphicsView and populates it with a 3x3 grid of Oscillogram items,
 *         plus one additional Oscillogram item below the grid that spans the full width.
 */
void ofmChart::setupOscillogramView()
{
    // create a QGraphicsView for oscillograms
    m_oscillogramView = new QGraphicsView();
    // set position and size as a reference; actual size calculated later
    m_oscillogramView->setGeometry(10, 10, 800, 600); 
    m_oscillogramView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // create a scene for the oscillogram
    QGraphicsScene* scene = new QGraphicsScene(m_oscillogramView);
    m_oscillogramView->setScene(scene);

    // create 3x3 grid of oscillograms
    const int rows = 3;
    const int cols = 3;
    const qreal oscillogramWidth = 400;
    const qreal oscillogramHeight = 200;
    const qreal spacing = 10;
    
    // populate 3x3 oscillogram grid
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            // create new oscillogram with 256 data points
            Oscillogram* oscillogram = new Oscillogram(256);
            
            // Set custom size for each oscillogram
            oscillogram->setSize(oscillogramWidth, oscillogramHeight);
            
            // Position in grid
            qreal x = col * (oscillogramWidth + spacing);
            qreal y = row * (oscillogramHeight + spacing);
            oscillogram->setPos(x, y);

            // set title for each oscillogram
            QString title = QString("OFM over (%1, %2)").arg(row + 1).arg(col + 1);
            oscillogram->setTitle(title);
            
            // add to scene
            scene->addItem(oscillogram);
        }
    }

    // Add one more oscillogram below the grid, spanning the full width
    qreal gridHeight = rows * oscillogramHeight + (rows - 1) * spacing;
    qreal totalWidth = cols * oscillogramWidth + (cols - 1) * spacing;
    
    // create bottom oscillogram with data points = 256 * 3
    Oscillogram* bottomOscillogram = new Oscillogram(256*3);
    bottomOscillogram->setSize(totalWidth, oscillogramHeight);
    bottomOscillogram->setPos(0, gridHeight + spacing);
    bottomOscillogram->setTitle("OFM overall");
    scene->addItem(bottomOscillogram);
    
    // Set scene rect to fit all oscillograms including the bottom one
    qreal totalHeight = gridHeight + spacing + oscillogramHeight;
    scene->setSceneRect(0, 0, totalWidth, totalHeight);
    
    // Set view size to fit the scene
    m_oscillogramView->setWindowTitle("3x3 Oscillogram Grid + Bottom Oscillogram");
    m_oscillogramView->resize(totalWidth + 40, totalHeight + 40);
}

/**
 * @brief Clean up the oscillogram view and its resources
 * 
 */
void ofmChart::cleanupOscillogramView()
{
    if(m_oscillogramView) {
        m_oscillogramView->close();
        delete m_oscillogramView;  // Scene and items auto-deleted via parent-child relationship
        m_oscillogramView = nullptr;
    }
}