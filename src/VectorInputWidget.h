#pragma once

#include <QString>
#include <QWidget>

class QLineEdit;

class VectorInputWidget final : public QWidget
{
    Q_OBJECT

public:
    explicit VectorInputWidget(const QString& x, const QString& y,
                               QWidget* parent = nullptr);

    QString formattedValue() const;
    QLineEdit* xLineEdit() const;
    QLineEdit* yLineEdit() const;

signals:
    void formattedValueChanged(const QString& value);

private:
    QLineEdit* xLineEdit_;
    QLineEdit* yLineEdit_;
};
