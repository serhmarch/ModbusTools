/*
    Modbus Tools

    Created: 2023
    Author: Serhii Marchuk, https://github.com/serhmarch

    Copyright (C) 2023  Serhii Marchuk

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.

*/
#include "core_global.h"

#include <QComboBox>
#include <QSpinBox>

#include <project/core_device.h>

namespace mb {

MBSETTINGS parseExtendedAttributesStr(const QString &str)
{
    MBSETTINGS res;
    QStringList lsPairs = str.split(QLatin1Char(';'));
    Q_FOREACH(QString sPair, lsPairs)
    {
        QStringList keyValue = sPair.split(QLatin1Char('='));
        if (keyValue.count() == 2)
        {
            QString key = keyValue.at(0).trimmed();
            QString value = keyValue.at(1).trimmed();
            res.insert(key, value);
        }
    }
    return res;
}

QVariantList availableBaudRate()
{
    QVariantList ls;
    Q_FOREACH(int32_t v, Modbus::availableBaudRate())
        ls.append(v);
    return ls;
}

QVariantList availableDataBits()
{
    QVariantList ls;
    Q_FOREACH(int8_t v, Modbus::availableDataBits())
        ls.append(v);
    return ls;
}

QVariantList availableParity()
{
    QVariantList ls;
    Q_FOREACH(Modbus::Parity v, Modbus::availableParity())
        ls.append(Modbus::toString(v));
    return ls;
}

QVariantList availableStopBits()
{
    QVariantList ls;
    Q_FOREACH(Modbus::StopBits v, Modbus::availableStopBits())
        ls.append(Modbus::toString(v));
    return ls;
}

QVariantList availableFlowControl()
{
    QVariantList ls;
    Q_FOREACH(Modbus::FlowControl v, Modbus::availableFlowControl())
        ls.append(Modbus::toString(v));
    return ls;
}

SwapData getSwapBytes(mbCoreDevice *device, SwapData swapBytes)
{
    if (swapBytes == mb::DefaultSwapData)
    {
        if (device && (device->swapBytes() != mb::DefaultSwapData))
            return device->swapBytes();
        return mbCoreDevice::Defaults::instance().swapBytes;
    }
    return swapBytes;
}

RegisterOrder getRegisterOrder(mbCoreDevice *device, RegisterOrder registerOrder)
{
    if (registerOrder == mb::DefaultRegisterOrder)
    {
        if (device && (device->registerOrder() != mb::DefaultRegisterOrder))
            return device->registerOrder();
        return mb::R0R1R2R3;
    }
    return registerOrder;
}

void fillProtocolTypeComboBox(QComboBox *cmb)
{
    cmb->addItem(Modbus::toString(Modbus::ASC    ));
    cmb->addItem(Modbus::toString(Modbus::RTU    ));
    cmb->addItem(Modbus::toString(Modbus::TCP    ));
    cmb->addItem(Modbus::toString(Modbus::UDP    ));
    cmb->addItem(Modbus::toString(Modbus::ASCvTCP));
    cmb->addItem(Modbus::toString(Modbus::RTUvTCP));
    cmb->addItem(Modbus::toString(Modbus::ASCvUDP));
    cmb->addItem(Modbus::toString(Modbus::RTUvUDP));
}

void fillDigitalFormatComboBox(QComboBox *cmb)
{
    QStringList ls = mb::enumDigitalFormatKeyList();
    for (int i = 1 ; i < ls.count(); i++) // pass 'DefaultDigitalFormat' for device
        cmb->addItem(QString(ls.at(i)));
}

void fillMeasureUnitComboBox(QComboBox *cmb)
{
    // Note: non-ASCII symbols are given as \u escapes to stay independent of source file encoding
    static const QStringList units =
    {
        QString(),                      // no unit
        // Ratio
        QStringLiteral("%"),
        QStringLiteral("ppm"),
        // Temperature
        QStringLiteral("°C"),      // °C
        QStringLiteral("°F"),      // °F
        QStringLiteral("K"),
        // Voltage
        QStringLiteral("mV"),
        QStringLiteral("V"),
        QStringLiteral("kV"),
        // Current
        QStringLiteral("µA"),      // µA
        QStringLiteral("mA"),
        QStringLiteral("A"),
        QStringLiteral("kA"),
        // Power
        QStringLiteral("W"),
        QStringLiteral("kW"),
        QStringLiteral("MW"),
        QStringLiteral("VA"),
        QStringLiteral("kVA"),
        QStringLiteral("var"),
        QStringLiteral("kvar"),
        // Energy
        QStringLiteral("Wh"),
        QStringLiteral("kWh"),
        QStringLiteral("MWh"),
        QStringLiteral("kvarh"),
        QStringLiteral("J"),
        QStringLiteral("kJ"),
        // Frequency, resistance
        QStringLiteral("Hz"),
        QStringLiteral("kHz"),
        QStringLiteral("Ω"),       // Ω
        QStringLiteral("kΩ"),      // kΩ
        // Pressure
        QStringLiteral("Pa"),
        QStringLiteral("kPa"),
        QStringLiteral("MPa"),
        QStringLiteral("mbar"),
        QStringLiteral("bar"),
        QStringLiteral("psi"),
        // Flow
        QStringLiteral("l/s"),
        QStringLiteral("l/min"),
        QStringLiteral("l/h"),
        QStringLiteral("m³/h"),    // m³/h
        QStringLiteral("kg/h"),
        QStringLiteral("t/h"),
        // Volume, mass
        QStringLiteral("l"),
        QStringLiteral("m³"),      // m³
        QStringLiteral("g"),
        QStringLiteral("kg"),
        QStringLiteral("t"),
        // Length, level, position
        QStringLiteral("mm"),
        QStringLiteral("cm"),
        QStringLiteral("m"),
        QStringLiteral("km"),
        // Speed, rotation
        QStringLiteral("m/s"),
        QStringLiteral("km/h"),
        QStringLiteral("rpm"),
        // Force, torque
        QStringLiteral("N"),
        QStringLiteral("kN"),
        QStringLiteral("N·m"),     // N·m
        // Time
        QStringLiteral("ms"),
        QStringLiteral("s"),
        QStringLiteral("min"),
        QStringLiteral("h"),
        // Environment, analytics
        QStringLiteral("%RH"),
        QStringLiteral("lx"),
        QStringLiteral("dB"),
        QStringLiteral("pH"),
        QStringLiteral("µS/cm"),   // µS/cm
        QStringLiteral("mg/l"),
    };

    cmb->setEditable(true);
    cmb->setInsertPolicy(QComboBox::NoInsert);
    cmb->addItems(units);
}

} // namespace mb
