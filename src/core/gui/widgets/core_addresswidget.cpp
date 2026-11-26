#include "core_addresswidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>

#include <mbcore.h>

mbCoreAddressWidget::mbCoreAddressWidget(QWidget *parent) : QWidget(parent)
{
    m_cmbAdrType = new QComboBox(this);
    m_spAddress  = new SpinBox(this);

    m_lblBitOffset = new QLabel(tr("Bit"), this);
    m_spBitOffset = new QSpinBox(this);
    m_spBitOffset->setMinimum(0);
    m_spBitOffset->setMaximum(15);
    m_spBitOffset->setValue(0);
    
    m_lblBitFieldLength = new QLabel(tr("Len"), this);
    m_spBitFieldLength = new QSpinBox(this);
    m_spBitFieldLength->setMinimum(1);
    m_spBitFieldLength->setMaximum(16);
    m_spBitFieldLength->setValue(1);

    m_notation = mb::Address::Notation_Default;

    QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    sizePolicy.setHeightForWidth(m_cmbAdrType->sizePolicy().hasHeightForWidth());
    m_cmbAdrType->setSizePolicy(sizePolicy);
    m_cmbAdrType->setMinimumWidth(68);
    m_cmbAdrType->setMaximumSize(QSize(100, 16777215));

    m_cmbAdrType->addItem(mb::toModbusMemoryTypeString(Modbus::Memory_0x, m_notation));
    m_cmbAdrType->addItem(mb::toModbusMemoryTypeString(Modbus::Memory_1x, m_notation));
    m_cmbAdrType->addItem(mb::toModbusMemoryTypeString(Modbus::Memory_3x, m_notation));
    m_cmbAdrType->addItem(mb::toModbusMemoryTypeString(Modbus::Memory_4x, m_notation));

    m_spAddress->setMinimumWidth(70);
    setAddressNotation(m_notation);

    QHBoxLayout *layout = new QHBoxLayout();
    layout->setSpacing(1);
    layout->setContentsMargins(0,0,0,0);
    layout->addWidget(m_cmbAdrType);
    layout->addWidget(m_spAddress);
    layout->setStretch(0, 0);
    layout->setStretch(1, 1);

    QHBoxLayout *layoutBit = new QHBoxLayout();
    layoutBit->setSpacing(1);
    layoutBit->setContentsMargins(0,0,0,0);
    layoutBit->addWidget(m_lblBitOffset);
    layoutBit->addWidget(m_spBitOffset);
    layoutBit->addWidget(m_lblBitFieldLength);
    layoutBit->addWidget(m_spBitFieldLength);
    layoutBit->setStretch(0, 0);
    layoutBit->setStretch(1, 1);
    layoutBit->setStretch(2, 0);
    layoutBit->setStretch(3, 1);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->setSpacing(5);
    mainLayout->setContentsMargins(2,2,2,2);
    mainLayout->addLayout(layout);
    mainLayout->addLayout(layoutBit);
    setLayout(mainLayout);

    setBitVisible(false);

    connect(m_cmbAdrType, SIGNAL(currentIndexChanged(int)), this, SLOT(addressTypeIndexChanged(int)));
}

bool mbCoreAddressWidget::isEnabledAddressType() const
{
    return m_cmbAdrType->isEnabled();
}

void mbCoreAddressWidget::setEnabledAddressType(bool enable)
{
    m_cmbAdrType->setEnabled(enable);
}

bool mbCoreAddressWidget::isEnabledAddress() const
{
    return m_spAddress->isEnabled();
}

void mbCoreAddressWidget::setEnabledAddress(bool enable)
{
    m_spAddress->setEnabled(enable);
}

Modbus::MemoryType mbCoreAddressWidget::addressType() const
{
    switch (m_cmbAdrType->currentIndex())
    {
    case 0: return Modbus::Memory_0x;
    case 1: return Modbus::Memory_1x;
    case 2: return Modbus::Memory_3x;
    case 3: return Modbus::Memory_4x;
    default:
        return Modbus::Memory_4x;
    }

}

mb::Address mbCoreAddressWidget::getAddress() const
{
    mb::Address adr(addressType(), 0);
    switch (m_notation)
    {
    case mb::Address::Notation_IEC61131:
    case mb::Address::Notation_IEC61131Hex:
        adr.setOffset(static_cast<quint16>(m_spAddress->value()));
        break;
    default:
        adr.setNumber(static_cast<quint16>(m_spAddress->value()));
        break;
    }
    if (isBitOffsetEnabled())
        adr.setBitOffset(static_cast<quint8>(m_spBitOffset->value()));
    if (isBitFieldLengthEnabled())
        adr.setBitFieldLen(static_cast<quint8>(m_spBitFieldLength->value()));
    return adr;
}

void mbCoreAddressWidget::setAddress(const mb::Address &adr)
{
    setAddressType(adr.type());

    switch (m_notation)
    {
    case mb::Address::Notation_IEC61131:
    case mb::Address::Notation_IEC61131Hex:
        m_spAddress->setValue(adr.offset());
        break;
    default:
        m_spAddress->setValue(adr.number());
        break;
    }

    if (adr.isBitOffsetEnabled())
        m_spBitOffset->setValue(adr.bitOffset());
    if (adr.isBitFieldLenEnabled())
        m_spBitFieldLength->setValue(adr.bitFieldLen());
}

int mbCoreAddressWidget::bitOffset() const
{
    return m_spBitOffset->value();
}

void mbCoreAddressWidget::setBitOffset(int offset)
{
    m_spBitOffset->setValue(offset % 16);
}

