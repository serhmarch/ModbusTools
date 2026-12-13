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
#include "core_dialogdataviewitem.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QToolButton>
#include <QGroupBox>
#include <QTabWidget>
#include <QDialogButtonBox>

#include <QMetaEnum>
#include <QTextCodec>

#include <core.h>
#include <project/core_project.h>
#include <project/core_device.h>
#include <project/core_dataview.h>

#include <gui/widgets/core_addresswidget.h>

mbCoreDialogDataViewItem::Strings::Strings() : mbCoreDialogEdit::Strings(),
    title(QStringLiteral("Item(s)")),
    count(QStringLiteral("count")),
    cachePrefix(QStringLiteral("Ui.Dialogs.DataViewItem."))
{
}

const mbCoreDialogDataViewItem::Strings &mbCoreDialogDataViewItem::Strings::instance()
{
    static const Strings s;
    return s;
}

mbCoreDialogDataViewItem::mbCoreDialogDataViewItem(QWidget *parent) :
    mbCoreDialogEdit(Strings::instance().cachePrefix, parent)
{
    const mbCoreDataViewItem::Defaults &d = mbCoreDataViewItem::Defaults::instance();

    m_addressWidget = new mbCoreAddressWidget();
    m_bitFieldLength = 1;
    m_variableLength = d.variableLength;
    setNonDefaultByteArraySeparator(d.byteArraySeparator);
    m_formatLast = static_cast<mb::Format>(-1);

    memset(&m_ui, 0, sizeof(m_ui));

    connect(mbCore::globalCore(), &mbCore::addressNotationChanged, this, &mbCoreDialogDataViewItem::setModbusAddresNotation);
}

