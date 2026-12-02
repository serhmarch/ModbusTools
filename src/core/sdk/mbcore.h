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
#ifndef MBCORE_H
#define MBCORE_H

#include "mbcore_config.h"

/*
   MBTOOLS_VERSION is (major << 16) + (minor << 8) + patch.
*/
#define MBTOOLS_VERSION ((MBTOOLS_VERSION_MAJOR<<16)|(MBTOOLS_VERSION_MINOR<<8)|(MBTOOLS_VERSION_PATCH))

/*
   MB_VERSION_STR "major.minor.patch"
*/
#define MBTOOLS_VERSION_STR_HELPER(major,minor,patch) #major"."#minor"."#patch
#define MBTOOLS_VERSION_STR_MAKE(major,minor,patch) MBTOOLS_VERSION_STR_HELPER(major,minor,patch)
#define MBTOOLS_VERSION_STR MBTOOLS_VERSION_STR_MAKE(MBTOOLS_VERSION_MAJOR,MBTOOLS_VERSION_MINOR,MBTOOLS_VERSION_PATCH)

#define MBTOOLS_VENDOR_NAME "serhmarch"
#define MBTOOLS_VENDOR_URL "https://github.com/serhmarch"

#define MBTOOLS_PRODUCT_CODE MBTOOLS_VERSION_STR

#include <stdint.h>
#include <typeinfo>

#include <QMetaEnum>
#include <QString>
#include <QHash>
#include <QMap>
#include <QVector>
#include <QByteArray>
#include <QVariant>
#include <QAtomicInt>

#if defined(MBTOOLS_EXPORTS) && defined(Q_DECL_EXPORT)
#define MBTOOLS_EXPORT Q_DECL_EXPORT
#elif defined(Q_DECL_IMPORT)
#define MBTOOLS_EXPORT Q_DECL_IMPORT
#else
#define MBTOOLS_EXPORT
#endif

#define MBTOOLS_RAND_MAX RAND_MAX

#include <ModbusQt.h>

#include "mbcore_sharedpointer.h"

#define MBTOOLS_MEMORY_MAX_COUNT 65536
#define MBTOOLS_MEMORY_SIZEOF ((MBTOOLS_MEMORY_MAX_COUNT)*2)

extern QString MBTOOLS_VERSION_QSTRING;


typedef QHash<QString, QVariant> MBSETTINGS;
typedef QMap<int, QVariant> MBPARAMS;

namespace mb
{
Q_NAMESPACE

MBTOOLS_EXPORT int rand();

typedef QAtomicInt RefCount_t;

#define MB_REF_COUNTING                                                     \
public:                                                                     \
    inline void incRef() { m_refCount++; }                                  \
    inline void decRef() { m_refCount--; if (m_refCount < 1) delete this; } \
private:                                                                    \
    mb::RefCount_t m_refCount;                                              \

typedef qint64 Timestamp_t;

template <class EnumType>
inline QMetaEnum metaEnum()
{
    return QMetaEnum::fromType<EnumType>();
}

// Access meta enumeration object of a qobject
template <class QObjectType>
inline const QMetaEnum metaEnum(const char* name)
{
    const int e_index = QObjectType::staticMetaObject.indexOfProperty(name);
    Q_ASSERT(e_index != -1);
    return QObjectType::staticMetaObject.property(e_index).enumerator();
}

template <class EnumType>
inline QStringList enumKeyList()
{
    const QMetaEnum e = QMetaEnum::fromType<EnumType>();
    QStringList keyList;
    for (int i = 0; i < e.keyCount(); i++)
        keyList.append(e.key(i));
    return keyList;
}


// Convert key to value for a given QMetaEnum
template <class EnumType>
inline EnumType enumValue(const QMetaEnum &metaEnum, const char* key)
{
    int val = metaEnum.keyToValue(key);
    if (val == -1)
        val = metaEnum.value(0);
    return static_cast<EnumType>(val);
}

template <class EnumType>
inline EnumType enumValue(const char* key)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return enumValue<EnumType>(me, key);
}

// Convert key to value for enumeration by name
template <class QObjectType, class EnumType>
inline EnumType enumValue(const char* enumName, const char* key)
{
    const QMetaEnum me = metaEnum<QObjectType>(enumName);
    return enumValue<EnumType>(me, key);
}

