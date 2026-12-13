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
#ifndef CORE_DIALOGDATAVIEWITEM_H
#define CORE_DIALOGDATAVIEWITEM_H

#include "core_dialogedit.h"

class QComboBox;
class QLineEdit;
class QPlainTextEdit;
class QSpinBox;
class QDoubleSpinBox;
class QToolButton;
class QGroupBox;
class QTabWidget;
class QDialogButtonBox;

class mbCoreDevice;
class mbCoreAddressWidget;

class MBTOOLS_EXPORT mbCoreDialogDataViewItem : public mbCoreDialogEdit
{
    Q_OBJECT
public:
    struct MBTOOLS_EXPORT Strings : public mbCoreDialogEdit::Strings
    {
        const QString title;
        const QString count;
        const QString cachePrefix;
        Strings();
        static const Strings &instance();
    };

public:
    mbCoreDialogDataViewItem(QWidget *parent = nullptr);

protected:
    void initializeBaseUi();

public:
    MBSETTINGS cachedSettings() const override;
    void setCachedSettings(const MBSETTINGS &settings) override;

public:
    MBSETTINGS getSettings(const MBSETTINGS &settings = MBSETTINGS(), const QString &title = QString()) override;

protected:
    void fillForm(const MBSETTINGS &settings);
    void fillFormAccess(const QVariant &v);
    void fillFormFormat(const QVariant &v);
    void fillFormMeasureUnit(const QVariant &v);
    void fillFormComment(const QVariant &v);
    void fillFormSwapBytes(const QVariant &v, mbCoreDevice *dev = nullptr);
    void fillFormRegisterOrder(const QVariant &v, mbCoreDevice *dev = nullptr);
    void fillFormByteArrayFormat(const QVariant &v, mbCoreDevice *dev = nullptr);
    void fillFormByteArraySeparator(const QVariant &v, mbCoreDevice *dev = nullptr);
    void fillFormStringLengthType(const QVariant &v, mbCoreDevice *dev = nullptr);
    void fillFormStringEncoding(const QVariant &v, mbCoreDevice *dev = nullptr);
    void fillFormScaleEnabled(const QVariant &v);
    void fillFormScaleRangeEnabled(const QVariant &v);
    void fillFormScaleIn1(const QVariant &v);
    void fillFormScaleIn2(const QVariant &v);
    void fillFormScaleOut1(const QVariant &v);
    void fillFormScaleOut2(const QVariant &v);
    void fillFormScaleK(const QVariant &v);
    void fillFormScaleOffset(const QVariant &v);

    void fillData(MBSETTINGS &settings) const;
    void fillDataAccess(MBSETTINGS &settings, const QString &key) const;
    void fillDataFormat(MBSETTINGS &settings, const QString &key) const;
    void fillDataMeasureUnit(MBSETTINGS &settings, const QString &key) const;
    void fillDataComment(MBSETTINGS &settings, const QString &key) const;
    void fillDataSwapBytes(MBSETTINGS &settings, const QString &key) const;
    void fillDataRegisterOrder(MBSETTINGS &settings, const QString &key) const;
    void fillDataByteArrayFormat(MBSETTINGS &settings, const QString &key) const;
    void fillDataByteArraySeparator(MBSETTINGS &settings, const QString &key) const;
    void fillDataStringLengthType(MBSETTINGS &settings, const QString &key) const;
    void fillDataStringEncoding(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleEnabled(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleRangeEnabled(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleIn1(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleIn2(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleOut1(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleOut2(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleK(MBSETTINGS &settings, const QString &key) const;
    void fillDataScaleOffset(MBSETTINGS &settings, const QString &key) const;

    mb::Format format() const;
    int bitFieldLength() const;
    void setBitFieldLength(int len);

protected:
    virtual void fillFormEditInner(const MBSETTINGS &settings);
    virtual void fillFormNewInner(const MBSETTINGS &settings);
    virtual void fillDataInner(MBSETTINGS &settings) const;

protected:
    mb::Address modbusAddress() const;
    void setModbusAddress(const QVariant &v);

protected Q_SLOTS:
    void setModbusAddresNotation(int notation);
    void deviceChanged(int i);
    void adrTypeChanged(int i);
    void formatChanged(int i);
    void bitFieldLengthChanged(int i);  
    void lengthChanged(int i);
    void togleDefaultByteArraySeparator();
    void setScaleRangeEnabled(bool enabled);
    void recalcScale();

protected:
    void setVariableLength(int len);
    bool isDefaultByteArraySeparator() const;
    inline QString nonDefaultByteArraySeparator() const { return m_nonDefaultByteArraySeparator; }
    void setNonDefaultByteArraySeparator(const QString &s) const;

protected:
    mb::Format m_formatLast;
    int m_variableLength;
    int m_bitFieldLength;
    mutable QString m_nonDefaultByteArraySeparator;

    struct
    {
        QComboBox        *cmbDevice                        ;
        QComboBox        *cmbAccess                        ;
        QSpinBox         *spCount                          ;
        QComboBox        *cmbFormat                        ;
        QSpinBox         *spLength                         ;
        QComboBox        *cmbMeasureUnit                   ;
        QPlainTextEdit   *txtComment                       ;
        QComboBox        *cmbSwapBytes                     ;
        QComboBox        *cmbRegisterOrder                 ;
        QComboBox        *cmbByteArrayFormat               ;
        QLineEdit        *lnByteArraySeparator             ;
        QToolButton      *btnTogleDefaultByteArraySeparator;
        QComboBox        *cmbStringLengthType              ;
        QComboBox        *cmbStringEncoding                ;
        QGroupBox        *grScale                          ;
        QGroupBox        *grScaleRange                     ;
        QDoubleSpinBox   *dspScaleIn1                      ;
        QDoubleSpinBox   *dspScaleIn2                      ;
        QDoubleSpinBox   *dspScaleOut1                     ;
        QDoubleSpinBox   *dspScaleOut2                     ;
        QDoubleSpinBox   *dspScaleK                        ;
        QDoubleSpinBox   *dspScaleOffset                   ;
        QTabWidget       *tabWidget                        ;
        QDialogButtonBox *buttonBox                        ;
    } m_ui;
    mbCoreAddressWidget *m_addressWidget;
};

#endif // CORE_DIALOGDATAVIEWITEM_H
