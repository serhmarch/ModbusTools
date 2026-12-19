/*
    Modbus Tools

    Created: 2026
    Author: Afonso Nobrega, https://github.com/nobrega8

    Copyright (C) 2026  Afonso Nobrega

    Edited: 2026
    Editor: Serhii Marchuk (serhmarch), https://github.com/serhmarch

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
#include "core_mbmap.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "core_dataview.h"

mbCoreMbMap::Strings::Strings() :
    suffix(QStringLiteral(".mbmap.json")),
    schema(QStringLiteral("https://raw.githubusercontent.com/nobrega8/mbmap-library/main/schema/mbmap-2.schema.json"))
{
}

const mbCoreMbMap::Strings &mbCoreMbMap::Strings::instance()
{
    static const Strings s;
    return s;
}

bool mbCoreMbMap::isMapFile(const QString &file)
{
    return file.endsWith(Strings::instance().suffix, Qt::CaseInsensitive);
}

// "coil" (0x), "discrete" (1x), "input" (3x) or "holding" (4x); Memory_Unknown otherwise
Modbus::MemoryType mbCoreMbMap::toMemoryType(const QJsonValue &v, bool *ok)
{
    if (ok)
        *ok = true;
    QString area = v.toString();
    if (area == QStringLiteral("coil"))
        return Modbus::Memory_0x;
    if (area == QStringLiteral("discrete"))
        return Modbus::Memory_1x;
    if (area == QStringLiteral("input"))
        return Modbus::Memory_3x;
    if (area == QStringLiteral("holding"))
        return Modbus::Memory_4x;
    if (ok)
        *ok = false;
    return Modbus::Memory_Unknown;
}

// An mbmap integer (SPEC §2.1): a JSON integer, or a string holding a decimal
// or `0x` hex number. Anything else (fractions, booleans, ...) is not an integer:
// a fraction gives its truncated value, any other value gives 0.
qint64 mbCoreMbMap::toInt(const QJsonValue &v, bool *ok)
{
    if (v.isDouble())
    {
        double d = v.toDouble();
        qint64 i = static_cast<qint64>(d);
        if (ok)
            *ok = (static_cast<double>(i) == d);
        return i;
    }
    if (v.isString())
    {
        QString s = v.toString();
        if (s.startsWith(QStringLiteral("0x")) || s.startsWith(QStringLiteral("0X")))
            return s.mid(2).toLongLong(ok, 16);
        return s.toLongLong(ok, 10);
    }
    if (ok)
        *ok = false;
    return 0;
}

// "tcp", "rtu" or "tcp+rtu" (default). A device that speaks both is opened as TCP.
Modbus::ProtocolType mbCoreMbMap::toProtocolType(const QJsonValue &v, bool *ok)
{
    if (ok)
        *ok = true;
    QString protocol = v.toString();
    if (protocol == QStringLiteral("tcp") || protocol == QStringLiteral("tcp+rtu"))
        return Modbus::TCP;
    if (protocol == QStringLiteral("rtu"))
        return Modbus::RTU;
    if (ok)
        *ok = false;
    return Modbus::TCP;
}

// Any positive integer; 9600 by default
int32_t mbCoreMbMap::toBaudRate(const QJsonValue &v, bool *ok)
{
    bool okInner;
    qint64 baudRate = toInt(v, &okInner);
    okInner = okInner && (baudRate > 0) && (baudRate <= INT32_MAX);
    if (ok)
        *ok = okInner;
    return okInner ? static_cast<int32_t>(baudRate) : 9600;
}

// 7 or 8; 8 by default
int8_t mbCoreMbMap::toDataBits(const QJsonValue &v, bool *ok)
{
    bool okInner;
    qint64 dataBits = toInt(v, &okInner);
    okInner = okInner && (dataBits == 7 || dataBits == 8);
    if (ok)
        *ok = okInner;
    return okInner ? static_cast<int8_t>(dataBits) : 8;
}

// "N", "E" or "O"; "E" by default
Modbus::Parity mbCoreMbMap::toParity(const QJsonValue &v, bool *ok)
{
    if (ok)
        *ok = true;
    QString parity = v.toString();
    if (parity == QStringLiteral("N"))
        return Modbus::NoParity;
    if (parity == QStringLiteral("E"))
        return Modbus::EvenParity;
    if (parity == QStringLiteral("O"))
        return Modbus::OddParity;
    if (ok)
        *ok = false;
    return Modbus::EvenParity;
}

// 1 or 2; 1 by default
Modbus::StopBits mbCoreMbMap::toStopBits(const QJsonValue &v, bool *ok)
{
    bool okInner;
    qint64 stopBits = toInt(v, &okInner);
    if (ok)
        *ok = true;
    if (okInner)
    {
        if (stopBits == 1)
            return Modbus::OneStop;
        if (stopBits == 2)
            return Modbus::TwoStop;
    }
    if (ok)
        *ok = false;
    return Modbus::OneStop;
}

// "bool" is one bit: a coil, a discrete input, or the `bit` of a register
mb::Format mbCoreMbMap::toFormat(const QJsonValue &v, bool *ok)
{
    static const QHash<QString, mb::Format> formats = {
        { QStringLiteral("bool")   , mb::Bit    },
        { QStringLiteral("int16")  , mb::Dec16  },
        { QStringLiteral("uint16") , mb::UDec16 },
        { QStringLiteral("int32")  , mb::Dec32  },
        { QStringLiteral("uint32") , mb::UDec32 },
        { QStringLiteral("int64")  , mb::Dec64  },
        { QStringLiteral("uint64") , mb::UDec64 },
        { QStringLiteral("float32"), mb::Float  },
        { QStringLiteral("float64"), mb::Double },
        { QStringLiteral("string") , mb::String }
    };
    QString type = v.toString();
    auto it = formats.find(type);
    if (it == formats.end())
    {
        if (ok)
            *ok = false;
        return mb::Dec16;
    }
    if (ok)
        *ok = true;
    return it.value();
}

// "big" (default) or "little": the order of the two bytes inside each register.
// Registers are held in host order, so "big" (the Modbus wire order) needs no swap.
mb::SwapData mbCoreMbMap::toSwapData(const QJsonValue &v, bool *ok)
{
    if (ok)
        *ok = true;
    QString order = v.toString();
    if (order == QStringLiteral("big"))
        return mb::SwapNo;
    if (order == QStringLiteral("little"))
        return mb::SwapYes;
    if (ok)
        *ok = false;
    return mb::SwapNo;
}

// "big" (default) or "little": whether the first register holds the high word.
// R0R1R2R3 keeps R0 as the lowest word, so "big" reverses the registers. For
// 64-bit values "little" reverses all four registers as a whole (SPEC §6).
mb::RegisterOrder mbCoreMbMap::toRegisterOrder(const QJsonValue &v, bool *ok)
{
    if (ok)
        *ok = true;
    QString order = v.toString();
    if (order == QStringLiteral("big"))
        return mb::R3R2R1R0;
    if (order == QStringLiteral("little"))
        return mb::R0R1R2R3;
    if (ok)
        *ok = false;
    return mb::R3R2R1R0;
}

// "R" (default), "W" or "RW", uppercase
mb::Access mbCoreMbMap::toAccess(const QJsonValue &v, bool *ok)
{
    if (ok)
        *ok = true;
    QString access = v.toString();
    if (access == QStringLiteral("R"))
        return mb::Read;
    if (access == QStringLiteral("W"))
        return mb::Write;
    if (access == QStringLiteral("RW"))
        return mb::ReadWrite;
    if (ok)
        *ok = false;
    return mb::Read;
}

// Name, unit, `scale` and `offset` of a register, e.g. "Voltage [V] x0.1"
QString mbCoreMbMap::describe(const QJsonObject &r)
{
    QString text = r.value(QStringLiteral("name")).toString();
    QString unit = r.value(QStringLiteral("unit")).toString();
    if (!unit.isEmpty())
        text += QStringLiteral(" [%1]").arg(unit);
    double scale = r.value(QStringLiteral("scale")).toDouble(1);
    if (scale != 1)
        text += QStringLiteral(" x%1").arg(scale);
    double offset = r.value(QStringLiteral("offset")).toDouble(0);
    if (offset != 0)
        text += QStringLiteral(" %1%2").arg(offset > 0 ? QStringLiteral("+") : QString()).arg(offset);
    return text;
}

QString mbCoreMbMap::fromMemoryType(Modbus::MemoryType memoryType)
{
    switch (memoryType)
    {
    case Modbus::Memory_0x: return QStringLiteral("coil");
    case Modbus::Memory_1x: return QStringLiteral("discrete");
    case Modbus::Memory_3x: return QStringLiteral("input");
    case Modbus::Memory_4x: return QStringLiteral("holding");
    default:                return QString();
    }
}

QString mbCoreMbMap::fromProtocolType(Modbus::ProtocolType type)
{
    switch (type)
    {
    case Modbus::TCP: return QStringLiteral("tcp");
    case Modbus::RTU: return QStringLiteral("rtu");
    default:          return QString();
    }
}

QString mbCoreMbMap::fromParity(Modbus::Parity parity)
{
    switch (parity)
    {
    case Modbus::NoParity:   return QStringLiteral("N");
    case Modbus::EvenParity: return QStringLiteral("E");
    case Modbus::OddParity:  return QStringLiteral("O");
    default:                 return QString();
    }
}

QString mbCoreMbMap::fromFormat(mb::Format format, Modbus::MemoryType memoryType)
{
    if ((memoryType == Modbus::Memory_0x) || (memoryType == Modbus::Memory_1x))
        return QStringLiteral("bool");
    switch (format)
    {
    case mb::Bit:
        return QStringLiteral("bool");
    case mb::BinBits:
    case mb::OctBits:
    case mb::DecBits:
    case mb::HexBits:
    case mb::Bin16:
    case mb::Oct16:
    case mb::UDec16:
    case mb::Hex16:
        return QStringLiteral("uint16");
    case mb::Dec16:
        return QStringLiteral("int16");
    case mb::Bin32:
    case mb::Oct32:
    case mb::UDec32:
    case mb::Hex32:
        return QStringLiteral("uint32");
    case mb::Dec32:
        return QStringLiteral("int32");
    case mb::Bin64:
    case mb::Oct64:
    case mb::UDec64:
    case mb::Hex64:
        return QStringLiteral("uint64");
    case mb::Dec64:
        return QStringLiteral("int64");
    case mb::Float:
        return QStringLiteral("float32");
    case mb::Double:
        return QStringLiteral("float64");
    case mb::String:
        return QStringLiteral("string");
    default:
        return QString();
    }
}

QString mbCoreMbMap::fromSwapData(mb::SwapData swapData)
{
    switch (swapData)
    {
    case mb::SwapNo:  return QStringLiteral("big");
    case mb::SwapYes: return QStringLiteral("little");
    default:          return QString();
    }
}

QString mbCoreMbMap::fromRegisterOrder(mb::RegisterOrder order, bool is64)
{
    switch (order)
    {
    case mb::R3R2R1R0: return QStringLiteral("big");
    case mb::R0R1R2R3: return QStringLiteral("little");
    case mb::R1R0R3R2: return is64 ? QString() : QStringLiteral("big");
    case mb::R2R3R0R1: return is64 ? QString() : QStringLiteral("little");
    default:           return QString();
    }
}

QString mbCoreMbMap::fromAccess(mb::Access access)
{
    switch (access)
    {
    case mb::Read:      return QStringLiteral("R");
    case mb::Write:     return QStringLiteral("W");
    case mb::ReadWrite: return QStringLiteral("RW");
    default:            return QString();
    }
}

// One JSON value on one line, e.g. `"text"`, `12` or `["a","b"]`
static QByteArray jsonText(const QJsonValue &v)
{
    // QJsonDocument only holds an array or an object: wrap the value in an array
    QByteArray s = QJsonDocument(QJsonArray{v}).toJson(QJsonDocument::Compact);
    return s.mid(1, s.size() - 2);
}

// Keys of `obj`: the ones in `order` first, in that order, then the others
static QStringList orderedKeys(const QJsonObject &obj, const QStringList &order)
{
    QStringList keys;
    for (const QString &key : order)
    {
        if (obj.contains(key))
            keys.append(key);
    }
    const QStringList objKeys = obj.keys();
    for (const QString &key : objKeys)
    {
        if (!order.contains(key))
            keys.append(key);
    }
    return keys;
}

QByteArray mbCoreMbMap::toJson(const QJsonObject &map)
{
    // Keys in the order of the spec tables (SPEC §3 and §4), `$schema` first
    static const QStringList topOrder = {
        QStringLiteral("$schema"),
        QStringLiteral("mbmap"), QStringLiteral("vendor"), QStringLiteral("model"),
        QStringLiteral("models"), QStringLiteral("vendor_website"), QStringLiteral("description"),
        QStringLiteral("revision"), QStringLiteral("revised"), QStringLiteral("firmware"),
        QStringLiteral("firmware_min"), QStringLiteral("firmware_max"), QStringLiteral("source"),
        QStringLiteral("sources"), QStringLiteral("notes"), QStringLiteral("protocol"),
        QStringLiteral("unit_id"), QStringLiteral("port"), QStringLiteral("baudrate"),
        QStringLiteral("parity"), QStringLiteral("databits"), QStringLiteral("stopbits"),
        QStringLiteral("byte_order"), QStringLiteral("word_order"), QStringLiteral("address_base"),
        QStringLiteral("max_read_registers"), QStringLiteral("max_read_bits"), QStringLiteral("enums"),
        QStringLiteral("sentinels"), QStringLiteral("identify"), QStringLiteral("function_reads"),
        QStringLiteral("registers")
    };
    static const QStringList registerOrder = {
        QStringLiteral("name"), QStringLiteral("group"), QStringLiteral("area"),
        QStringLiteral("address"), QStringLiteral("type"), QStringLiteral("length"),
        QStringLiteral("bit"), QStringLiteral("bits"), QStringLiteral("scale"),
        QStringLiteral("scale_factor"), QStringLiteral("offset"), QStringLiteral("unit"),
        QStringLiteral("access"), QStringLiteral("byte_order"), QStringLiteral("word_order"),
        QStringLiteral("write_min"), QStringLiteral("write_max"), QStringLiteral("enum"),
        QStringLiteral("reference"), QStringLiteral("firmware_min"), QStringLiteral("firmware_max"),
        QStringLiteral("role"), QStringLiteral("read_alone"), QStringLiteral("read_group"),
        QStringLiteral("parts"), QStringLiteral("description"), QStringLiteral("comment")
    };
    const QString registersKey = QStringLiteral("registers");

    QByteArray out("{\n");
    const QStringList keys = orderedKeys(map, topOrder);
    for (int i = 0; i < keys.count(); ++i)
    {
        const QString &key = keys.at(i);
        const QJsonValue v = map.value(key);
        out += "  " + jsonText(key) + ": ";
        if ((key == registersKey) && v.isArray() && !v.toArray().isEmpty())
        {
            // One line per register
            const QJsonArray registers = v.toArray();
            out += "[\n";
            for (int r = 0; r < registers.count(); ++r)
            {
                const QJsonObject reg = registers.at(r).toObject();
                const QStringList regKeys = orderedKeys(reg, registerOrder);
                out += "    {";
                for (int k = 0; k < regKeys.count(); ++k)
                {
                    if (k > 0)
                        out += ", ";
                    out += jsonText(regKeys.at(k)) + ": " + jsonText(reg.value(regKeys.at(k)));
                }
                out += (r < registers.count() - 1) ? "},\n" : "}\n";
            }
            out += "  ]";
        }
        else
            out += jsonText(v);
        out += (i < keys.count() - 1) ? ",\n" : "\n";
    }
    out += "}\n";
    return out;
}