template <class EnumType>
inline EnumType enumValueByIndex(int index)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return static_cast<EnumType>(me.value(index));
}

// Convert keys to value for a given QMetaEnum
template <class EnumType>
inline EnumType enumValues(const QMetaEnum &metaEnum, const char* keys)
{
    int val = metaEnum.keysToValue(keys);
    if (val == -1)
        val = 0;
    return static_cast<EnumType>(QFlag(val));
}

// Convert value to key for a given QMetaEnum
inline QString enumKey(const QMetaEnum &metaEnum, int value)
{
    return metaEnum.valueToKey(value);
}

template <class EnumType>
inline QString enumKey(int value)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return enumKey(me, value);
}

template <class EnumType>
inline QString enumKey(EnumType value)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return enumKey(me, value);
}

// Convert value to key for enumeration by name
template <class QObjectType>
inline QString enumKey(const char* enumName, int value)
{
    const QMetaEnum me = metaEnum<QObjectType>(enumName);
    return enumKey(me, value);
}

template <class EnumType>
inline QString enumKeyByIndex(int index)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return me.key(index);
}

// Convert value to keys for a given QMetaEnum
inline QString enumKeys(const QMetaEnum &metaEnum, int value)
{
    return metaEnum.valueToKeys(value);
}

template <class EnumType>
inline QString enumKeys(int value)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return enumKeys(me, value);
}

// Convert value to keys for enumeration by name
template <class QObjectType>
inline QString enumKeys(const char* enumName, int value)
{
    const QMetaEnum me = metaEnum<QObjectType>(enumName);
    return enumKeys(me, value);
}

// Convert value to const char* key for type
template <class EnumType>
inline const char* enumKeyType(int value)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return me.valueToKey(value);
}

// Convert value to QString key for type
template <class EnumType>
inline QString enumKeyTypeStr(int value)
{
    return QString(enumKeyType<EnumType>(value));
}

// Convert key to value for enumeration by char key
template <class EnumType>
inline EnumType enumValueType(const char* key, bool* ok = nullptr)
{
    const QMetaEnum me = metaEnum<EnumType>();
    return static_cast<EnumType>(me.keyToValue(key, ok));
}

// Convert key to value for enumeration by QString key
template <class EnumType>
inline EnumType enumValueType(const QString& key, bool* ok = nullptr)
{
    return enumValueType<EnumType>(key.toLatin1().constData(), ok);
}

// Convert key to value for enumeration by QString key
template <class EnumType>
inline EnumType enumValueTypeStr(const QString& key, bool* ok = nullptr)
{
    return enumValueType<EnumType>(key.toLatin1().constData(), ok);
}

// Convert value for enumeration by QVariant (int - value, string - key
template <class EnumType>
inline EnumType enumValue(const QVariant& value, bool *ok)
{
    bool okInner;
    int v = value.toInt(&okInner);
    if (okInner)
    {
        const QMetaEnum me = metaEnum<EnumType>();
        if (me.valueToKey(v)) // check value exists
        {
            if (ok)
                *ok = true;
            return static_cast<EnumType>(v);
        }
        if (ok)
            *ok = false;
        return static_cast<EnumType>(-1);
    }
    return enumValueType<EnumType>(value.toString(), ok);
}

template <class EnumType>
inline EnumType enumValue(const QVariant& value, EnumType defaultValue)
{
    bool okInner;
    EnumType v = enumValue<EnumType>(value, &okInner);
    if (okInner)
        return v;
    return defaultValue;
}

template <class EnumType>
inline EnumType enumValue(const QVariant& value)
{
    return enumValue<EnumType>(value, nullptr);
}

#define MB_ENUM_DECL_EXPORT(type)                                           \
MBTOOLS_EXPORT int enum##type##KeyCount();                                       \
MBTOOLS_EXPORT QStringList enum##type##KeyList();                                \
MBTOOLS_EXPORT QString enum##type##Key(type value);                              \
MBTOOLS_EXPORT QString enum##type##KeyByIndex(int index);                        \
MBTOOLS_EXPORT QString enum##type##Keys(int value);                              \
MBTOOLS_EXPORT type enum##type##Value(const QString& key, bool* ok = nullptr);   \
MBTOOLS_EXPORT type enum##type##Value(const QVariant& value, bool* ok = nullptr);\
MBTOOLS_EXPORT type enum##type##Value(const QVariant& value, type defaultValue); \
MBTOOLS_EXPORT type enum##type##ValueByIndex(int index);

