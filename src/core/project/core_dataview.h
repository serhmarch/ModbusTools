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
#ifndef CORE_DATAVIEW_H
#define CORE_DATAVIEW_H

#include <QPointer>

#include <mbcore.h>

#include "core_device.h"

class mbCoreProject;
class mbCoreDataView;

class MBTOOLS_EXPORT mbCoreDataViewItem : public QObject
{
    Q_OBJECT

public:
    struct MBTOOLS_EXPORT Strings
    {
        const QString device            ;
        const QString address           ;
        const QString access            ;
        const QString format            ;
        const QString measureUnit       ;
        const QString comment           ;
        const QString variableLength    ;
        const QString swapBytes         ;
        const QString registerOrder     ;
        const QString byteArrayFormat   ;
        const QString byteArraySeparator;
        const QString stringLengthType  ;
        const QString stringEncoding    ;
        const QString scaleEnabled      ;
        const QString scaleRangeEnabled ;
        const QString scaleIn1          ;
        const QString scaleIn2          ;
        const QString scaleOut1         ;
        const QString scaleOut2         ;
        const QString scaleK            ;
        const QString scaleOffset       ;
        const QString value             ;

        Strings();
        static const Strings &instance();
    };

    struct MBTOOLS_EXPORT Defaults
    {
        const int                   address                    ;
        const mb::Access            access                     ;
        const mb::Format            format                     ;
        const QString               measureUnit                ;
        const QString               comment                    ;
        const int                   variableLength             ;
        const mb::SwapData          swapBytes                  ;
        const mb::RegisterOrder     registerOrder              ;
        const mb::DigitalFormat     byteArrayFormat            ;
        const QString               byteArraySeparator         ;
        const bool                  isDefaultByteArraySeparator;
        const mb::StringLengthType  stringLengthType           ;
        const mb::StringEncoding    stringEncoding             ;
        const bool                  scaleEnabled               ;
        const bool                  scaleRangeEnabled          ;
        const double                scaleIn1                   ;
        const double                scaleIn2                   ;
        const double                scaleOut1                  ;
        const double                scaleOut2                  ;
        const double                scaleK                     ;
        const double                scaleOffset                ;
        const QVariant              value                      ;

        Defaults();
        static const Defaults &instance();
    };

public:
    mbCoreDataViewItem(QObject *parent = nullptr);

public:
    inline mbCoreDevice *deviceCore() const { return m_device; }
    virtual void setDeviceCore(mbCoreDevice *device);
    inline mbCoreDataView *dataViewCore() const { return m_dataView; }
    inline void setDataViewCore(mbCoreDataView *view) { m_dataView = view; }
    inline bool isReadOnly() const { return access() == mb::Read; }
    inline bool isReadOnlyMemory() const { return m_address.type() == Modbus::Memory_1x || m_address.type() == Modbus::Memory_3x; }
    inline bool isReadOnlyAccess() const { return m_access == mb::Read; }

public:
    int bitLength() const;
    int byteLength() const;
    inline int registerLength() const { return (byteLength()+1)/2; }
    int length() const;
    inline int count() const { return length(); }
    inline int sizeOf() const { return (bitLength()+7)/8; }

public:
    inline mb::Address address() const { return m_address; }
    inline int addressInt() const { return mb::toInt(m_address); }
    QString addressStr() const;
    void setAddress(const mb::Address& address);
    inline void setAddressInt(int address) { setAddress(mb::toAddress(address)); }
    inline void setAddressStr(const QString& address) { setAddress(mb::toAddress(address)); }
    inline void setAddress(int address) { setAddressInt(address); }
    inline void setAddress(const QString& address) { setAddressStr(address); }
    void setAddress(Modbus::MemoryType type, quint16 offset);
    inline Modbus::MemoryType addressType() const { return m_address.type(); }
    inline quint16 addressOffset() const { return m_address.offset(); }

    inline quint8 bitOffset() const { return m_address.bitOffset(); }
    inline void setBitOffset(quint8 offset) { m_address.setBitOffset(offset); }
    inline quint8 bitFieldLength() const { return m_address.bitFieldLen(); }
    inline void setBitFieldLength(quint8 len) { m_address.setBitFieldLen(len); }

    virtual mb::Access access() const;
    inline void setAccess(mb::Access a) { m_access = a; }
    inline QString accessStr() const { return mb::toString(access()); }
    void setAccessStr(const QString &a);
    inline mb::Access rawAccess() const { return m_access; }
    inline void setRawAccess(mb::Access a) { m_access = a; }
    inline QString rawAccessStr() const { return mb::toString(rawAccess()); }
    inline void setRawAccessStr(const QString &a) { setAccessStr(a); }

