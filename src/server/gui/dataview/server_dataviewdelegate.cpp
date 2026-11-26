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
#include "server_dataviewdelegate.h"

#include <QComboBox>

#include <project/server_dataview.h>

#include "server_dataviewui.h"

mbServerDataViewDelegate::mbServerDataViewDelegate(mbServerDataViewUi *ui, QObject *parent) :
    mbCoreDataViewDelegate(ui, parent)
{
}

QWidget *mbServerDataViewDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    int type = m_ui->getColumnTypeByIndex(index);
    switch (type)
    {
    case mbCoreDataView::Access:
    {
        QStringList ls = mb::enumAccessKeyList();
        QComboBox *cmb = new QComboBox(parent);
        Q_FOREACH (const QString &s, ls)
            cmb->addItem(s);
        return cmb;
    }
    default:
        return mbCoreDataViewDelegate::createEditor(parent, option, index);
    }
}