enum StatusCode
{
    Status_Mb             = 0x80000000,
    Status_MbStopped      = Status_Mb | 1,
    Status_MbInitializing = Status_Mb | 2,
    Status_MbDisabled     = Status_Mb | 3
    // next values is Modbus::StatusCode-s except Status_Processing
};

enum LogFlag
{
    Log_Error       = 0x00000001,
    Log_Warning     = 0x00000002,
    Log_Info        = 0x00000004,
    Log_Tx          = 0x00000008,
    Log_Rx          = 0x00000010,
    Log_Debug       = 0x00000020,
    // ---- Qt Message Flags ----
    Log_QtFatal     = 0x08000000,
    Log_QtCritical  = 0x10000000,
    Log_QtWarning   = 0x20000000,
    Log_QtDebug     = 0x40000000,
    Log_QtInfo      = 0x80000000,
};
Q_DECLARE_FLAGS(LogFlags, LogFlag)
Q_DECLARE_OPERATORS_FOR_FLAGS(LogFlags)
Q_FLAG_NS(LogFlags)

enum DataType
{
    Bool,
    Int8,
    UInt8,
    Int16,
    UInt16,
    Int32,
    UInt32,
    Int64,
    UInt64,
    Float32,
    Double64
};
Q_ENUM_NS(DataType)
MB_ENUM_DECL_EXPORT(DataType)

MBTOOLS_EXPORT void processMinMax(DataType dataType, QVariant &min, QVariant &max);

/*enum AddressType
{
    X0 = 0,
    X1 = 1,
    X3 = 3,
    X4 = 4
};
Q_ENUM(AddressType)*/
//typedef Modbus::MemoryType AddressType;

using Address = Modbus::Address;

using AddressNotation = Modbus::Address::Notation;

enum DigitalFormat
{
    DefaultDigitalFormat = -1,
    Bin,
    Oct,
    Dec,
    UDec,
    Hex
};
Q_ENUM_NS(DigitalFormat)
MB_ENUM_DECL_EXPORT(DigitalFormat)

enum Format
{
    Bit,
    BinBits,
    OctBits,
    DecBits,
    HexBits,
    Bin16,
    Oct16,
    Dec16,
    UDec16,
    Hex16,
    Bin32,
    Oct32,
    Dec32,
    UDec32,
    Hex32,
    Bin64,
    Oct64,
    Dec64,
    UDec64,
    Hex64,
    Float,
    Double,
    ByteArray,
    String
};
Q_ENUM_NS(Format)
MB_ENUM_DECL_EXPORT(Format)

MBTOOLS_EXPORT Format toFormat(DigitalFormat digitalFormat);
inline bool isBitFormat(Format fmt) { return fmt >= Bit && fmt <= HexBits; }
inline bool isBitFieldFormat(Format fmt) { return fmt >= BinBits && fmt <= HexBits; }

enum Access
{
    Read     = 1,
    Write    = 2,
    ReadWrite= 3
};
Q_ENUM_NS(Access)
MB_ENUM_DECL_EXPORT(Access)

inline QString toString(Access access) { return enumAccessKey(access); }

enum SwapData
{
    DefaultSwapData = -1,
    SwapNo,
    SwapYes
};
Q_ENUM_NS(SwapData)
MB_ENUM_DECL_EXPORT(SwapData)

inline QString toString(SwapData order) { return enumSwapDataKey(order); }

enum RegisterOrder
{
    DefaultRegisterOrder = -1,
    R0R1R2R3,
    R3R2R1R0,
    R1R0R3R2,
    R2R3R0R1
};
Q_ENUM_NS(RegisterOrder)
MB_ENUM_DECL_EXPORT(RegisterOrder)

MBTOOLS_EXPORT RegisterOrder toRegisterOrder(const QString &s, bool *ok = nullptr);
MBTOOLS_EXPORT RegisterOrder toRegisterOrder(const QVariant &v, bool *ok = nullptr);
MBTOOLS_EXPORT RegisterOrder toRegisterOrder(const QVariant &v, RegisterOrder defaultValue);
inline QString toString(RegisterOrder order) { return enumRegisterOrderKey(order); }
inline SwapData toSwapData(RegisterOrder order) { if (order == R3R2R1R0 || order == R1R0R3R2) return SwapYes; return SwapNo; }