void mbCoreDialogDataViewItem::initializeBaseUi()
{
    const mbCoreDataViewItem::Defaults &d = mbCoreDataViewItem::Defaults::instance();

    QStringList ls;
    QSpinBox *sp;
    QComboBox *cmb;
    QLineEdit *ln;

    // Device
    cmb = m_ui.cmbDevice;
    connect(cmb, SIGNAL(currentIndexChanged(int)), this, SLOT(deviceChanged(int)));

    // Address type + Offset
    //m_ui.cmbAdrType->setMinimumWidth(55);
    //setModbusAddresNotation(mbCore::globalCore()->addressNotation());

    // Access
    cmb = m_ui.cmbAccess;
    ls = mb::enumAccessKeyList();
    Q_FOREACH (const QString &s, ls)
        cmb->addItem(s);
    cmb->setCurrentText(mb::enumAccessKey(d.access));

    // Count
    sp = m_ui.spCount;
    sp->setMinimum(0);
    sp->setMaximum(INT_MAX);

    // Format
    cmb = m_ui.cmbFormat;
    connect(cmb, SIGNAL(currentIndexChanged(int)), this, SLOT(formatChanged(int)));
    ls = mb::enumFormatKeyList();
    Q_FOREACH (const QString &s, ls)
        cmb->addItem(s);
    cmb->setCurrentText(mb::enumFormatKey(d.format));

    // Length
    sp = m_ui.spLength;
    sp->setMinimum(1);
    sp->setMaximum(INT_MAX);

    // Measure Unit
    cmb = m_ui.cmbMeasureUnit;
    mb::fillMeasureUnitComboBox(cmb);
    cmb->setCurrentText(d.measureUnit);

    //--------------------- ADVANCED ---------------------
    // Byte Order
    cmb = m_ui.cmbSwapBytes;
    ls = mb::enumSwapDataKeyList();
    Q_FOREACH (const QString &s, ls)
        cmb->addItem(s);
    cmb->setCurrentIndex(0);

    // Register Order
    cmb = m_ui.cmbRegisterOrder;
    ls = mb::enumRegisterOrderKeyList();
    Q_FOREACH (const QString &s, ls)
        cmb->addItem(s);
    cmb->setCurrentIndex(0);

    // ByteArray format
    cmb = m_ui.cmbByteArrayFormat;
    ls = mb::enumDigitalFormatKeyList();
    Q_FOREACH (const QString &s, ls)
        cmb->addItem(s);

    // ByteArray separator
    ln = m_ui.lnByteArraySeparator;
    ln->setText(nonDefaultByteArraySeparator());
    connect(m_ui.btnTogleDefaultByteArraySeparator, SIGNAL(clicked()), this, SLOT(togleDefaultByteArraySeparator()));

    // String Length Type
    cmb = m_ui.cmbStringLengthType;
    ls = mb::enumStringLengthTypeKeyList();
    Q_FOREACH (const QString &s, ls)
        cmb->addItem(s);
    cmb->setCurrentIndex(0);

    // String Encoding
    cmb = m_ui.cmbStringEncoding;
    cmb->addItem(mb::Defaults::instance().stringEncodingSpecial);
    QList<QByteArray> codecs = QTextCodec::availableCodecs();
    Q_FOREACH (const QByteArray &s, codecs)
        cmb->addItem(s);
    cmb->setCurrentIndex(0);

    //--------------------- SCALE ---------------------
    QGroupBox* gr;

    // Scale 
    gr = m_ui.grScale;
    gr->setCheckable(true);
    gr->setChecked(d.scaleEnabled);
    
    // Scale Range
    gr = m_ui.grScaleRange;
    gr->setCheckable(true);
    gr->setChecked(d.scaleRangeEnabled);
    connect(gr, &QGroupBox::toggled, this, &mbCoreDialogDataViewItem::setScaleRangeEnabled);

    QDoubleSpinBox* dspScales[] = { m_ui.dspScaleIn1, m_ui.dspScaleIn2, m_ui.dspScaleOut1, m_ui.dspScaleOut2, m_ui.dspScaleK, m_ui.dspScaleOffset };
    for (QDoubleSpinBox* dsp : dspScales)
    {
        dsp->setMinimum(-1e+100);
        dsp->setMaximum(1e+100);
        dsp->setDecimals(2);
    }

    connect(m_ui.dspScaleIn1 , SIGNAL(valueChanged(double)), this, SLOT(recalcScale()));
    connect(m_ui.dspScaleIn2 , SIGNAL(valueChanged(double)), this, SLOT(recalcScale()));
    connect(m_ui.dspScaleOut1, SIGNAL(valueChanged(double)), this, SLOT(recalcScale()));
    connect(m_ui.dspScaleOut2, SIGNAL(valueChanged(double)), this, SLOT(recalcScale()));


    //===================================================

    connect(m_ui.buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_ui.buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

MBSETTINGS mbCoreDialogDataViewItem::cachedSettings() const
{
    const mbCoreDataViewItem::Strings &vs = mbCoreDataViewItem::Strings::instance();
    const Strings &ds = Strings::instance();
    const QString &prefix = ds.cachePrefix;

    MBSETTINGS m = mbCoreDialogEdit::cachedSettings();

    mb::Address adr = modbusAddress();

    m[prefix+vs.address          ] = adr.toString<QString>(Modbus::Address::Notation_Default);
    m[prefix+vs.access           ] = m_ui.cmbAccess->currentText();
    m[prefix+vs.device           ] = m_ui.cmbDevice->currentText();
    m[prefix+vs.variableLength   ] = m_variableLength;
    m[prefix+ds.count            ] = m_ui.spCount->value();
    m[prefix+vs.format           ] = m_ui.cmbFormat->currentText();
    m[prefix+vs.measureUnit      ] = m_ui.cmbMeasureUnit->currentText();
    m[prefix+vs.comment          ] = m_ui.txtComment->toPlainText();
    m[prefix+vs.swapBytes        ] = m_ui.cmbSwapBytes->currentText();
    m[prefix+vs.registerOrder    ] = m_ui.cmbRegisterOrder->currentText();
    m[prefix+vs.byteArrayFormat  ] = m_ui.cmbByteArrayFormat->currentText();
    m[prefix+vs.stringLengthType ] = m_ui.cmbStringLengthType->currentText();
    m[prefix+vs.stringEncoding   ] = m_ui.cmbStringEncoding->currentText();
    m[prefix+vs.scaleEnabled     ] = m_ui.grScale->isChecked();
    m[prefix+vs.scaleRangeEnabled] = m_ui.grScaleRange->isChecked();
    m[prefix+vs.scaleIn1         ] = m_ui.dspScaleIn1->value();
    m[prefix+vs.scaleIn2         ] = m_ui.dspScaleIn2->value();
    m[prefix+vs.scaleOut1        ] = m_ui.dspScaleOut1->value();
    m[prefix+vs.scaleOut2        ] = m_ui.dspScaleOut2->value();
    m[prefix+vs.scaleK           ] = m_ui.dspScaleK->value();
    m[prefix+vs.scaleOffset      ] = m_ui.dspScaleOffset->value();
    fillDataByteArraySeparator(m, prefix+vs.byteArraySeparator);

    return m;
}

void mbCoreDialogDataViewItem::setCachedSettings(const MBSETTINGS &m)
{
    mbCoreDialogEdit::setCachedSettings(m);

    const Strings &ds = Strings::instance();
    const mbCoreDataViewItem::Strings &vs = mbCoreDataViewItem::Strings::instance();
    const QString &prefix = ds.cachePrefix;

    MBSETTINGS::const_iterator it;
    MBSETTINGS::const_iterator end = m.end();
    it = m.find(prefix+vs.address);
    if (it != end)
    {
        setModbusAddress(it.value());
    }

    it = m.find(prefix+vs.access            ); if (it != end) fillFormAccess            (it.value());
    it = m.find(prefix+vs.format            ); if (it != end) fillFormFormat            (it.value());
    it = m.find(prefix+vs.measureUnit       ); if (it != end) fillFormMeasureUnit       (it.value());
    it = m.find(prefix+vs.comment           ); if (it != end) fillFormComment           (it.value());
    it = m.find(prefix+vs.device            ); if (it != end) m_ui.cmbDevice->setCurrentText(it.value().toString());
    it = m.find(prefix+vs.variableLength    ); if (it != end) setVariableLength         (it.value().toInt());
    it = m.find(prefix+ds.count             ); if (it != end) m_ui.spCount->setValue    (it.value().toInt());
    it = m.find(prefix+vs.swapBytes         ); if (it != end) fillFormSwapBytes         (it.value());
    it = m.find(prefix+vs.registerOrder     ); if (it != end) fillFormRegisterOrder     (it.value());
    it = m.find(prefix+vs.byteArrayFormat   ); if (it != end) fillFormByteArrayFormat   (it.value());
    it = m.find(prefix+vs.byteArraySeparator); if (it != end) fillFormByteArraySeparator(it.value());
    it = m.find(prefix+vs.stringLengthType  ); if (it != end) fillFormStringLengthType  (it.value());
    it = m.find(prefix+vs.stringEncoding    ); if (it != end) fillFormStringEncoding    (it.value());
    it = m.find(prefix+vs.scaleEnabled      ); if (it != end) fillFormScaleEnabled      (it.value());
    it = m.find(prefix+vs.scaleRangeEnabled ); if (it != end) fillFormScaleRangeEnabled (it.value());
    it = m.find(prefix+vs.scaleIn1          ); if (it != end) fillFormScaleIn1          (it.value());
    it = m.find(prefix+vs.scaleIn2          ); if (it != end) fillFormScaleIn2          (it.value());
    it = m.find(prefix+vs.scaleOut1         ); if (it != end) fillFormScaleOut1         (it.value());
    it = m.find(prefix+vs.scaleOut2         ); if (it != end) fillFormScaleOut2         (it.value());
    it = m.find(prefix+vs.scaleK            ); if (it != end) fillFormScaleK            (it.value());
    it = m.find(prefix+vs.scaleOffset       ); if (it != end) fillFormScaleOffset       (it.value());
}

MBSETTINGS mbCoreDialogDataViewItem::getSettings(const MBSETTINGS &settings, const QString &title)
{
    MBSETTINGS r;
    if (title.isEmpty())
        setWindowTitle(Strings::instance().title);
    else
        setWindowTitle(title);
    fillForm(settings);
    // show main tab
    m_ui.tabWidget->setCurrentIndex(0);

    // ----------------------
    switch (QDialog::exec())
    {
    case QDialog::Accepted:
        fillData(r);
    }
    return r;
}

void mbCoreDialogDataViewItem::fillForm(const MBSETTINGS &settings)
{
    const Strings &s = Strings::instance();
    mbCoreProject* project = mbCore::globalCore()->projectCore();

    // fill 'Device'-combobox
    QComboBox* cmb = m_ui.cmbDevice;
    cmb->clear();
    Q_FOREACH(mbCoreDevice* d, project->devicesCore())
        cmb->addItem(d->name());

    int count = settings.value(s.count, 0).toInt();
    if (count > 0) // edit data
    {
        MBSETTINGS::const_iterator it;
        MBSETTINGS::const_iterator end = settings.end();
        const mbCoreDataViewItem::Strings &sItem = mbCoreDataViewItem::Strings::instance();

        it = settings.find(sItem.device);
        if (it != end)
        {
            mbCoreDevice *dev = reinterpret_cast<mbCoreDevice*>(it.value().value<void*>());
            if (dev)
                cmb->setCurrentText(dev->name());
        }

        it = settings.find(sItem.address);
        if (it != end)
        {
            setModbusAddress(it.value());
        }

        it = settings.find(sItem.access            ); if (it != end) fillFormAccess            (it.value());
        it = settings.find(sItem.format            ); if (it != end) fillFormFormat            (it.value());
        it = settings.find(sItem.measureUnit       ); if (it != end) fillFormMeasureUnit       (it.value());
        it = settings.find(sItem.comment           ); if (it != end) fillFormComment           (it.value());
        it = settings.find(sItem.variableLength    ); if (it != end) setVariableLength         (it.value().toInt());
        it = settings.find(sItem.swapBytes         ); if (it != end) fillFormSwapBytes         (it.value());
        it = settings.find(sItem.registerOrder     ); if (it != end) fillFormRegisterOrder     (it.value());
        it = settings.find(sItem.byteArrayFormat   ); if (it != end) fillFormByteArrayFormat   (it.value());
        it = settings.find(sItem.byteArraySeparator); if (it != end) fillFormByteArraySeparator(it.value());
        it = settings.find(sItem.stringLengthType  ); if (it != end) fillFormStringLengthType  (it.value());
        it = settings.find(sItem.stringEncoding    ); if (it != end) fillFormStringEncoding    (it.value());
        it = settings.find(sItem.scaleEnabled      ); if (it != end) fillFormScaleEnabled      (it.value());
        it = settings.find(sItem.scaleRangeEnabled ); if (it != end) fillFormScaleRangeEnabled (it.value());
        it = settings.find(sItem.scaleIn1          ); if (it != end) fillFormScaleIn1          (it.value());
        it = settings.find(sItem.scaleIn2          ); if (it != end) fillFormScaleIn2          (it.value());
        it = settings.find(sItem.scaleOut1         ); if (it != end) fillFormScaleOut1         (it.value());
        it = settings.find(sItem.scaleOut2         ); if (it != end) fillFormScaleOut2         (it.value());
        it = settings.find(sItem.scaleK            ); if (it != end) fillFormScaleK            (it.value());
        it = settings.find(sItem.scaleOffset       ); if (it != end) fillFormScaleOffset       (it.value());

        fillFormEditInner(settings);
        m_ui.spCount->setValue(count);
        m_ui.spCount->setDisabled(true);
    }
    else // new data
    {
        fillFormNewInner(settings);
        deviceChanged(m_ui.cmbDevice->currentIndex());
        m_ui.spCount->setDisabled(false);
    }
}

void mbCoreDialogDataViewItem::fillFormAccess(const QVariant &v)
{
    bool ok;
    auto c = mb::enumAccessValue(v, &ok);
    if (ok)
        m_ui.cmbAccess->setCurrentText(mb::enumAccessKey(c));
}

void mbCoreDialogDataViewItem::fillFormFormat(const QVariant &v)
{
    bool ok;
    mb::Format format = mb::enumFormatValue(v, &ok);
    if (ok)
        m_ui.cmbFormat->setCurrentText(mb::enumFormatKey(format));
}

void mbCoreDialogDataViewItem::fillFormMeasureUnit(const QVariant &v)
{
    m_ui.cmbMeasureUnit->setCurrentText(v.toString());
}

void mbCoreDialogDataViewItem::fillFormComment(const QVariant &v)
{
    m_ui.txtComment->setPlainText(v.toString());
}

void mbCoreDialogDataViewItem::fillFormSwapBytes(const QVariant &v, mbCoreDevice *dev)
{
    QComboBox* cmb = m_ui.cmbSwapBytes;
    if (!dev)
    {
        mbCoreProject* project = mbCore::globalCore()->projectCore();
        if (project)
            dev = project->deviceCore(m_ui.cmbDevice->currentIndex());
    }
    if (dev)
    {
        QString s = QString("Default(%1)").arg(mb::enumSwapDataKey(dev->swapBytes()));
        cmb->setItemText(0, s);
    }
    else
        cmb->setItemText(0, mb::enumSwapDataKey(mb::DefaultSwapData));

    bool ok;
    mb::SwapData e = mb::enumSwapDataValue(v, &ok);
    if (!ok)
        return;
    if (e == mb::DefaultSwapData)
        cmb->setCurrentIndex(0);
    else
        cmb->setCurrentText(mb::enumSwapDataKey(e));
}

void mbCoreDialogDataViewItem::fillFormRegisterOrder(const QVariant &v, mbCoreDevice *dev)
{
    QComboBox* cmb = m_ui.cmbRegisterOrder;
    if (!dev)
    {
        mbCoreProject* project = mbCore::globalCore()->projectCore();
        if (project)
            dev = project->deviceCore(m_ui.cmbDevice->currentIndex());
    }
    if (dev)
    {
        QString s = QString("Default(%1)").arg(mb::toString(dev->registerOrder()));
        cmb->setItemText(0, s);
    }
    else
        cmb->setItemText(0, mb::enumRegisterOrderKey(mb::DefaultRegisterOrder));

    bool ok;
    mb::RegisterOrder e = mb::toRegisterOrder(v, &ok);
    if (!ok)
        return;
    if (e == mb::DefaultRegisterOrder)
        cmb->setCurrentIndex(0);
    else
        cmb->setCurrentText(mb::toString(e));
}

void mbCoreDialogDataViewItem::fillFormByteArrayFormat(const QVariant &v, mbCoreDevice *dev)
{
    QComboBox* cmb = m_ui.cmbByteArrayFormat;
    if (!dev)
    {
        mbCoreProject* project = mbCore::globalCore()->projectCore();
        if (project)
            dev = project->deviceCore(m_ui.cmbDevice->currentIndex());
    }
    if (dev)
    {
        QString s = QString("Default(%1)").arg(mb::enumDigitalFormatKey(dev->byteArrayFormat()));
        cmb->setItemText(0, s);
    }
    else
        cmb->setItemText(0, mb::enumDigitalFormatKey(mb::DefaultDigitalFormat));

    bool ok;
    mb::DigitalFormat e = mb::enumDigitalFormatValue(v, &ok);
    if (!ok)
        return;
    if (e == mb::DefaultDigitalFormat)
        cmb->setCurrentIndex(0);
    else
        cmb->setCurrentText(mb::enumDigitalFormatKey(e));
}

void mbCoreDialogDataViewItem::fillFormByteArraySeparator(const QVariant &v, mbCoreDevice *dev)
{
    QString e = v.toString();

    QLineEdit *ln = m_ui.lnByteArraySeparator;

    if (mb::isDefaultStringValue(e))
    {
        if (!dev)
        {
            mbCoreProject* project = mbCore::globalCore()->projectCore();
            if (project)
                dev = project->deviceCore(m_ui.cmbDevice->currentIndex());
        }
        QString deviceByteArraySeparator;
        if (dev)
            deviceByteArraySeparator = QString("Default(%1)").arg(dev->byteArraySeparatorStr());
        else
            deviceByteArraySeparator = QStringLiteral("Default");
        ln->setText(deviceByteArraySeparator);
        ln->setEnabled(false);
    }
    else
    {
        setNonDefaultByteArraySeparator(e);
        ln->setText(nonDefaultByteArraySeparator());
        ln->setEnabled(true);
    }
}

void mbCoreDialogDataViewItem::fillFormStringLengthType(const QVariant &v, mbCoreDevice *dev)
{
    QComboBox* cmb = m_ui.cmbStringLengthType;
    if (!dev)
    {
        mbCoreProject* project = mbCore::globalCore()->projectCore();
        if (project)
            dev = project->deviceCore(m_ui.cmbDevice->currentIndex());
    }
    if (dev)
    {
        QString s = QString("Default(%1)").arg(mb::enumStringLengthTypeKey(dev->stringLengthType()));
        cmb->setItemText(0, s);
    }
    else
        cmb->setItemText(0, mb::enumStringLengthTypeKey(mb::DefaultStringLengthType));

    bool ok;
    mb::StringLengthType e = mb::enumStringLengthTypeValue(v, &ok);
    if (!ok)
        return;
    if (e == mb::DefaultStringLengthType)
        cmb->setCurrentIndex(0);
    else
        cmb->setCurrentText(mb::enumStringLengthTypeKey(e));
}

void mbCoreDialogDataViewItem::fillFormStringEncoding(const QVariant &v, mbCoreDevice *dev)
{
    QString e = v.toString();
    QComboBox* cmb = m_ui.cmbStringEncoding;
    if (!dev)
    {
        mbCoreProject* project = mbCore::globalCore()->projectCore();
        if (project)
            dev = project->deviceCore(m_ui.cmbDevice->currentIndex());
    }
    if (dev)
    {
        QString s = QString("Default(%1)").arg(mb::fromStringEncoding(dev->stringEncoding()));
        cmb->setItemText(0, s);
    }
    else
        cmb->setItemText(0, mb::Defaults::instance().stringEncodingSpecial);

    if (e == mb::Defaults::instance().stringEncodingSpecial)
        cmb->setCurrentIndex(0);
    else
        cmb->setCurrentText(e);
}

void mbCoreDialogDataViewItem::fillFormScaleEnabled(const QVariant &v)
{
    m_ui.grScale->setChecked(v.toBool());
}

void mbCoreDialogDataViewItem::fillFormScaleRangeEnabled(const QVariant &v)
{
    bool enabled = v.toBool();
    m_ui.grScaleRange->setEnabled(enabled);
}

void mbCoreDialogDataViewItem::fillFormScaleIn1(const QVariant &v)
{
    m_ui.dspScaleIn1->setValue(v.toDouble());
}

void mbCoreDialogDataViewItem::fillFormScaleIn2(const QVariant &v)
{
    m_ui.dspScaleIn2->setValue(v.toDouble());
}

void mbCoreDialogDataViewItem::fillFormScaleOut1(const QVariant &v)
{
    m_ui.dspScaleOut1->setValue(v.toDouble());
}

void mbCoreDialogDataViewItem::fillFormScaleOut2(const QVariant &v)
{
    m_ui.dspScaleOut2->setValue(v.toDouble());
}

void mbCoreDialogDataViewItem::fillFormScaleK(const QVariant &v)
{
    m_ui.dspScaleK->setValue(v.toDouble());
}

void mbCoreDialogDataViewItem::fillFormScaleOffset(const QVariant &v)
{
    m_ui.dspScaleOffset->setValue(v.toDouble());
}

void mbCoreDialogDataViewItem::fillData(MBSETTINGS &settings) const
{
    mbCoreProject *project = mbCore::globalCore()->projectCore();
    if (!project)
        return;

    const Strings &s = Strings::instance();
    const mbCoreDataViewItem::Strings &sItem = mbCoreDataViewItem::Strings::instance();

    mb::Address adr = this->modbusAddress();
    mb::Format format = mb::enumFormatValueByIndex(m_ui.cmbFormat->currentIndex());
    settings[sItem.device] =  QVariant::fromValue<void*>(project->deviceCore(m_ui.cmbDevice->currentIndex()));
    settings[sItem.address] = adr.toString<QString>(Modbus::Address::Notation_Default);
    switch (format)
    {
    case mb::ByteArray:
    case mb::String:
    {
        int len = m_ui.spLength->value();
        settings[sItem.variableLength] = len;
    }
        break;
    default:
        break;
    }
    settings[s.count] = m_ui.spCount->value();
    fillDataAccess(settings, sItem.access);
    fillDataFormat(settings, sItem.format);
    fillDataMeasureUnit(settings, sItem.measureUnit);
    fillDataComment(settings, sItem.comment);
    fillDataSwapBytes(settings, sItem.swapBytes);
    fillDataRegisterOrder(settings, sItem.registerOrder);
    fillDataByteArrayFormat(settings, sItem.byteArrayFormat);
    fillDataByteArraySeparator(settings, sItem.byteArraySeparator);
    fillDataStringLengthType(settings, sItem.stringLengthType);
    fillDataStringEncoding(settings, sItem.stringEncoding);
    fillDataScaleEnabled(settings, sItem.scaleEnabled);
    fillDataScaleRangeEnabled(settings, sItem.scaleRangeEnabled);
    fillDataScaleIn1(settings, sItem.scaleIn1);
    fillDataScaleIn2(settings, sItem.scaleIn2);
    fillDataScaleOut1(settings, sItem.scaleOut1);
    fillDataScaleOut2(settings, sItem.scaleOut2);
    fillDataScaleK(settings, sItem.scaleK);
    fillDataScaleOffset(settings, sItem.scaleOffset);
    fillDataInner(settings);
}

void mbCoreDialogDataViewItem::fillDataAccess(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = mb::enumAccessValue(m_ui.cmbAccess->currentText());
}

void mbCoreDialogDataViewItem::fillDataFormat(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = mb::enumFormatValue(m_ui.cmbFormat->currentText());
}

void mbCoreDialogDataViewItem::fillDataMeasureUnit(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.cmbMeasureUnit->currentText();
}

void mbCoreDialogDataViewItem::fillDataComment(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.txtComment->toPlainText();
}

void mbCoreDialogDataViewItem::fillDataSwapBytes(MBSETTINGS &settings, const QString &key) const
{
    QComboBox* cmb = m_ui.cmbSwapBytes;
    mb::SwapData r = static_cast<mb::SwapData>(cmb->currentIndex()-1);
    settings[key] = mb::enumSwapDataKey(r);
}

void mbCoreDialogDataViewItem::fillDataRegisterOrder(MBSETTINGS &settings, const QString &key) const
{
    QComboBox* cmb = m_ui.cmbRegisterOrder;
    mb::RegisterOrder r = static_cast<mb::RegisterOrder>(cmb->currentIndex()-1);
    settings[key] = mb::toString(r);
}

void mbCoreDialogDataViewItem::fillDataByteArrayFormat(MBSETTINGS &settings, const QString &key) const
{
    QComboBox* cmb = m_ui.cmbByteArrayFormat;
    settings[key] = mb::enumDigitalFormatValueByIndex(cmb->currentIndex());
}

void mbCoreDialogDataViewItem::fillDataByteArraySeparator(MBSETTINGS &settings, const QString &key) const
{
    QString s;
    if (isDefaultByteArraySeparator())
        s = mb::Defaults::instance().default_string_value;
    else
    {
        setNonDefaultByteArraySeparator(m_ui.lnByteArraySeparator->text());
        s = nonDefaultByteArraySeparator();
    }
    settings[key] = s;
}

void mbCoreDialogDataViewItem::fillDataStringLengthType(MBSETTINGS &settings, const QString &key) const
{
    QComboBox* cmb = m_ui.cmbStringLengthType;
    settings[key] = mb::enumStringLengthTypeValueByIndex(cmb->currentIndex());
}

void mbCoreDialogDataViewItem::fillDataStringEncoding(MBSETTINGS &settings, const QString &key) const
{
    QComboBox* cmb = m_ui.cmbStringEncoding;
    if (cmb->currentIndex() == 0)
        settings[key] = mb::Defaults::instance().stringEncodingSpecial;
    else
        settings[key] = cmb->currentText();
}

void mbCoreDialogDataViewItem::fillDataScaleEnabled(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.grScale->isChecked();
}

void mbCoreDialogDataViewItem::fillDataScaleRangeEnabled(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.grScaleRange->isChecked();
}

void mbCoreDialogDataViewItem::fillDataScaleIn1(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.dspScaleIn1->value();
}

void mbCoreDialogDataViewItem::fillDataScaleIn2(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.dspScaleIn2->value();
}

void mbCoreDialogDataViewItem::fillDataScaleOut1(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.dspScaleOut1->value();
}

void mbCoreDialogDataViewItem::fillDataScaleOut2(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.dspScaleOut2->value();
}

void mbCoreDialogDataViewItem::fillDataScaleK(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.dspScaleK->value();
}

void mbCoreDialogDataViewItem::fillDataScaleOffset(MBSETTINGS &settings, const QString &key) const
{
    settings[key] = m_ui.dspScaleOffset->value();
}

mb::Format mbCoreDialogDataViewItem::format() const
{
    return mb::enumFormatValueByIndex(m_ui.cmbFormat->currentIndex());
}

int mbCoreDialogDataViewItem::bitFieldLength() const
{
    auto f = format();
    switch (f)
    {
    case mb::BinBits:
    case mb::OctBits:
    case mb::DecBits:
    case mb::HexBits:
        return m_addressWidget->bitFieldLength();
    default:
        return m_bitFieldLength;
    }
}

void mbCoreDialogDataViewItem::setBitFieldLength(int len)
{
    m_bitFieldLength = len;
    switch(format())
    {
    case mb::BinBits:
    case mb::OctBits:
    case mb::DecBits:
    case mb::HexBits:
        m_addressWidget->setBitFieldLength(len);
        break;
    }
}

void mbCoreDialogDataViewItem::setNonDefaultByteArraySeparator(const QString &s) const
{
    m_nonDefaultByteArraySeparator = mb::makeEscapeSequnces(s);
}

void mbCoreDialogDataViewItem::fillFormEditInner(const MBSETTINGS &/*settings*/)
{
    // base implementation do nothing
}

void mbCoreDialogDataViewItem::fillFormNewInner(const MBSETTINGS &/*settings*/)
{
    // base implementation do nothing
}

void mbCoreDialogDataViewItem::fillDataInner(MBSETTINGS &/*settings*/) const
{
    // base implementation do nothing
}

mb::Address mbCoreDialogDataViewItem::modbusAddress() const
{
    return m_addressWidget->getAddress();
}

void mbCoreDialogDataViewItem::setModbusAddress(const QVariant &v)
{
    auto adr = mb::toAddress(v.toString());
    m_addressWidget->setAddress(adr);
    formatChanged(m_ui.cmbFormat->currentIndex());
}

void mbCoreDialogDataViewItem::setModbusAddresNotation(int notation)
{
    m_addressWidget->setAddressNotation(notation);
}

void mbCoreDialogDataViewItem::deviceChanged(int i)
{
    mbCoreProject *project = mbCore::globalCore()->projectCore();
    if (!project)
        return;
    mbCoreDevice *dev = project->deviceCore(i);

    mb::SwapData bo = mb::enumSwapDataValueByIndex(m_ui.cmbSwapBytes->currentIndex());
    fillFormSwapBytes(bo, dev);

    mb::RegisterOrder ro = mb::enumRegisterOrderValueByIndex(m_ui.cmbRegisterOrder->currentIndex());
    fillFormRegisterOrder(ro, dev);

    mb::DigitalFormat byteArrayFormat = mb::enumDigitalFormatValueByIndex(m_ui.cmbByteArrayFormat->currentIndex());
    fillFormByteArrayFormat(byteArrayFormat, dev);

    if (isDefaultByteArraySeparator())
        fillFormByteArraySeparator(mb::Defaults::instance().default_string_value, dev);

    mb::StringLengthType slt = mb::enumStringLengthTypeValueByIndex(m_ui.cmbStringLengthType->currentIndex());
    fillFormStringLengthType(slt, dev);

    QString se = mb::Defaults::instance().stringEncodingSpecial;
    if (m_ui.cmbStringEncoding->currentIndex() != 0)
        se = m_ui.cmbStringEncoding->currentText();
    fillFormStringEncoding(se, dev);
}

void mbCoreDialogDataViewItem::adrTypeChanged(int i)
{
    Modbus::MemoryType type = mb::memoryType(i);
    switch (type)
    {
    case Modbus::Memory_0x:
    case Modbus::Memory_1x:
        m_ui.cmbFormat->setCurrentText(mb::enumFormatKey(mb::Bin16));
        m_ui.cmbFormat->setEnabled(false);
        break;
    case Modbus::Memory_3x:
    case Modbus::Memory_4x:
        m_ui.cmbFormat->setEnabled(true);
        break;
    default:
        break;
    }
}

void mbCoreDialogDataViewItem::formatChanged(int i)
{
    mb::Format f = mb::enumFormatValueByIndex(i);
    auto adrType = m_addressWidget->getAddress().type();

    if (((m_formatLast == mb::ByteArray) || (m_formatLast == mb::String)) && !((f == mb::ByteArray) || (f == mb::String)))
    {
        //m_variableLength = m_ui.spLength->value();
        m_ui.spLength->disconnect(this);
    }
    else if (isBitFieldFormat(m_formatLast) && !isBitFieldFormat(f)) 
    {
        m_bitFieldLength = m_addressWidget->bitFieldLength();
    }

    bool en;
    switch (f)
    {
    case mb::Bit:
        en = (adrType == Modbus::Memory_3x || adrType == Modbus::Memory_4x);
        m_addressWidget->setBitVisible(en);
        m_addressWidget->setBitOffsetEnabled(en);
        m_addressWidget->setBitFieldLengthEnabled(false);
        m_addressWidget->setBitFieldLength(1);
        break;
    case mb::BinBits:
    case mb::OctBits:
    case mb::DecBits:
    case mb::HexBits:
        if (!mb::isBitFieldFormat(m_formatLast))
        {
            m_addressWidget->setBitFieldLength(m_bitFieldLength);
        }
        en = (adrType == Modbus::Memory_3x || adrType == Modbus::Memory_4x);
        m_addressWidget->setBitVisible(en);
        m_addressWidget->setBitOffsetEnabled(en);
        m_addressWidget->setBitFieldLengthVisible(true);
        m_addressWidget->setBitFieldLengthEnabled(true);
        break;
    case mb::ByteArray:
    case mb::String:
        m_addressWidget->setBitVisible(false);
        if ((m_formatLast != mb::ByteArray) && (m_formatLast != mb::String))
        {
            this->connect(m_ui.spLength, SIGNAL(valueChanged(int)), SLOT(lengthChanged(int)));
        }
        m_ui.spLength->setEnabled(true);
        m_ui.spLength->setValue(m_variableLength);
        break;
    default:
        m_addressWidget->setBitVisible(false);
        m_ui.spLength->setValue(static_cast<int>(mb::sizeofFormat(f)));
        m_ui.spLength->setEnabled(false);
        m_addressWidget->setBitOffsetEnabled(false);
        m_addressWidget->setBitFieldLengthEnabled(false);
        break;
    }

    m_formatLast = f;
}

void mbCoreDialogDataViewItem::bitFieldLengthChanged(int i)
{
    m_bitFieldLength = i;
}

void mbCoreDialogDataViewItem::lengthChanged(int i)
{
    m_variableLength = i;
}

void mbCoreDialogDataViewItem::togleDefaultByteArraySeparator()
{
    if (isDefaultByteArraySeparator())
        fillFormByteArraySeparator(nonDefaultByteArraySeparator());
    else
        fillFormByteArraySeparator(mb::Defaults::instance().default_string_value);
}

void mbCoreDialogDataViewItem::setScaleRangeEnabled(bool enabled)
{
    if (enabled)
        recalcScale();
    m_ui.dspScaleK->setEnabled(!enabled);
    m_ui.dspScaleOffset->setEnabled(!enabled);
}

void mbCoreDialogDataViewItem::recalcScale()
{
    if (!m_ui.grScaleRange->isChecked())
        return;
    double k, offset;
    mb::rangeToK_Offset(m_ui.dspScaleIn1->value(),
                        m_ui.dspScaleIn2->value(),
                        m_ui.dspScaleOut1->value(),
                        m_ui.dspScaleOut2->value(),
                        k,
                        offset);
    m_ui.dspScaleK->setValue(k);
    m_ui.dspScaleOffset->setValue(offset);
}

void mbCoreDialogDataViewItem::setVariableLength(int len)
{
    mb::Format format = mb::enumFormatValueByIndex(m_ui.cmbFormat->currentIndex());
    m_variableLength = len;
    switch (format)
    {
    case mb::ByteArray:
    case mb::String:
        m_ui.spLength->setValue(m_variableLength);
        break;
    default:
        break;
    }
}

bool mbCoreDialogDataViewItem::isDefaultByteArraySeparator() const
{
    return !m_ui.lnByteArraySeparator->isEnabled();
}

