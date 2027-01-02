/*
 * Copyright (C) 2022-2027 Slava Monich <slava@monich.com>
 * Copyright (C) 2022 Jolla Ltd.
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

#include "YubiKeyAppSettings.h"
#include "YubiKeyAuthDataModel.h"
#include "YubiKeyDefs.h"
#include "YubiKey.h"
#include "YubiKeyImportModel.h"
#include "YubiKeyIo.h"
#include "YubiKeyIoManager.h"
#include "YubiKeyNdefHandler.h"
#include "YubiKeyOpTracker.h"
#include "YubiKeyOtp.h"
#include "YubiKeyOtpListModel.h"
#include "YubiKeyOtpSearchModel.h"
#include "YubiKeyToken.h"
#include "YubiKeyUtil.h"

#include "QrCodeScanner.h"

#include "NfcAdapter.h"
#include "NfcMode.h"
#include "NfcSystem.h"

#include "HarbourDebug.h"
#include "HarbourTheme.h"
#include "HarbourSingleImageProvider.h"

#include "gutil_log.h"

#include <sailfishapp.h>

#include <QtCore/QScopedPointer>
#include <QtGui/QGuiApplication>
#include <QtQuick>

static void register_types(const char* uri, int v1 = 1, int v2 = 0)
{
#define REGISTER_TYPE(uri, v1, v2, Class) \
    qmlRegisterType<Class>(uri, v1, v2, #Class)
#define REGISTER_SINGLETON_TYPE(uri, v1, v2, Class) \
    qmlRegisterSingletonType<Class>(uri, v1, v2, #Class, \
    Class::createSingleton)
#define REGISTER_UNCREATABLE_TYPE(uri, v1, v2, Class) \
    qmlRegisterUncreatableType<Class>(uri, v1, v2, #Class, \
    QString())

    REGISTER_SINGLETON_TYPE(uri, v1, v2, NfcAdapter);
    REGISTER_SINGLETON_TYPE(uri, v1, v2, NfcSystem);
    REGISTER_SINGLETON_TYPE(uri, v1, v2, YubiKeyAppSettings);
    REGISTER_SINGLETON_TYPE(uri, v1, v2, YubiKeyUtil);
    REGISTER_TYPE(uri, v1, v2, HarbourSingleImageProvider);
    REGISTER_TYPE(uri, v1, v2, NfcMode);
    REGISTER_TYPE(uri, v1, v2, YubiKey);
    REGISTER_TYPE(uri, v1, v2, YubiKeyAuthDataModel);
    REGISTER_TYPE(uri, v1, v2, YubiKeyImportModel);
    REGISTER_TYPE(uri, v1, v2, YubiKeyIoManager);
    REGISTER_TYPE(uri, v1, v2, YubiKeyNdefHandler);
    REGISTER_TYPE(uri, v1, v2, YubiKeyOpTracker);
    REGISTER_TYPE(uri, v1, v2, YubiKeyOtpListModel);
    REGISTER_TYPE(uri, v1, v2, YubiKeyOtpSearchModel);
    REGISTER_TYPE(uri, v1, v2, QrCodeScanner);
    REGISTER_UNCREATABLE_TYPE(uri, v1, v2, YubiKeyIo);

    qRegisterMetaType<YubiKeyOtp>();
    qRegisterMetaType<YubiKeyToken>();
    qRegisterMetaType<QList<YubiKeyOtp> >();
    qRegisterMetaType<QList<YubiKeyToken> >();
}

int main(int argc, char *argv[])
{
    QScopedPointer<QCoreApplication> app(SailfishApp::application(argc, argv));

    app->setApplicationName(YUBIKEY_APP_NAME);
    register_types(YUBIKEY_APP_QML_IMPORT, 1, 0);

    // Load translations
    QLocale locale;
    QTranslator* tr = new QTranslator(app.data());
#ifdef OPENREPOS
    // OpenRepos build has settings applet
    const QString transDir("/usr/share/translations");
#else
    const QString transDir = SailfishApp::pathTo("translations").toLocalFile();
#endif
    const QString transFile(YUBIKEY_APP_NAME);
    if (tr->load(locale, transFile, "-", transDir) ||
        tr->load(transFile, transDir)) {
        HDEBUG("Loaded translations from" << qPrintable(transDir));
        app->installTranslator(tr);
    } else {
        HDEBUG("Failed to load translator for" << locale);
        delete tr;
    }

#ifdef DEBUG
    gutil_log_default.level = GLOG_LEVEL_VERBOSE;
#endif

    // Create the view
    QScopedPointer<QQuickView> view(SailfishApp::createView());

    // Initialize the view and show it
    view->setTitle(qtTrId("yubikey-app_name"));
    view->setSource(SailfishApp::pathTo("qml/main.qml"));
    view->showFullScreen();

    return app->exec();
}