enum StringLengthType
{
    DefaultStringLengthType = -1,
    ZeroEnded,
    FullLength
};
Q_ENUM_NS(StringLengthType)
MB_ENUM_DECL_EXPORT(StringLengthType)

typedef QByteArray StringEncoding;

struct MBTOOLS_EXPORT Defaults
{
    const QString default_string_value;
    const StringEncoding stringEncoding;
    const QString stringEncodingSpecial;
    Defaults();
    static const Defaults &instance();
};

struct MBTOOLS_EXPORT Strings
{
    const QString ReadCoils                              ;
    const QString ReadDiscreteInputs                     ;
    const QString ReadHoldingRegisters                   ;
    const QString ReadInputRegisters                     ;
    const QString WriteSingleCoil                        ;
    const QString WriteSingleRegister                    ;
    const QString ReadExceptionStatus                    ;
    const QString Diagnostics                            ;
    const QString GetCommEventCounter                    ;
    const QString GetCommEventLog                        ;
    const QString WriteMultipleCoils                     ;
    const QString WriteMultipleRegisters                 ;
    const QString ReportServerID                         ;
    const QString ReadFileRecord                         ;
    const QString WriteFileRecord                        ;
    const QString MaskWriteRegister                      ;
    const QString ReadWriteMultipleRegisters             ;
    const QString ReadFIFOQueue                          ;
    const QString DiagnReturnQueryData                   ;
    const QString DiagnRestartCommunicationsOption       ;
    const QString DiagnReturnDiagnosticRegister          ;
    const QString DiagnChangeAsciiInputDelimiter         ;
    const QString DiagnForceListenOnlyMode               ;
    const QString DiagnClearCountersAndDiagnosticRegister;
    const QString DiagnReturnBusMessageCount             ;
    const QString DiagnReturnBusCommunicationErrorCount  ;
    const QString DiagnReturnBusExceptionErrorCount      ;
    const QString DiagnReturnServerMessageCount          ;
    const QString DiagnReturnServerNoResponseCount       ;
    const QString DiagnReturnServerNAKCount              ;
    const QString DiagnReturnServerBusyCount             ;
    const QString DiagnReturnBusCharacterOverrunCount    ;
    const QString DiagnClearOverrunCounterAndFlag       ;
    const QString Address_Default                        ;
    const QString Address_Modbus                         ;
    const QString Address_IEC61131                       ;
    const QString Address_IEC61131Hex                    ;
    const QString IEC61131Prefix0x                       ;
    const QString IEC61131Prefix1x                       ;
    const QString IEC61131Prefix3x                       ;
    const QString IEC61131Prefix4x                       ;
    const QChar   IEC61131SuffixHex                      ;

    Strings();
    static const Strings &instance();
};

struct MBTOOLS_EXPORT BaseStatistics
{
    mb::Timestamp_t     sinceTimestamp      ;
    Modbus::StatusCode  lastStatus          ;
    mb::Timestamp_t     lastTimestamp       ;
    mb::Timestamp_t     lastSuccessTimestamp;
    Modbus::StatusCode  lastErrorStatus     ;
    mb::Timestamp_t     lastErrorTimestamp  ;
    QString             lastErrorText       ;
    quint32             countTx             ;
    quint32             countRx             ;
    quint32             countGood           ;
    quint32             countBad            ;
    quint32             countBadStandard    ;
    quint32             timeResponseLast    ;
    quint32             timeResponseMin     ;
    quint32             timeResponseMax     ;
    quint32             timeResponseAvg     ;
    quint64             timeResponseTotal   ;
    quint32             timeResponseCount   ;

    BaseStatistics();
    virtual ~BaseStatistics() = default;

    void updateResponseTime(quint64 responseTime);
};

MBTOOLS_EXPORT StringEncoding toStringEncoding(const QString &s);
inline StringEncoding toStringEncoding(const QString &s, bool *ok) { *ok = true; return toStringEncoding(s); }
inline StringEncoding toStringEncoding(const QVariant &v, bool *ok) { return toStringEncoding(v.toString(), ok); }

inline QString fromStringEncoding(const StringEncoding &s) { return QString::fromLatin1(s); }

