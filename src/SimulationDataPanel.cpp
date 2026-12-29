#include "SimulationDataPanel.h"
#include "VectorInputWidget.h"

#include <QColor>
#include <QFont>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSizePolicy>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

namespace
{
constexpr int DATA_PANEL_MARGIN = 12;
constexpr int DATA_PANEL_SPACING = 8;
constexpr int DATA_TITLE_FONT_SIZE = 20;
constexpr int DATA_TITLE_FONT_WEIGHT = 600;
constexpr int DATA_BUTTON_PADDING = 6;
constexpr int DATA_BUTTON_BORDER_RADIUS = 4;
constexpr int DATA_TABLE_WIDTH = 560;
constexpr int DATA_NAME_COLUMN_WIDTH = 120;
constexpr int DATA_MASS_COLUMN_WIDTH = 80;
constexpr int DATA_COORDINATE_COLUMN_WIDTH = 150;
constexpr int DATA_ACTION_COLUMN_WIDTH = 42;
constexpr int DATA_ROW_ID_ROLE = Qt::UserRole;

const QColor DATA_BACKGROUND_COLOR(12, 18, 32, 238);
const QColor DATA_TEXT_COLOR(242, 245, 250);
const QColor DATA_BUTTON_BACKGROUND_COLOR(28, 42, 64);
const QColor DATA_BUTTON_BORDER_COLOR(67, 85, 116);
const QColor DATA_BUTTON_HOVER_COLOR(42, 61, 89);

QString buildDataStyleSheet()
{
    return QString(
        "QWidget#simulationDataPanel { background-color: rgba(%1, %2, %3, %4); }"
        "QLabel { color: %5; }"
        "QPushButton { color: %5; background-color: %6; "
        "border: 1px solid %7; border-radius: %8px; padding: %9px; }"
        "QPushButton:hover { background-color: %10; }"
        "QTableWidget { background: transparent; color: %5; "
        "gridline-color: %7; }"
        "QTableWidget QLineEdit { color: %5; background-color: %6; "
        "border: 1px solid %7; }"
        "QHeaderView::section { color: %5; background-color: %6; "
        "border: 1px solid %7; }")
        .arg(DATA_BACKGROUND_COLOR.red()).arg(DATA_BACKGROUND_COLOR.green())
        .arg(DATA_BACKGROUND_COLOR.blue()).arg(DATA_BACKGROUND_COLOR.alpha())
        .arg(DATA_TEXT_COLOR.name())
        .arg(DATA_BUTTON_BACKGROUND_COLOR.name()).arg(DATA_BUTTON_BORDER_COLOR.name())
        .arg(DATA_BUTTON_BORDER_RADIUS).arg(DATA_BUTTON_PADDING)
        .arg(DATA_BUTTON_HOVER_COLOR.name());
}
}

SimulationDataPanel::SimulationDataPanel(QWidget* parent)
    : QWidget(parent),
      table_(nullptr),
      nextId_(1)
{
    setObjectName("simulationDataPanel");
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet(buildDataStyleSheet());

    auto* dataLayout = new QVBoxLayout(this);
    dataLayout->setContentsMargins(DATA_PANEL_MARGIN, DATA_PANEL_MARGIN,
                                   DATA_PANEL_MARGIN, DATA_PANEL_MARGIN);
    dataLayout->setSpacing(DATA_PANEL_SPACING);

    auto* title = new QLabel("Simulation data", this);
    title->setObjectName("simulationDataTitle");
    QFont titleFont = title->font();
    titleFont.setPointSize(DATA_TITLE_FONT_SIZE);
    titleFont.setWeight(QFont::Weight(DATA_TITLE_FONT_WEIGHT));
    title->setFont(titleFont);
    dataLayout->addWidget(title);

    table_ = new QTableWidget(this);
    table_->setObjectName("simulationDataTable");
    table_->setColumnCount(5);
    table_->setHorizontalHeaderLabels(
        {QString("Name"), QString("Mass"), QString("Position (x,y)"),
         QString("Velocity (x,y)"), QString()});
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->horizontalHeader()->setStretchLastSection(false);
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    table_->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table_->setColumnWidth(0, DATA_NAME_COLUMN_WIDTH);
    table_->setColumnWidth(1, DATA_MASS_COLUMN_WIDTH);
    table_->setColumnWidth(2, DATA_COORDINATE_COLUMN_WIDTH);
    table_->setColumnWidth(3, DATA_COORDINATE_COLUMN_WIDTH);
    table_->setColumnWidth(4, DATA_ACTION_COLUMN_WIDTH);
    table_->verticalHeader()->hide();
    table_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    table_->setFixedWidth(DATA_TABLE_WIDTH);
    dataLayout->addWidget(table_, 1, Qt::AlignLeft);

    auto* footer = new QWidget(this);
    footer->setObjectName("simulationDataFooter");
    auto* actionsLayout = new QHBoxLayout();
    footer->setLayout(actionsLayout);
    actionsLayout->setContentsMargins(0, 0, 0, 0);
    actionsLayout->setSpacing(DATA_PANEL_SPACING);
    auto* addButton = new QPushButton("add new", footer);
    addButton->setObjectName("addObjectButton");
    auto* removeAllButton = new QPushButton("clear all", footer);
    removeAllButton->setObjectName("removeAllObjectsButton");
    actionsLayout->addWidget(addButton);
    actionsLayout->addWidget(removeAllButton);
    actionsLayout->addStretch(1);
    dataLayout->addWidget(footer);

    connect(addButton, &QPushButton::clicked, this, &SimulationDataPanel::addRow);
    connect(removeAllButton, &QPushButton::clicked, this, &SimulationDataPanel::clearRows);
}