    inline mb::Format format() const { return m_format; }
    virtual void setFormat(mb::Format format);
    QString formatStr() const;
    void setFormatStr(const QString& formatStr);

    inline QString measureUnit() const { return m_measureUnit; }
    inline void setMeasureUnit(const QString& v) { m_measureUnit = v; }

    inline QString comment() const { return m_comment; }
    inline void setComment(const QString& v) { m_comment = v; }

    inline int variableLength() const { return m_variableLength; }
    inline void setVariableLength(int len) { m_variableLength = len; }

    inline mb::SwapData swapBytes() const { return m_swapBytes; }
    inline void setSwapBytes(mb::SwapData order) { m_swapBytes = order; }
    QString swapBytesStr() const;
    void setSwapBytesStr(const QString& order);

    inline mb::RegisterOrder registerOrder() const { return m_registerOrder; }
    inline void setRegisterOrder(mb::RegisterOrder registerOrder) { m_registerOrder = registerOrder; }
    QString registerOrderStr() const;
    void setRegisterOrderStr(const QString& registerOrderStr);

    inline mb::DigitalFormat byteArrayFormat() const { return m_byteArrayFormat; }
    inline void setByteArrayFormat(mb::DigitalFormat byteArrayFormat) { m_byteArrayFormat = byteArrayFormat; }
    QString byteArrayFormatStr() const;
    void setByteArrayFormatStr(const QString& byteArrayFormatStr);

    QString byteArraySeparator() const;
    void setByteArraySeparator(const QString &byteArraySeparator);
    QString byteArraySeparatorStr() const;
    void setByteArraySeparatorStr(const QString &byteArraySeparatorStr);

    inline mb::StringLengthType stringLengthType() const { return m_stringLengthType; }
    inline void setStringLengthType(mb::StringLengthType stringLengthType) { m_stringLengthType = stringLengthType; }
    QString stringLengthTypeStr() const;
    void setStringLengthTypeStr(const QString& stringLengthTypeStr);

    inline bool isDefaultStringEncoding() const { return m_isDefaultStringEncoding; }
    inline mb::StringEncoding stringEncoding() const { return m_stringEncoding; }
    inline void setStringEncoding(const mb::StringEncoding &stringEncoding) { m_stringEncoding = stringEncoding; }
    QString stringEncodingStr() const;
    void setStringEncodingStr(const QString& stringEncodingStr);

    inline bool isScaleEnabled() const { return m_scaleEnabled; }
    inline void setScaleEnabled(bool enabled) { m_scaleEnabled = enabled; }

    inline bool isScaleRangeEnabled() const { return m_scaleRangeEnabled; }
    inline void setScaleRangeEnabled(bool enabled) { m_scaleRangeEnabled = enabled; }

    inline double scaleIn1() const { return m_scaleIn1; }
    void setScaleIn1(double v, bool recalc = true);

    inline double scaleIn2() const { return m_scaleIn2; }
    void setScaleIn2(double v, bool recalc = true);

    inline double scaleOut1() const { return m_scaleOut1; }
    void setScaleOut1(double v, bool recalc = true);

    inline double scaleOut2() const { return m_scaleOut2; }
    void setScaleOut2(double v, bool recalc = true);

    inline double scaleK() const { return m_scaleK; }
    inline void setScaleK(double v) { m_scaleK = v; }

    inline double scaleOffset() const { return m_scaleOffset; }
    inline void setScaleOffset(double v) { m_scaleOffset = v; }

    virtual MBSETTINGS settings() const;
    virtual bool setSettings(const MBSETTINGS &settings);

public:
    QByteArray toByteArray(const QVariant &v) const;
    QVariant toVariant(const QByteArray &v) const;

public:
    virtual QVariant value() const = 0;
    virtual void setValue(const QVariant &value) = 0;

Q_SIGNALS:
    void changed();
    void valueChanged();

protected:
    mb::SwapData getSwapBytes() const;
    mb::RegisterOrder getRegisterOrder() const;
    mb::StringEncoding getStringEncoding() const;
    mb::StringLengthType getStringLengthType() const;

protected:
    QPointer<mbCoreDevice> m_device;
    mbCoreDataView *m_dataView;
    mb::Address m_address;
    mb::Access m_access;
    mb::Format m_format;
    QString m_measureUnit;
    QString m_comment;
    int m_variableLength;
    mb::SwapData m_swapBytes;
    mb::RegisterOrder m_registerOrder;
    mb::DigitalFormat m_byteArrayFormat;
    QString m_byteArraySeparator;
    mb::StringLengthType m_stringLengthType;
    mb::StringEncoding m_stringEncoding;
    double m_scaleIn1;
    double m_scaleIn2;
    double m_scaleOut1;
    double m_scaleOut2;
    double m_scaleK;
    double m_scaleOffset;
    bool m_scaleEnabled;
    bool m_scaleRangeEnabled;
    bool m_isDefaultByteArraySeparator;
    bool m_isDefaultStringEncoding;
};