int mbCoreAddressWidget::bitFieldLength() const
{
    return m_spBitFieldLength->value();
}

void mbCoreAddressWidget::setBitFieldLength(int len)
{
    m_spBitFieldLength->setValue(len);
}

bool mbCoreAddressWidget::isBitVisible() const
{
    return isBitOffsetVisible() || isBitFieldLengthVisible();
}

bool mbCoreAddressWidget::isBitOffsetVisible() const
{
    return m_spBitOffset->isVisible();
}

bool mbCoreAddressWidget::isBitFieldLengthVisible() const
{
    return m_spBitFieldLength->isVisible();
}

bool mbCoreAddressWidget::isBitOffsetEnabled() const
{
    return m_spBitOffset->isEnabled();
}

bool mbCoreAddressWidget::isBitFieldLengthEnabled() const
{
    return m_spBitFieldLength->isEnabled();
}

void mbCoreAddressWidget::setAddressNotation(int notation)
{
    m_notation = static_cast<mb::AddressNotation>(notation);
    m_cmbAdrType->setItemText(0, mb::toModbusMemoryTypeString(Modbus::Memory_0x, m_notation));
    m_cmbAdrType->setItemText(1, mb::toModbusMemoryTypeString(Modbus::Memory_1x, m_notation));
    m_cmbAdrType->setItemText(2, mb::toModbusMemoryTypeString(Modbus::Memory_3x, m_notation));
    m_cmbAdrType->setItemText(3, mb::toModbusMemoryTypeString(Modbus::Memory_4x, m_notation));
    switch (notation)
    {
    case mb::Address::Notation_IEC61131:
        m_spAddress->setMinimum(0);
        m_spAddress->setMaximum(USHRT_MAX);
        m_spAddress->setHex(false);
        break;
    case mb::Address::Notation_IEC61131Hex:
        m_spAddress->setMinimum(0);
        m_spAddress->setMaximum(USHRT_MAX);
        m_spAddress->setHex(true);
        break;
    case mb::Address::Notation_Modbus:
    case mb::Address::Notation_Default:
    default:
        m_spAddress->setMinimum(1);
        m_spAddress->setMaximum(USHRT_MAX+1);
        m_spAddress->setHex(false);
        break;
    }
}

void mbCoreAddressWidget::setAddressType(int type)
{
    switch (type)
    {
    case Modbus::Memory_0x:
        m_cmbAdrType->setCurrentIndex(0);
        break;
    case Modbus::Memory_1x:
        m_cmbAdrType->setCurrentIndex(1);
        break;
    case Modbus::Memory_3x:
        m_cmbAdrType->setCurrentIndex(2);
        break;
    case Modbus::Memory_4x:
    default:
        m_cmbAdrType->setCurrentIndex(3);
        break;
    }
}

void mbCoreAddressWidget::setBitVisible(bool visible)
{
    setBitOffsetVisible(visible);
    setBitFieldLengthVisible(visible);
}

void mbCoreAddressWidget::setBitOffsetVisible(bool visible)
{
    m_lblBitOffset->setVisible(visible);
    m_spBitOffset->setVisible(visible);
}

void mbCoreAddressWidget::setBitFieldLengthVisible(bool visible)
{
    m_lblBitFieldLength->setVisible(visible);
    m_spBitFieldLength->setVisible(visible);
}

void mbCoreAddressWidget::setBitOffsetEnabled(bool enable)
{
    m_spBitOffset->setEnabled(enable);
}

void mbCoreAddressWidget::setBitFieldLengthEnabled(bool enable)
{
    m_spBitFieldLength->setEnabled(enable);
}

void mbCoreAddressWidget::addressTypeIndexChanged(int index)
{
    switch (index)
    {
    case 0: Q_EMIT(addressTypeChanged(Modbus::Memory_0x)); break;
    case 1: Q_EMIT(addressTypeChanged(Modbus::Memory_1x)); break;
    case 2: Q_EMIT(addressTypeChanged(Modbus::Memory_3x)); break;
    case 3: Q_EMIT(addressTypeChanged(Modbus::Memory_4x)); break;
    }
}

mbCoreAddressWidget::SpinBox::SpinBox(QWidget *parent) : QSpinBox(parent)
{
    m_hex = false;
}

QString mbCoreAddressWidget::SpinBox::textFromValue(int value) const
{
    if (m_hex)
        return QString("%1").arg(value, 4, 16, QChar('0')).toUpper();
    return QSpinBox::textFromValue(value);
}

int mbCoreAddressWidget::SpinBox::valueFromText(const QString &text) const
{
    if (m_hex)
    {
        if (text.back() == mb::Strings::instance().IEC61131SuffixHex)
            return text.midRef(0, text.length()-1).toInt(nullptr, 16);
        else
            return text.toInt(nullptr, 16);
    }
    return QSpinBox::valueFromText(text);
}

void mbCoreAddressWidget::SpinBox::setHex(bool hex)
{
    if (m_hex != hex)
    {
        m_hex = hex;
        if (hex)
            setSuffix(mb::Strings::instance().IEC61131SuffixHex);
        else
            setSuffix(QString());
        this->update();
    }
}

QValidator::State mbCoreAddressWidget::SpinBox::validate(QString &input, int &pos) const
{
    if (m_hex)
    {
        QString text = input;
        if (text.back() == mb::Strings::instance().IEC61131SuffixHex)
            text.remove(text.length()-1, 1);
        bool ok;
        text.toUShort(&ok, 16); // Validate as hex
        return ok ? QValidator::Acceptable : QValidator::Invalid;
    }
    return QSpinBox::validate(input, pos);
}
