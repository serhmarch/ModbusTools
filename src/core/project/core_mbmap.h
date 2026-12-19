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
#ifndef CORE_MBMAP_H
#define CORE_MBMAP_H

#include <mbcore.h>

/*! \brief Helpers for device maps in the .mbmap format, version 2
    (https://github.com/nobrega8/mbmap-library, SPEC.md).

    \details A map is one JSON object describing one device model: connection
    defaults (protocol, port, serial settings, byte and word order) and the
    list of its registers (area, address, type, access, unit, ...).
    mbCoreBuilder reads the map and makes one port, one device and one data
    view from it, with one data view item per register; `bit` and `bits`
    become the item's bit offset and bit field length.

    This class only recognizes map files and converts single mbmap values
    to the matching ModbusTools settings.
 */
class MBTOOLS_EXPORT mbCoreMbMap
{
public:
    struct MBTOOLS_EXPORT Strings
    {
        const QString suffix;   ///< ".mbmap.json"
        const QString schema;   ///< URL of the JSON Schema of version 2, written as `$schema`
        Strings();
        static const Strings &instance();
    };

public:
    //! Returns true when \c file is named like a map (*.mbmap.json, any case)
    static bool isMapFile(const QString &file);
    
    // The converters below take the value of one mbmap key. When the value is
    // not one the spec allows they set *ok (if given) to false and return the
    // spec default of the key, or a fallback named below for required keys.
    // Values are case-sensitive, as the spec requires.

    // An mbmap integer (SPEC §2.1): a JSON integer, or a string holding a decimal
    // or `0x` hex number. Anything else (fractions, booleans, ...) is not an integer:
    // a fraction gives its truncated value, any other value gives 0.
    static qint64 toInt(const QJsonValue &v, bool *ok = nullptr);

    // Memory type of `area`: "coil", "discrete", "input" or "holding";
    // Memory_Unknown otherwise
    static Modbus::MemoryType toMemoryType(const QJsonValue &v, bool *ok = nullptr);

    // Protocol of `protocol`: "tcp", "rtu" or "tcp+rtu" (opened as TCP)
    static Modbus::ProtocolType toProtocolType(const QJsonValue &v, bool *ok = nullptr);

    // Baud rate of `baudrate`, e.g. 9600 or 115200; 9600 by default
    static int32_t toBaudRate(const QJsonValue &v, bool *ok = nullptr);

    // Data bits of `databits`: 7 or 8; 8 by default
    static int8_t toDataBits(const QJsonValue &v, bool *ok = nullptr);

    // Parity of `parity`: "N", "E" or "O"; "E" by default
    static Modbus::Parity toParity(const QJsonValue &v, bool *ok = nullptr);

    // Stop bits of `stopbits`: 1 or 2; 1 by default
    static Modbus::StopBits toStopBits(const QJsonValue &v, bool *ok = nullptr);

    // Format of `type`: "bool", "int16", "uint16", "int32", "uint32", "int64",
    // "uint64", "float32", "float64" or "string"; Dec16 otherwise
    static mb::Format toFormat(const QJsonValue &v, bool *ok = nullptr);

    // Byte swap of `byte_order`: "big" (no swap, default) or "little"
    static mb::SwapData toSwapData(const QJsonValue &v, bool *ok = nullptr);

    // Register order of `word_order`: "big" (first register is high word, default) or "little"
    static mb::RegisterOrder toRegisterOrder(const QJsonValue &v, bool *ok = nullptr);

    // Access of `access`: "R" (default), "W" or "RW"
    static mb::Access toAccess(const QJsonValue &v, bool *ok = nullptr);

    // Short text for register \c r: name, unit, `scale` and `offset`,
    // e.g. "Voltage [V] x0.1" (`scale_factor` is not shown)
    static QString describe(const QJsonObject &r);

public:
    // The converters below are the reverse of the ones above: they give the
    // mbmap value of a ModbusTools setting, or an empty string when the
    // setting has no mbmap equivalent (the key is then left out).

    // `area` of a memory type: "coil", "discrete", "input" or "holding"
    static QString fromMemoryType(Modbus::MemoryType memoryType);

    // `protocol`: "tcp" for TCP, "rtu" for RTU. ASCII, UDP and the RTU/ASCII over
    // TCP/UDP variants have no equivalent
    static QString fromProtocolType(Modbus::ProtocolType type);

    // `parity`: "N", "E" or "O" (space and mark parity have no equivalent)
    static QString fromParity(Modbus::Parity parity);

    // `type` of a data view item with \c format in \c memoryType. Coils and
    // discrete inputs are always "bool"; bit fields of a register are "uint16".
    // ByteArray has no equivalent.
    static QString fromFormat(mb::Format format, Modbus::MemoryType memoryType);

    // `byte_order`: "big" for SwapNo, "little" for SwapYes
    static QString fromSwapData(mb::SwapData swapData);

    // `word_order` of a 32-bit (or, with \c is64 set, a 64-bit) value. 32-bit values
    // only use the swap of the register pair, so R1R0R3R2 is "big" and R2R3R0R1 is
    // "little"; for 64-bit values these mixed orders have no equivalent.
    static QString fromRegisterOrder(mb::RegisterOrder order, bool is64 = false);

    // `access`: "R", "W" or "RW"
    static QString fromAccess(mb::Access access);

    // Text of map \c map as the spec recommends: UTF-8 without BOM, two-space
    // indent, keys in the order the spec lists them and one line per register
    static QByteArray toJson(const QJsonObject &map);
};

#endif // CORE_MBMAP_H
