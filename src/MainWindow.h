#pragma once

#include <QMainWindow>

class QEvent;
class QResizeEvent;
class QWidget;
class SimulationWidget;
class SimulationDataPanel;

class MainWindow final : public QMainWindow
{
public:
    explicit MainWindow(QWidget* parent = nullptr);

    SimulationWidget* simulationWidget() const;
    QWidget* mainMenu() const;
    QWidget* simulationDataPanel() const;

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    SimulationWidget* simulationWidget_;
    QWidget* menu_;
    SimulationDataPanel* dataPanel_;
};
