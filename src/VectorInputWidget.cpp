#include "VectorInputWidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

namespace
{
const QRegularExpression COMPONENT_INPUT_PATTERN(
    QStringLiteral("(?:[+-]?(?:\\d+(?:\\.\\d*)?|\\.\\d+)(?:[eE][+-]?\\d+)?)?"));
}

VectorInputWidget::VectorInputWidget(const QString& x, const QString& y,
                                     QWidget* parent)
    : QWidget(parent),
      xLineEdit_(new QLineEdit(x, this)),
      yLineEdit_(new QLineEdit(y, this))
{
    setObjectName("vectorInputWidget");

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(new QLabel("(", this));
    layout->addWidget(xLineEdit_);
    layout->addWidget(new QLabel(", ", this));
    layout->addWidget(yLineEdit_);
    layout->addWidget(new QLabel(")", this));

    auto* validator = new QRegularExpressionValidator(
        COMPONENT_INPUT_PATTERN, this);
    xLineEdit_->setValidator(validator);
    yLineEdit_->setValidator(validator);

    connect(xLineEdit_, &QLineEdit::textChanged, this, [this] {
        emit formattedValueChanged(formattedValue());
    });
    connect(yLineEdit_, &QLineEdit::textChanged, this, [this] {
        emit formattedValueChanged(formattedValue());
    });
}

QString VectorInputWidget::formattedValue() const
{
    return QString("(%1, %2)").arg(xLineEdit_->text(), yLineEdit_->text());
}

QLineEdit* VectorInputWidget::xLineEdit() const
{
    return xLineEdit_;
}

QLineEdit* VectorInputWidget::yLineEdit() const
{
    return yLineEdit_;
}
