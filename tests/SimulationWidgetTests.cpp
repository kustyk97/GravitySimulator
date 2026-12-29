#include "MainWindow.h"
#include "SimulationDataPanel.h"
#include "SimulationWidget.h"
#include "VectorInputWidget.h"

#include <QApplication>
#include <QFile>
#include <QImage>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollBar>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTimer>

#include <iostream>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace
{
constexpr int EXPECTED_DATA_TABLE_WIDTH = 560;
constexpr int EXPECTED_DATA_PANEL_LEFT_PADDING = 12;
constexpr int EXPECTED_DATA_PANEL_TOTAL_HORIZONTAL_PADDING = 24;
constexpr int ADDITIONAL_ROWS_FOR_SCROLL_TEST = 30;

void require(bool condition, const char* message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

void testStartupAndControls()
{
    MainWindow window;
    SimulationWidget* simulation = window.simulationWidget();
    require(simulation != nullptr, "The main window should contain the simulation widget.");
    QTimer* timer = simulation->findChild<QTimer*>();
    QPushButton* startButton = window.findChild<QPushButton*>("startSimulationButton");
    QPushButton* dataButton = window.findChild<QPushButton*>("simulationDataButton");
    QPushButton* loadButton = window.findChild<QPushButton*>("loadSimulationButton");
    QPushButton* saveButton = window.findChild<QPushButton*>("saveSimulationButton");
    QWidget* menu = window.mainMenu();
    window.setLoadPathProvider([] { return QString(); });
    window.setSavePathProvider([] { return QString(); });

    require(timer != nullptr, "The simulation timer should be owned by the widget.");
    require(menu != nullptr, "The main menu should be created.");
    require(startButton != nullptr, "The Start simulation control should be present.");
    require(dataButton != nullptr, "The Simulation data control should be present.");
    require(loadButton != nullptr, "The Load simulation control should be present.");
    require(saveButton != nullptr, "The Save simulation control should be present.");
    require(startButton->text() == "Start simulation", "The start control should have its semantic label.");
    require(dataButton->text() == "Simulation data", "The data control should have its semantic label.");
    require(loadButton->text() == "Load simulation", "The load control should have its semantic label.");
    require(saveButton->text() == "Save simulation", "The save control should have its semantic label.");
    require(!timer->isActive(), "The simulation should launch paused.");
    require(simulation->points().empty(), "The initial simulation should not load a default scenario.");

    window.show();
    QApplication::processEvents();
    require(menu->isVisible(), "The main menu should be visible at startup.");
    require(dataButton->isVisible(), "The Simulation data control should be visible.");
    require(loadButton->isVisible(), "The Load simulation control should be visible.");
    require(saveButton->isVisible(), "The Save simulation control should be visible.");

    QKeyEvent startEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(simulation, &startEvent);
    require(!timer->isActive(), "Space should not start the simulation while the menu is visible.");

    dataButton->click();
    loadButton->click();
    saveButton->click();
    require(menu->isVisible(), "The data, load, and save controls should remain inert.");
    require(!timer->isActive(), "The inert menu controls should not start the simulation.");

    startButton->click();
    require(timer->isActive(), "The Start simulation control should start the simulation.");
    require(!menu->isVisible(), "Starting the simulation should hide the main menu.");

    QKeyEvent pauseEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(simulation, &pauseEvent);
    require(!timer->isActive(), "Space should pause a running simulation after the menu is hidden.");

    QKeyEvent resumeEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(simulation, &resumeEvent);
    require(timer->isActive(), "Space should resume a paused simulation after the menu is hidden.");

    QKeyEvent closeEvent(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(simulation, &closeEvent);
    require(!window.isVisible(), "Escape should close the application.");
}

void testLoadAndSaveFileIntegration()
{
    QTemporaryDir temporaryDirectory;
    require(temporaryDirectory.isValid(), "A temporary directory should be available for serializer tests.");
    const QString filePath = temporaryDirectory.filePath("simulation.json");

    MainWindow window;
    SimulationWidget* simulation = window.simulationWidget();
    simulation->addPoint({12.5, {3.0, -4.0}, {0.25, -0.75}, "Saved planet"});

    auto* saveButton =
        window.findChild<QPushButton*>("saveSimulationButton");
    require(saveButton != nullptr, "The save simulation button should exist.");
    window.setSavePathProvider([filePath] { return filePath; });
    saveButton->click();
    require(QFile::exists(filePath), "Saving through MainWindow should create the JSON file.");

    simulation->clearPoints();
    require(simulation->points().empty(), "The test should clear the model before loading.");
    auto* loadButton =
        window.findChild<QPushButton*>("loadSimulationButton");
    require(loadButton != nullptr, "The load simulation button should exist.");
    window.setLoadPathProvider([filePath] { return filePath; });
    loadButton->click();

    require(simulation->points().size() == 1,
            "Loading through MainWindow should replace the active simulation points.");
    const MassPoint& loaded = simulation->points().front();
    require(loaded.name == "Saved planet" && loaded.mass == 12.5 &&
            loaded.position.x == 3.0 && loaded.position.y == -4.0 &&
            loaded.velocity.x == 0.25 && loaded.velocity.y == -0.75,
            "Loading through MainWindow should apply the deserialized point values.");

    auto* panel = qobject_cast<SimulationDataPanel*>(window.simulationDataPanel());
    require(panel != nullptr, "The data panel should be available after loading.");
    require(panel->tableWidget()->rowCount() == 1,
            "Loading should synchronize the data panel with loaded simulation points.");
}

void testCloseControl()
{
    MainWindow window;
    QPushButton* closeButton = window.findChild<QPushButton*>("closeAppButton");
    require(closeButton != nullptr, "The Close app control should be present.");
    require(closeButton->text() == "Close app", "The close control should have its semantic label.");

    window.show();
    QApplication::processEvents();
    closeButton->click();
    require(!window.isVisible(), "The Close app control should close the application.");
}

void testEscapeClosesMenu()
{
    MainWindow window;
    SimulationWidget* simulation = window.simulationWidget();
    window.show();
    QApplication::processEvents();

    QKeyEvent closeEvent(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(simulation, &closeEvent);
    require(!window.isVisible(), "Escape should close the application while the main menu is visible.");
}

void testCustomSimulationDataPanel()
{
    MainWindow window;
    window.show();
    QApplication::processEvents();

    QPushButton* dataButton = window.findChild<QPushButton*>("simulationDataButton");
    QWidget* panel = window.simulationDataPanel();
    QPushButton* addButton = window.findChild<QPushButton*>("addObjectButton");
    QPushButton* removeAllButton = window.findChild<QPushButton*>("removeAllObjectsButton");
    require(dataButton != nullptr && panel != nullptr, "The simulation data panel should be available.");
    require(addButton != nullptr && removeAllButton != nullptr,
            "The temporary simulation data footer controls should be available.");
    require(addButton->text() == "add new", "The add footer button should use the exact label.");
    require(removeAllButton->text() == "clear all", "The clear footer button should use the exact label.");
    QLabel* title = window.findChild<QLabel*>("simulationDataTitle");
    QWidget* footer = window.findChild<QWidget*>("simulationDataFooter");
    QTableWidget* table = window.findChild<QTableWidget*>("simulationDataTable");
    require(title != nullptr && title->text() == "Simulation data",
            "The panel should show the exact Simulation data title.");
    require(table != nullptr, "The panel should contain a table.");
    require(footer != nullptr, "The panel should contain a bottom footer.");
    require(table->columnCount() == 5, "The table should contain five columns.");
    require(table->horizontalHeaderItem(0)->text() == "Name" &&
            table->horizontalHeaderItem(1)->text() == "Mass" &&
            table->horizontalHeaderItem(2)->text() == "Position (x,y)" &&
            table->horizontalHeaderItem(3)->text() == "Velocity (x,y)" &&
            table->horizontalHeaderItem(4)->text().isEmpty(),
            "The table headers should identify vector components and leave the action column unnamed.");
    require(!panel->isVisible(), "The simulation data panel should start hidden.");

    SimulationWidget* simulation = window.simulationWidget();
    const std::vector<MassPoint> originalPoints = simulation->points();

    dataButton->click();
    QApplication::processEvents();
    require(panel->isVisible(), "Clicking Simulation data should show the right-side panel.");
    QWidget* menu = window.mainMenu();
    require(panel->geometry().x() == menu->geometry().width() &&
            panel->geometry().width() == window.width() - menu->geometry().width() &&
            panel->geometry().height() == window.height(),
            "The panel should fill exactly the free width and full height to the right of the menu.");
    require(table->width() == EXPECTED_DATA_TABLE_WIDTH &&
            table->geometry().x() >= EXPECTED_DATA_PANEL_LEFT_PADDING &&
            table->width() < panel->width() - EXPECTED_DATA_PANEL_TOTAL_HORIZONTAL_PADDING,
            "The table should have a compact fixed width and visible left padding.");
    require(title->geometry().top() >= 0 &&
            table->geometry().top() >= title->geometry().bottom() &&
            footer->geometry().bottom() <= panel->geometry().bottom() &&
            footer->geometry().top() >= table->geometry().bottom(),
            "The title, table, and footer should occupy the top, center, and bottom.");

    int addedId = 0;
    QString addedName;
    QString addedMass;
    QString addedPosition;
    QString addedVelocity;
    int editedId = 0;
    QString editedName;
    QString editedMass;
    QString editedPosition;
    QString editedVelocity;
    int removedId = 0;
    int clearCount = 0;
    auto* dataPanel = qobject_cast<SimulationDataPanel*>(panel);
    require(dataPanel != nullptr, "The simulation data panel should have its signal API.");
    QObject::connect(dataPanel, &SimulationDataPanel::rowAdded,
                     [&addedId, &addedName, &addedMass, &addedPosition, &addedVelocity]
                     (int id, const QString& name, const QString& mass,
                      const QString& position, const QString& velocity) {
        addedId = id;
        addedName = name;
        addedMass = mass;
        addedPosition = position;
        addedVelocity = velocity;
    });
    QObject::connect(dataPanel, &SimulationDataPanel::rowEdited,
                     [&editedId, &editedName, &editedMass, &editedPosition, &editedVelocity]
                     (int id, const QString& name, const QString& mass,
                      const QString& position, const QString& velocity) {
        editedId = id;
        editedName = name;
        editedMass = mass;
        editedPosition = position;
        editedVelocity = velocity;
    });
    QObject::connect(dataPanel, &SimulationDataPanel::rowRemoved,
                     [&removedId](int id) { removedId = id; });
    QObject::connect(dataPanel, &SimulationDataPanel::allRowsCleared,
                     [&clearCount]() { ++clearCount; });

    addButton->click();
    QApplication::processEvents();
    require(table->rowCount() == 1, "Add new should create one table row.");
    require(simulation->points().size() == originalPoints.size() + 1 &&
                simulation->points().back().name == "Object 1" &&
                simulation->points().back().mass == 1.0 &&
                simulation->points().back().position.x == 0.0 &&
                simulation->points().back().position.y == 0.0 &&
                simulation->points().back().velocity.x == 0.0 &&
                simulation->points().back().velocity.y == 0.0,
            "Adding a row should append its initial values to the active simulation.");
    require(addedId == 1 && addedName == "Object 1" && addedMass == "1" &&
            addedPosition == "(0, 0)" && addedVelocity == "(0, 0)",
            "Adding a row should emit its stable ID and initial field values.");
    auto* nameEdit = qobject_cast<QLineEdit*>(table->cellWidget(0, 0));
    auto* massEdit = qobject_cast<QLineEdit*>(table->cellWidget(0, 1));
    auto* positionInput = qobject_cast<VectorInputWidget*>(table->cellWidget(0, 2));
    auto* velocityInput = qobject_cast<VectorInputWidget*>(table->cellWidget(0, 3));
    auto* removeButton = qobject_cast<QPushButton*>(table->cellWidget(0, 4));
    require(nameEdit != nullptr && massEdit != nullptr &&
            positionInput != nullptr && velocityInput != nullptr,
            "Name and Mass should use line edits and vectors should use reusable vector-input widgets.");
    QLineEdit* positionX = positionInput->xLineEdit();
    QLineEdit* positionY = positionInput->yLineEdit();
    QLineEdit* velocityX = velocityInput->xLineEdit();
    QLineEdit* velocityY = velocityInput->yLineEdit();
    require(positionX != nullptr && positionY != nullptr &&
                velocityX != nullptr && velocityY != nullptr &&
                positionX->validator() != nullptr && positionY->validator() != nullptr &&
                velocityX->validator() != nullptr && velocityY->validator() != nullptr,
            "Each X and Y component should have a numeric validator.");
    require(nameEdit->objectName() == "objectName1" &&
            massEdit->objectName() == "objectMass1" && massEdit->text() == "1" &&
            positionInput->formattedValue() == "(0, 0)" &&
            velocityInput->formattedValue() == "(0, 0)" &&
            table->item(0, 0)->data(Qt::UserRole).toInt() == 1,
            "The row should keep its stable ID internally and show formatted coordinate fields.");
    const QList<QLabel*> vectorLabels = positionInput->findChildren<QLabel*>();
    require(vectorLabels.size() == 3 && vectorLabels[0]->text() == "(" &&
                vectorLabels[1]->text() == ", " && vectorLabels[2]->text() == ")",
            "Vector punctuation should be displayed by fixed, non-editable labels.");
    QString formattedSignalValue;
    QObject::connect(positionInput, &VectorInputWidget::formattedValueChanged,
                     [&formattedSignalValue](const QString& value) {
        formattedSignalValue = value;
    });
    require(removeButton != nullptr && removeButton->text() == "x",
            "The action cell should contain a lowercase x button.");

    const QString longCoordinate =
        "123456789012345678901234567890.123456789012345678901234567890";
    positionX->clear();
    QKeyEvent insertLongCoordinate(QEvent::KeyPress, Qt::Key_unknown,
                                   Qt::NoModifier, longCoordinate);
    QApplication::sendEvent(positionX, &insertLongCoordinate);
    const QString numericText = positionX->text();
    QKeyEvent insertNonNumeric(QEvent::KeyPress, Qt::Key_A, Qt::NoModifier, "a");
    QApplication::sendEvent(positionX, &insertNonNumeric);
    require(numericText == longCoordinate && positionX->text() == numericText,
            "The component validator should accept long numeric values and reject letters.");
    QKeyEvent insertNonNumericY(QEvent::KeyPress, Qt::Key_A, Qt::NoModifier, "a");
    QApplication::sendEvent(positionY, &insertNonNumericY);
    require(positionY->text() == "0",
            "The Y component validator should reject nonnumeric characters.");
    positionX->clear();
    QKeyEvent insertIntermediateSign(QEvent::KeyPress, Qt::Key_Minus,
                                     Qt::NoModifier, "-");
    QApplication::sendEvent(positionX, &insertIntermediateSign);
    require(positionX->text() == "-",
            "A signed numeric value should be editable through an intermediate sign-only state.");

    nameEdit->setText("Planet");
    massEdit->setText("25");
    positionX->setText("12.12345678901234567890");
    positionY->setText("-3");
    velocityX->setText("4");
    velocityY->setText("5");
    QApplication::processEvents();
    require(editedId == 1 && editedName == "Planet" && editedMass == "25" &&
            editedPosition == "(12.12345678901234567890, -3)" &&
            editedVelocity == "(4, 5)",
            "Editing fields should emit the ID and current field values.");
    require(positionInput->formattedValue() ==
                "(12.12345678901234567890, -3)" &&
                formattedSignalValue == positionInput->formattedValue(),
            "The vector value API and change signal should use the formatted coordinate string.");
    const MassPoint& editedPoint = simulation->points().back();
    require(editedPoint.name == "Planet" && editedPoint.mass == 25.0 &&
                editedPoint.position.x == QString("12.12345678901234567890").toDouble() &&
                editedPoint.position.y == -3.0 && editedPoint.velocity.x == 4.0 &&
                editedPoint.velocity.y == 5.0,
            "Valid row edits should update the corresponding active simulation point.");

    const MassPoint validPoint = editedPoint;
    massEdit->setText("-1");
    positionX->setText("-");
    QApplication::processEvents();
    require(simulation->points().back().name == validPoint.name &&
                simulation->points().back().mass == validPoint.mass &&
                simulation->points().back().position.x == validPoint.position.x &&
                simulation->points().back().position.y == validPoint.position.y &&
                simulation->points().back().velocity.x == validPoint.velocity.x &&
                simulation->points().back().velocity.y == validPoint.velocity.y,
            "Invalid mass and incomplete vector edits must leave the model point unchanged.");
    massEdit->setText("25");
    positionX->setText("12.12345678901234567890");
    QApplication::processEvents();
    require(simulation->points().back().mass == 25.0 &&
                simulation->points().back().position.x == validPoint.position.x,
            "Restoring valid text should synchronize the row without corrupting its mapping.");

    addButton->click();
    QApplication::processEvents();
    require(table->rowCount() == 2 &&
            qobject_cast<QLineEdit*>(table->cellWidget(1, 0))->objectName() == "objectName2" &&
            simulation->points().size() == originalPoints.size() + 2,
            "The next row should receive a new stable ID without displaying an ID column.");

    removeButton->click();
    QApplication::processEvents();
    require(table->rowCount() == 1 && removedId == 1 &&
                simulation->points().size() == originalPoints.size() + 1,
            "A lowercase x button should remove only its row and emit its ID.");
    auto* secondRemoveButton = qobject_cast<QPushButton*>(table->cellWidget(0, 4));
    require(secondRemoveButton != nullptr && secondRemoveButton->objectName() == "removeObject2",
            "Removing a preceding row should not change the remaining row's stable ID.");
    auto* remainingNameEdit = qobject_cast<QLineEdit*>(table->cellWidget(0, 0));
    auto* remainingMassEdit = qobject_cast<QLineEdit*>(table->cellWidget(0, 1));
    require(remainingNameEdit != nullptr && remainingMassEdit != nullptr,
            "The remaining row should retain editable cells after a preceding row is removed.");
    remainingNameEdit->setText("Remaining row");
    remainingMassEdit->setText("7");
    QApplication::processEvents();
    require(simulation->points().back().name == "Remaining row" &&
                simulation->points().back().mass == 7.0,
            "Editing after arbitrary row removal should update the correct stable-ID model point.");
    secondRemoveButton->click();
    QApplication::processEvents();
    require(table->rowCount() == 0 && removedId == 2 &&
                simulation->points().size() == originalPoints.size(),
            "The remaining row should still emit its own ID when removed.");

    removeAllButton->click();
    QApplication::processEvents();
    require(table->rowCount() == 0 && clearCount == 1,
            "Clear all should remove every row and emit once.");

    addButton->click();
    QApplication::processEvents();
    require(qobject_cast<QLineEdit*>(table->cellWidget(0, 0))->objectName() == "objectName3" &&
            table->item(0, 0)->data(Qt::UserRole).toInt() == 3,
            "IDs should remain stable and not be reused after removal or clearing.");
    require(simulation->points().size() == originalPoints.size() + 1,
            "A new row after removal should append one point to the active simulation.");

    for (int row = 0; row < ADDITIONAL_ROWS_FOR_SCROLL_TEST; ++row)
    {
        addButton->click();
    }
    QApplication::processEvents();
    require(table->rowCount() == ADDITIONAL_ROWS_FOR_SCROLL_TEST + 1 &&
            table->verticalScrollBar()->isVisible(),
            "The table should use vertical scrolling when many rows are present.");

    removeAllButton->click();
    QApplication::processEvents();
    require(table->rowCount() == 0 && clearCount == 2,
            "Clear all should remove every row even when the table is scrolled.");
    require(simulation->points().size() == originalPoints.size(),
            "Clear all should remove every UI-managed point but preserve the original simulation points.");
    for (std::size_t index = 0; index < originalPoints.size(); ++index)
    {
        require(simulation->points()[index].mass == originalPoints[index].mass &&
                    simulation->points()[index].position.x == originalPoints[index].position.x &&
                    simulation->points()[index].position.y == originalPoints[index].position.y &&
                    simulation->points()[index].velocity.x == originalPoints[index].velocity.x &&
                    simulation->points()[index].velocity.y == originalPoints[index].velocity.y &&
                    simulation->points()[index].name == originalPoints[index].name,
                "Clearing UI rows must preserve every original simulation point.");
    }

    dataButton->click();
    require(!panel->isVisible(), "Clicking Simulation data again should hide the panel.");
}

void testSimulationWidgetDoesNotOwnMenu()
{
    SimulationWidget widget;
    QWidget* menu = widget.findChild<QWidget*>("mainMenu");
    require(menu == nullptr, "SimulationWidget should not construct or own the main menu.");
}

void testPositiveMassRenderingRadii()
{
    require(SimulationWidget::radiusForMass(std::numeric_limits<double>::denorm_min()) > 0.0,
            "The smallest positive finite mass should have a positive rendering radius.");
    require(SimulationWidget::radiusForMass(1.0) > 0.0,
            "An ordinary positive mass should have a positive rendering radius.");
    require(SimulationWidget::radiusForMass(std::numeric_limits<double>::max()) > 0.0,
            "The largest finite mass should have a positive rendering radius.");
    require(SimulationWidget::radiusForMass(1.0) < SimulationWidget::radiusForMass(10.0) &&
                SimulationWidget::radiusForMass(10.0) < SimulationWidget::radiusForMass(100.0),
            "Increasing mass should increase the rendering radius.");
}

QImage renderWidget(SimulationWidget& widget)
{
    QImage image(widget.size(), QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    widget.render(&image);
    return image;
}

void testRandomPointColorsRemainStableAcrossFrames()
{
    SimulationWidget firstWidget;
    firstWidget.addPoint({1.0, {0.0, 0.0}, {0.0, 0.0}});
    firstWidget.resize(900, 700);
    const QImage firstFrame = renderWidget(firstWidget);
    const QImage repeatedFrame = renderWidget(firstWidget);
    require(firstFrame == repeatedFrame,
            "A mass point's randomly assigned color should remain stable across repaints.");

    SimulationWidget secondWidget;
    secondWidget.addPoint({1.0, {0.0, 0.0}, {0.0, 0.0}});
    secondWidget.resize(900, 700);
    require(firstFrame != renderWidget(secondWidget),
            "Newly initialized widgets should receive independently randomized point colors.");
}
}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    try
    {
        testStartupAndControls();
        testLoadAndSaveFileIntegration();
        testCloseControl();
        testEscapeClosesMenu();
        testCustomSimulationDataPanel();
        testSimulationWidgetDoesNotOwnMenu();
        testPositiveMassRenderingRadii();
        testRandomPointColorsRemainStableAcrossFrames();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Simulation widget test failed: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All simulation widget tests passed.\n";
    return 0;
}
