#pragma once

#include <QMainWindow>
#include <QString>

#include <functional>

class QEvent;
class QResizeEvent;
class QWidget;
class SimulationWidget;
class SimulationDataPanel;

class MainWindow final : public QMainWindow
{
public:
    using PathProvider = std::function<QString()>;

    explicit MainWindow(QWidget* parent = nullptr);

    SimulationWidget* simulationWidget() const;
    QWidget* mainMenu() const;
    QWidget* simulationDataPanel() const;
    void setLoadPathProvider(PathProvider provider);
    void setSavePathProvider(PathProvider provider);
    void loadSimulationFromFile(const QString& filePath);
    void saveSimulationToFile(const QString& filePath);

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    SimulationWidget* simulationWidget_;
    QWidget* menu_;
    SimulationDataPanel* dataPanel_;
    PathProvider loadPathProvider_;
    PathProvider savePathProvider_;
};