QTableWidget* SimulationDataPanel::tableWidget() const
{
    return table_;
}

void SimulationDataPanel::addRow()
{
    const int id = nextId_++;
    const QString name = QString("Object %1").arg(id);
    const QString mass = QString("1");
    const QString position = QString("(0, 0)");
    const QString velocity = QString("(0, 0)");
    const int row = table_->rowCount();
    table_->insertRow(row);

    auto* rowMetadata = new QTableWidgetItem();
    rowMetadata->setData(DATA_ROW_ID_ROLE, id);
    table_->setItem(row, 0, rowMetadata);

    auto* nameEdit = new QLineEdit(name, table_);
    auto* massEdit = new QLineEdit(mass, table_);
    auto* positionEdit = new VectorInputWidget("0", "0", table_);
    auto* velocityEdit = new VectorInputWidget("0", "0", table_);
    nameEdit->setObjectName(QString("objectName%1").arg(id));
    massEdit->setObjectName(QString("objectMass%1").arg(id));
    positionEdit->setObjectName(QString("objectPosition%1").arg(id));
    velocityEdit->setObjectName(QString("objectVelocity%1").arg(id));
    table_->setCellWidget(row, 0, nameEdit);
    table_->setCellWidget(row, 1, massEdit);
    table_->setCellWidget(row, 2, positionEdit);
    table_->setCellWidget(row, 3, velocityEdit);

    auto* removeButton = new QPushButton("x", table_);
    removeButton->setObjectName(QString("removeObject%1").arg(id));
    table_->setCellWidget(row, 4, removeButton);
    connect(removeButton, &QPushButton::clicked, this, [this, id] {
        for (int rowIndex = 0; rowIndex < table_->rowCount(); ++rowIndex)
        {
            const QTableWidgetItem* rowMetadata = table_->item(rowIndex, 0);
            if (rowMetadata != nullptr &&
                rowMetadata->data(DATA_ROW_ID_ROLE).toInt() == id)
            {
                removeRow(rowIndex);
                return;
            }
        }
    });

    auto emitEdited = [this, id, nameEdit, massEdit, positionEdit, velocityEdit] {
        emit rowEdited(id, nameEdit->text(), massEdit->text(),
                       positionEdit->formattedValue(),
                       velocityEdit->formattedValue());
    };
    connect(nameEdit, &QLineEdit::textChanged, this, emitEdited);
    connect(massEdit, &QLineEdit::textChanged, this, emitEdited);
    connect(positionEdit, &VectorInputWidget::formattedValueChanged, this,
            emitEdited);
    connect(velocityEdit, &VectorInputWidget::formattedValueChanged, this,
            emitEdited);

    emit rowAdded(id, name, mass, position, velocity);
}

void SimulationDataPanel::clearRows()
{
    table_->setRowCount(0);
    emit allRowsCleared();
}

void SimulationDataPanel::removeRow(int row)
{
    if (row < 0 || row >= table_->rowCount())
    {
        return;
    }
    const QTableWidgetItem* rowMetadata = table_->item(row, 0);
    if (rowMetadata == nullptr)
    {
        return;
    }
    const int id = rowMetadata->data(DATA_ROW_ID_ROLE).toInt();
    table_->removeRow(row);
    emit rowRemoved(id);
}