class MBTOOLS_EXPORT mbCoreDataView : public QObject
{
    Q_OBJECT

public:
    struct MBTOOLS_EXPORT Strings
    {
        const QString name;
        const QString period;
        const QString addressNotation;
        const QString useDefaultColumns;
        const QString columns;
        const QString enableProcessing;

        Strings();
        static const Strings &instance();
    };

    struct MBTOOLS_EXPORT Defaults
    {
        const QString name;
        const int period;
        const mb::AddressNotation addressNotation;
        const bool useDefaultColumns;
        const bool enableProcessing;
        Defaults();
        static const Defaults &instance();
    };

public:
    enum CoreColumns
    {
        Device,
        Address,
        Access,
        Format,
        MeasureUnit,
        Comment,
        Value,
        ColumnCount
    };
    Q_ENUM(CoreColumns)

    static QStringList availableColumnNames();

public:
    mbCoreDataView(QObject *parent = nullptr);
    ~mbCoreDataView();

public:
    inline mbCoreProject* projectCore() const { return m_project; }
    inline void setProjectCore(mbCoreProject* project) { m_project = project; }

public:
    inline QString name() const { return objectName(); }
    void setName(const QString &name);
    inline int period() const { return m_period; }
    void setPeriod(int period);
    inline mb::AddressNotation addressNotation() const { return m_addressNotation; }
    mb::AddressNotation getAddressNotation() const;
    void setAddressNotation(mb::AddressNotation notation);
    inline bool useDefaultColumns() const { return m_useDefaultColumns; }
    void setUseDefaultColumns(bool use);
    inline int columnCount() const { return m_columns.count(); }
    int getColumnCount() const;
    inline QList<int> columns() const { return m_columns; }
    QList<int> getColumns() const;
    void setColumns(const QList<int> columns);
    QStringList columnNames() const;
    void setColumnNames(const QStringList &columns);
    int columnTypeByIndex(int i) const;
    int getColumnTypeByIndex(int i) const;
    virtual int columnTypeByName(const QString &name) const;
    int getColumnTypeByName(const QString &name) const;
    virtual QString columnNameByIndex(int i) const;
    QString getColumnNameByIndex(int i) const;
    int columnIndexByType(int type);
    int getColumnIndexByType(int type);
    inline bool isEnableProcessing() const { return m_enableProcessing; }
    void setEnableProcessing(bool enable);

    virtual MBSETTINGS settings() const;
    virtual bool setSettings(const MBSETTINGS& settings);

public: // item
    inline bool hasItem(mbCoreDataViewItem* item) const { return m_items.contains(item); }
    inline QList<mbCoreDataViewItem*> itemsCore() const { return m_items; }
    inline int itemIndex(mbCoreDataViewItem* item) const { return m_items.indexOf(item); }
    inline mbCoreDataViewItem* itemCore(int i) const { return m_items.value(i); }
    inline mbCoreDataViewItem* itemCoreAt(int i) const { return m_items.at(i); }
    inline int itemCount() const { return m_items.count(); }
    int itemInsert(mbCoreDataViewItem* item, int index = -1);
    inline int itemAdd(mbCoreDataViewItem* item) { return itemInsert(item); }
    void itemsInsert(const QList<mbCoreDataViewItem*> &items, int index = -1);
    void itemsRemove(const QList<mbCoreDataViewItem*> &items);
    int itemRemove(int index);
    inline int itemRemove(mbCoreDataViewItem* item) { return itemRemove(itemIndex(item)); }

Q_SIGNALS:
    void nameChanged(const QString &name);
    void itemAdded(mbCoreDataViewItem* item);
    void itemRemoving(mbCoreDataViewItem* item);
    void itemRemoved(mbCoreDataViewItem* item);
    void itemChanged(mbCoreDataViewItem* item);
    void periodChanged(int period);
    void addressNotationChanged(int addressNotation);
    void columnsChanged();
    void enableProcessingChanged(bool enable);

protected Q_SLOTS:
    void changed();

protected:
    mbCoreProject* m_project;
    QList<mbCoreDataViewItem*> m_items;

protected:
    int m_period;
    mb::AddressNotation m_addressNotation;
    bool m_useDefaultColumns;
    QList<int> m_columns;
    bool m_enableProcessing;
};

#endif // CORE_DATAVIEW_H