typedef QMap<int, QColor> IntColorMap;
QVariant toVariant(const IntColorMap &v);
IntColorMap toColorMap(const QVariant &v);

template<typename T>
constexpr mb::DataType dataTypeFromT()
{
    return std::is_same_v<T, bool   > ? mb::Bool    :
           std::is_same_v<T, qint8  > ? mb::Int8    :
           std::is_same_v<T, quint8 > ? mb::UInt8   :
           std::is_same_v<T, qint16 > ? mb::Int16   :
           std::is_same_v<T, quint16> ? mb::UInt16  :
           std::is_same_v<T, qint32 > ? mb::Int32   :
           std::is_same_v<T, quint32> ? mb::UInt32  :
           std::is_same_v<T, qint64 > ? mb::Int64   :
           std::is_same_v<T, quint64> ? mb::UInt64  :
           std::is_same_v<T, float  > ? mb::Float32 :
           std::is_same_v<T, double > ? mb::Double64:
           static_cast<mb::DataType>(-1);
}
// size of data type in bytes
MBTOOLS_EXPORT unsigned int sizeOfDataType(mb::DataType dataType);

// DataType to QVariant::Type converter function
MBTOOLS_EXPORT QVariant::Type toQVariantType(mb::DataType dataType);

// size of format type value in bytes
MBTOOLS_EXPORT size_t sizeofFormat(mb::Format format);

// size of format type value in regs
inline size_t sizeFormat(mb::Format format) { return sizeofFormat(format)/sizeof(short); }

// convert int representation of address to struct 'Address'
inline mb::Address toAddress(int address) { return Address(address); }

// convert struct 'Address' to int representation of address
inline int toInt(const mb::Address& address) { return address.toInt(); }

// convert string representation of address to struct 'Address'
inline mb::Address toAddress(const QString& address) { return Modbus::addressFromQString(address); }

// convert struct 'Address' to string representation of address
MBTOOLS_EXPORT QString toString(const mb::Address& address, mb::AddressNotation notation = mb::Address::Notation_Modbus);

// convert enum 'AddressNotation' to string representation of address
MBTOOLS_EXPORT QString toString(mb::AddressNotation notation);

// convert string representation of address to struct 'Address'
MBTOOLS_EXPORT mb::AddressNotation toAddressNotation(const QString& address, bool *ok = nullptr);

// convert Variant representation of address to struct 'Address'
MBTOOLS_EXPORT mb::AddressNotation toAddressNotation(const QVariant& address, bool *ok = nullptr);

// convert enum 'AddressNotation' to fine string representation of address
MBTOOLS_EXPORT QString toFineString(mb::AddressNotation notation);

// convert string representation of format to enumeration 'Format'
inline mb::Format toFormat(const QString& format, bool *ok = nullptr) { return enumValueTypeStr<mb::Format>(format, ok); }

// convert enumeration 'Format' to string representation of format
inline QString toString(mb::Format format) { return enumKey<mb::Format>(format); }

MBTOOLS_EXPORT QString resolveEscapeSequnces(const QString &src);

MBTOOLS_EXPORT QString makeEscapeSequnces(const QString &src);

MBTOOLS_EXPORT bool isDefaultStringValue(const QString &value);

// convert enum 'Modbus::StatusCode' to string representation
MBTOOLS_EXPORT QString toString(Modbus::StatusCode status);

// convert enum 'StatusCode' to string representation
MBTOOLS_EXPORT QString toString(mb::StatusCode status);

// convert enum 'LogFlag' to string representation
MBTOOLS_EXPORT QString toString(mb::LogFlag flag);

// return current timestamp
MBTOOLS_EXPORT Timestamp_t currentTimestamp();

// convert integer timestamp to string representation
MBTOOLS_EXPORT QString toString(mb::Timestamp_t timestamp);

// convert string representation to Modbus function number
MBTOOLS_EXPORT uint8_t ModbusFunction(const QString &s);

// convert Modbus diagnostic function number to string representation
MBTOOLS_EXPORT QString ModbusFunctionString(uint8_t func);

// convert string representation to Modbus diagnostic subfunction number
MBTOOLS_EXPORT uint16_t ModbusDiagnSubfunction(const QString &s);

// convert Modbus diagnostic subfunction number to string representation
MBTOOLS_EXPORT QString ModbusDiagnSubfunctionString(uint16_t func);

