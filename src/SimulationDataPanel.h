#pragma once

#include <QWidget>

class QTableWidget;

class SimulationDataPanel final : public QWidget
{
    Q_OBJECT

public:
    explicit SimulationDataPanel(QWidget* parent = nullptr);
    QTableWidget* tableWidget() const;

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

    QTableWidget* table_;
    int nextId_;
};
