#pragma once

#include "Simulation.h"

#include <QWidget>

#include <cstddef>
#include <map>

class QTableWidget;

class SimulationDataPanel final : public QWidget
{
    Q_OBJECT

public:
    SimulationDataPanel(Simulation& simulation, QWidget* parent = nullptr);
    QTableWidget* tableWidget() const;
    void synchronizeWithLoadedPoints(const std::vector<MassPoint>& points);

signals:
    void rowAdded(int id, const QString& name, const QString& mass,
                  const QString& position, const QString& velocity);
    void rowEdited(int id, const QString& name, const QString& mass,
                   const QString& position, const QString& velocity);
    void rowRemoved(int id);
    void allRowsCleared();

private:
    void addRow();
    void clearRows();
    void removeRow(int row);
    void synchronizeAddedRow(int id, const QString& name, const QString& mass,
                             const QString& position, const QString& velocity);
    void synchronizeEditedRow(int id, const QString& name, const QString& mass,
                              const QString& position, const QString& velocity);
    void synchronizeRemovedRow(int id);
    void synchronizeClearedRows();

    Simulation& simulation_;
    QTableWidget* table_;
    int nextId_;
    std::map<int, std::size_t> simulationIndices_;
    bool suppressModelSynchronization_;
};
