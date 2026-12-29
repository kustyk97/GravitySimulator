#include "MainWindow.h"

#include "SimulationDataPanel.h"
#include "SimulationWidget.h"
#include "SimulationSerializer.h"

#include <QColor>
#include <QDebug>
#include <QFileDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QResizeEvent>
#include <QVBoxLayout>

#include <utility>

namespace
{
constexpr int MINIMUM_WINDOW_WIDTH = 480;
constexpr int MINIMUM_WINDOW_HEIGHT = 360;
constexpr int INITIAL_WINDOW_WIDTH = 1100;
constexpr int INITIAL_WINDOW_HEIGHT = 800;
constexpr int MENU_WIDTH = 270;
constexpr int MENU_MARGIN = 24;
constexpr int MENU_SPACING = 12;
constexpr int BUTTON_PADDING = 10;
constexpr int BUTTON_BORDER_RADIUS = 5;
constexpr int TITLE_FONT_SIZE = 20;
constexpr int TITLE_FONT_WEIGHT = 600;
constexpr int BUTTON_FONT_SIZE = 14;
const QString WINDOW_TITLE("Gravity Simulator");
const QColor MENU_BACKGROUND_COLOR(8, 12, 24, 220);
const QColor MENU_TEXT_COLOR(242, 245, 250);
const QColor BUTTON_BACKGROUND_COLOR(28, 42, 64);
const QColor BUTTON_BORDER_COLOR(67, 85, 116);
const QColor BUTTON_HOVER_COLOR(42, 61, 89);

QString buildMenuStyleSheet()
{
    return QString(
        "QWidget#mainMenu { background-color: rgba(%1, %2, %3, %4); }"
        "QLabel { color: %5; font-size: %6px; font-weight: %7; }"
        "QPushButton { color: %5; background-color: %8; "
        "border: 1px solid %9; border-radius: %10px; padding: %11px; "
        "text-align: left; font-size: %12px; }"
        "QPushButton:hover { background-color: %13; }")
        .arg(MENU_BACKGROUND_COLOR.red()).arg(MENU_BACKGROUND_COLOR.green())
        .arg(MENU_BACKGROUND_COLOR.blue()).arg(MENU_BACKGROUND_COLOR.alpha())
        .arg(MENU_TEXT_COLOR.name()).arg(TITLE_FONT_SIZE).arg(TITLE_FONT_WEIGHT)
        .arg(BUTTON_BACKGROUND_COLOR.name()).arg(BUTTON_BORDER_COLOR.name())
        .arg(BUTTON_BORDER_RADIUS).arg(BUTTON_PADDING).arg(BUTTON_FONT_SIZE)
        .arg(BUTTON_HOVER_COLOR.name());
}
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      simulationWidget_(new SimulationWidget(this)),
      menu_(new QWidget(this)),
      dataPanel_(new SimulationDataPanel(simulationWidget_->simulation(), this)),
      loadPathProvider_(),
      savePathProvider_()
{
    setWindowTitle(WINDOW_TITLE);
    setMinimumSize(MINIMUM_WINDOW_WIDTH, MINIMUM_WINDOW_HEIGHT);
    resize(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);
    setCentralWidget(simulationWidget_);
    menu_->raise();

    menu_->setObjectName("mainMenu");
    menu_->setFixedWidth(MENU_WIDTH);
    menu_->setAttribute(Qt::WA_StyledBackground);
    menu_->setStyleSheet(buildMenuStyleSheet());

    auto* menuLayout = new QVBoxLayout(menu_);
    menuLayout->setContentsMargins(MENU_MARGIN, MENU_MARGIN, MENU_MARGIN, MENU_MARGIN);
    menuLayout->setSpacing(MENU_SPACING);
    menuLayout->addWidget(new QLabel("Gravity Simulator", menu_));

    auto addMenuButton = [menuLayout, this](const QString& text, const char* objectName) {
        auto* button = new QPushButton(text, menu_);
        button->setObjectName(QString::fromLatin1(objectName));
        button->setFocusPolicy(Qt::NoFocus);
        menuLayout->addWidget(button);
        return button;
    };

    auto* startButton = addMenuButton("Start simulation", "startSimulationButton");
    auto* dataButton = addMenuButton("Simulation data", "simulationDataButton");
    auto* loadButton = addMenuButton("Load simulation", "loadSimulationButton");
    auto* saveButton = addMenuButton("Save simulation", "saveSimulationButton");
    auto* closeButton = addMenuButton("Close app", "closeAppButton");
    menuLayout->addStretch(1);

    connect(startButton, &QPushButton::clicked, this, [this] {
        menu_->hide();
        dataPanel_->hide();
        simulationWidget_->startSimulation();
        simulationWidget_->setFocus();
    });
    connect(dataButton, &QPushButton::clicked, this, [this] {
        dataPanel_->setVisible(!dataPanel_->isVisible());
        dataPanel_->raise();
    });
    connect(loadButton, &QPushButton::clicked, this, [this] {
        const QString filePath = loadPathProvider_ ?
            loadPathProvider_() :
            QFileDialog::getOpenFileName(this, "Load simulation", QString(),
                                         "JSON files (*.json);;All files (*)");
        if (!filePath.isEmpty())
        {
            loadSimulationFromFile(filePath);
        }
    });
    connect(saveButton, &QPushButton::clicked, this, [this] {
        const QString filePath = savePathProvider_ ?
            savePathProvider_() :
            QFileDialog::getSaveFileName(this, "Save simulation", QString(),
                                         "JSON files (*.json);;All files (*)");
        if (!filePath.isEmpty())
        {
            saveSimulationToFile(filePath);
        }
    });
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    dataPanel_->hide();
    dataPanel_->raise();

    simulationWidget_->installEventFilter(this);
}

SimulationWidget* MainWindow::simulationWidget() const
{
    return simulationWidget_;
}

QWidget* MainWindow::mainMenu() const
{
    return menu_;
}

QWidget* MainWindow::simulationDataPanel() const
{
    return dataPanel_;
}

void MainWindow::setLoadPathProvider(PathProvider provider)
{
    loadPathProvider_ = std::move(provider);
}

void MainWindow::setSavePathProvider(PathProvider provider)
{
    savePathProvider_ = std::move(provider);
}

void MainWindow::loadSimulationFromFile(const QString& filePath)
{
    std::vector<MassPoint> loadedPoints;
    QString errorMessage;
    if (!SimulationSerializer::loadFromJsonFile(filePath, loadedPoints,
                                               &errorMessage))
    {
        const QString message = errorMessage.isEmpty()
            ? "Could not load the simulation."
            : errorMessage;
        qWarning().noquote() << "Load simulation error:" << message;
        QMessageBox::warning(this, "Load simulation", message);
        return;
    }

    simulationWidget_->setPoints(std::move(loadedPoints));
    dataPanel_->synchronizeWithLoadedPoints(simulationWidget_->points());
}

void MainWindow::saveSimulationToFile(const QString& filePath)
{
    QString errorMessage;
    if (!SimulationSerializer::saveToJsonFile(simulationWidget_->points(),
                                              filePath, &errorMessage))
    {
        const QString message = errorMessage.isEmpty()
            ? "Could not save the simulation."
            : errorMessage;
        qWarning().noquote() << "Save simulation error:" << message;
        QMessageBox::warning(this, "Save simulation", message);
    }
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    menu_->setGeometry(0, 0, menu_->width(), height());
    const int panelX = menu_->width();
    dataPanel_->setGeometry(panelX, 0, width() - panelX, height());
}

void MainWindow::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape)
    {
        close();
        event->accept();
        return;
    }

    if (event->key() == Qt::Key_Space && menu_->isVisible())
    {
        event->accept();
        return;
    }

    QMainWindow::keyPressEvent(event);
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == simulationWidget_ && event->type() == QEvent::KeyPress)
    {
        auto* keyEvent = static_cast<QKeyEvent*>(event);
        if (keyEvent->key() == Qt::Key_Escape)
        {
            close();
            keyEvent->accept();
            return true;
        }
        if (keyEvent->key() == Qt::Key_Space && menu_->isVisible())
        {
            keyEvent->accept();
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}
