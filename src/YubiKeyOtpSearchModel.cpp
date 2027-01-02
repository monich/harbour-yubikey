/*
 * Copyright (C) 2027 Slava Monich <slava@monich.com>
 *
 * You may use this file under the terms of the BSD license as follows:
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer
 *     in the documentation and/or other materials provided with the
 *     distribution.
 *
 *  3. Neither the names of the copyright holders nor the names of its
 *     contributors may be used to endorse or promote products derived
 *     from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDERS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * The views and conclusions contained in the software and documentation
 * are those of the authors and should not be interpreted as representing
 * any official policies, either expressed or implied.
 */

#include "YubiKeyOtpSearchModel.h"

#include "HarbourDebug.h"

// ==========================================================================
// YubiKeyOtpSearchModel::Private
// ==========================================================================

class YubiKeyOtpSearchModel::Private
{
public:
    void updateFilterRole(QSortFilterProxyModel*);
    static int findRole(const QAbstractItemModel*, const QString&);

public:
    QString iFilterRoleName;
};

void
YubiKeyOtpSearchModel::Private::updateFilterRole(
    QSortFilterProxyModel* aModel)
{
    const int role = findRole(aModel->sourceModel(), iFilterRoleName);

    aModel->setFilterRole((role >= 0) ? role : Qt::DisplayRole);
}

/* static */
int
YubiKeyOtpSearchModel::Private::findRole(
    const QAbstractItemModel* aModel,
    const QString& aRole)
{
    if (aModel && !aRole.isEmpty()) {
        const QByteArray roleName(aRole.toUtf8());
        const QHash<int,QByteArray> roleMap(aModel->roleNames());
        QHashIterator<int,QByteArray> it(roleMap);

        if (it.findNext(roleName)) {
            HDEBUG(aRole << it.key());
            return it.key();
        }
        HDEBUG("Unknown role" << aRole);
    }
    return -1;
}

// ==========================================================================
// YubiKeyOtpSearchModel
// ==========================================================================

YubiKeyOtpSearchModel::YubiKeyOtpSearchModel(
    QObject* aParent) :
    QSortFilterProxyModel(aParent),
    iPrivate(new Private())
{
    setDynamicSortFilter(true);
    setFilterCaseSensitivity(Qt::CaseInsensitive);
}

YubiKeyOtpSearchModel::~YubiKeyOtpSearchModel()
{
    delete iPrivate;
}

void
YubiKeyOtpSearchModel::setSourceModel(
    QAbstractItemModel* aModel)
{
    QAbstractItemModel* source = sourceModel();

    if (source != aModel) {
        QSortFilterProxyModel::setSourceModel(aModel);
        iPrivate->updateFilterRole(this);
    }
}

QString
YubiKeyOtpSearchModel::filterRoleName() const
{
    return iPrivate->iFilterRoleName;
}

void
YubiKeyOtpSearchModel::setFilterRoleName(
    QString aRoleName)
{
    if (iPrivate->iFilterRoleName != aRoleName) {
        iPrivate->iFilterRoleName = aRoleName;
        iPrivate->updateFilterRole(this);
        Q_EMIT filterRoleNameChanged();
    }
}
