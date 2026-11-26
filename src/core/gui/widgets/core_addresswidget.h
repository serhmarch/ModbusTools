#ifndef CORE_ADDRESSWIDGET_H
#define CORE_ADDRESSWIDGET_H

#include <QSpinBox>
#include <mbcore.h>

class QComboBox;
class QLabel;

class MBTOOLS_EXPORT mbCoreAddressWidget : public QWidget
{
    Q_OBJECT
public:
    mbCoreAddressWidget(QWidget *parent = nullptr);

public:
    bool isEnabledAddressType() const;
    void setEnabledAddressType(bool enable);
    bool isEnabledAddress() const;
    void setEnabledAddress(bool enable);
    mb::AddressNotation addressNotation() const { return m_notation; }
    Modbus::MemoryType addressType() const;
    mb::Address getAddress() const;
    void setAddress(const mb::Address &adr);
    int bitOffset() const;
    void setBitOffset(int offset);
    int bitFieldLength() const;
    void setBitFieldLength(int len);
    bool isBitVisible() const;
    bool isBitOffsetVisible() const;
    bool isBitFieldLengthVisible() const;
    bool isBitOffsetEnabled() const;
    bool isBitFieldLengthEnabled() const;

Q_SIGNALS:
    void addressTypeChanged(int type);

public Q_SLOTS:
    void setAddressNotation(int notation);
    void setAddressType(int type);
    void setBitVisible(bool visible);
    void setBitOffsetVisible(bool visible);
    void setBitFieldLengthVisible(bool visible);
    void setBitOffsetEnabled(bool enable);
    void setBitFieldLengthEnabled(bool enable);

private Q_SLOTS:
    void addressTypeIndexChanged(int index);

private:
    class SpinBox : public QSpinBox
    {
    public:
        explicit SpinBox(QWidget *parent = nullptr);
        QString textFromValue(int value) const override;
        int valueFromText(const QString &text) const override;
        QValidator::State validate(QString &input, int &pos) const override;

    public:
        inline bool isHex() const { return m_hex; }
        void setHex(bool hex);
    private:
        bool m_hex;
    };

private:
    QComboBox *m_cmbAdrType;
    SpinBox   *m_spAddress ;
    QLabel    *m_lblBitOffset;
    QSpinBox  *m_spBitOffset;
    QLabel    *m_lblBitFieldLength;
    QSpinBox  *m_spBitFieldLength;

private:
    mb::AddressNotation m_notation;
};

#endif // MBCOREADDRESSWIDGET_H