MBTOOLS_EXPORT QString toModbusMemoryTypeString(Modbus::MemoryType mem, mb::AddressNotation notation = mb::Address::Notation_Modbus);

MBTOOLS_EXPORT Modbus::MemoryType toModbusMemoryType(const QString &mem);

MBTOOLS_EXPORT QString toUnitsString(const QList<quint8> units);

MBTOOLS_EXPORT QList<quint8> toUnitsList(const QString &unitsStr, bool *ok = nullptr);

MBTOOLS_EXPORT void changeByteOrder(void *data, int len);

MBTOOLS_EXPORT void swapRegisters32(void *buff);

MBTOOLS_EXPORT void swapRegisters64(void *buff, RegisterOrder order);

struct ConverterVarBA
{
    ConverterVarBA (mb::Format format,
                    Modbus::Address address,
                    mb::SwapData swapBytes,
                    mb::RegisterOrder registerOrder,
                    mb::DigitalFormat byteArrayFormat,
                    const mb::StringEncoding &stringEncoding,
                    mb::StringLengthType stringLengthType,
                    const QString &byteArraySeparator,
                    int variableLength,
                    bool scaleEnabled = false,
                    double scaleK = 1.0,
                    double scaleOffset = 0.0
                )
    {
        this->format             = format            ;
        this->address            = address           ;
        this->swapBytes          = swapBytes         ;
        this->registerOrder      = registerOrder     ;
        this->byteArrayFormat    = byteArrayFormat   ;
        this->stringEncoding     = stringEncoding    ;
        this->stringLengthType   = stringLengthType  ;
        this->byteArraySeparator = byteArraySeparator;
        this->variableLength     = variableLength    ;
        this->scaleEnabled       = scaleEnabled      ;
        this->scaleK             = scaleK            ;
        this->scaleOffset        = scaleOffset       ;
    }
    mb::Format           format            ;
    Modbus::Address      address           ;
    mb::SwapData         swapBytes         ;
    mb::RegisterOrder    registerOrder     ;
    mb::DigitalFormat    byteArrayFormat   ;
    mb::StringEncoding   stringEncoding    ;
    mb::StringLengthType stringLengthType  ;
    QString              byteArraySeparator;
    int                  variableLength    ;
    bool                 scaleEnabled      ;
    double               scaleK            ;
    double               scaleOffset       ;
};

MBTOOLS_EXPORT QByteArray toByteArray(const QVariant &v, const ConverterVarBA &conv);

MBTOOLS_EXPORT QVariant toVariant(const QByteArray &v, const ConverterVarBA &conv);

MBTOOLS_EXPORT QVariant scaleOut(const QVariant &v, double k, double offset, bool *ok = nullptr);
MBTOOLS_EXPORT QVariant scaleIn(const QVariant &v, double k, double offset, bool *ok = nullptr);

MBTOOLS_EXPORT QString escapeSequence(const QString &src);
MBTOOLS_EXPORT QString fromEscapeSequence(const QString &esc);

template<class T>
inline QString toBinString(T value, int c) { return Modbus::toBinString<QString, T>(value, c); }

template<class T>
inline QString toBinString(T value) { return Modbus::toBinString<QString, T>(value); }

template<class T>
inline QString toOctString(T value, int c) { return Modbus::toOctString<QString, T>(value, c); }

template<class T>
inline QString toOctString(T value) { return Modbus::toOctString<QString, T>(value); }

template<class T>
inline QString toHexString(T value, int c) { return Modbus::toHexString<QString, T>(value, c); }

template<class T>
inline QString toHexString(T value) { return Modbus::toHexString<QString, T>(value); }

template<class T>
inline QString toDecString(T value) { return Modbus::toDecString<QString, T>(value); }

MBTOOLS_EXPORT bool rangeToK_Offset(double in1, double in2, double out1, double out2, double &k, double &offset);

MBTOOLS_EXPORT Modbus::MemoryType memoryType(int index);

MBTOOLS_EXPORT int memoryTypeIndex(Modbus::MemoryType type);

MBTOOLS_EXPORT void unite(MBSETTINGS &s1, const MBSETTINGS &s2);

MBTOOLS_EXPORT QString currentUser();

inline void msleep(uint32_t msec) { Modbus::msleep(msec); }

} // namespace mb

#endif // MBCORE_H
