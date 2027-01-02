NAME = yubikey
PREFIX = harbour

TARGET = $${PREFIX}-$${NAME}
CONFIG += sailfishapp link_pkgconfig
PKGCONFIG += sailfishapp mlite5 glib-2.0 gobject-2.0 gio-unix-2.0
QT += qml quick dbus multimedia concurrent

!CONFIG(yubikey_disable_usb) {
    PKGCONFIG += libusb-1.0
    DEFINES += YUBIKEY_USB
}

DEFINES += NFCDC_NEED_PEER_SERVICE=0
QMAKE_CXXFLAGS += -Wno-unused-parameter
QMAKE_CFLAGS += -Wno-unused-parameter
LIBS += -ldl

TARGET_DATA_DIR = /usr/share/$${TARGET}

CONFIG(debug, debug|release) {
    DEFINES += DEBUG HARBOUR_DEBUG
} else {
    QMAKE_CXXFLAGS += -flto -fPIC
    QMAKE_CFLAGS += -flto -fPIC
    QMAKE_LFLAGS += -flto -fPIC
}

equals(QT_ARCH, arm64){
    message(Linking with OpenSSL)
    PKGCONFIG += libcrypto
}

# Directories

HARBOUR_LIB_DIR = $${_PRO_FILE_PWD_}/harbour-lib
LIBGLIBUTIL_DIR = $${_PRO_FILE_PWD_}/libglibutil
LIBGNFCDC_DIR = $${_PRO_FILE_PWD_}/libgnfcdc
LIBQNFCDC_DIR = $${_PRO_FILE_PWD_}/libqnfcdc
FOIL_DIR = $${_PRO_FILE_PWD_}/foil
ZBAR_DIR = $${_PRO_FILE_PWD_}/zbar/zbar

# Files

OTHER_FILES += \
    harbour.yubikey.conf \
    _harbour-yubikey.conf \
    *.desktop \
    qml/*.js \
    qml/*.qml \
    qml/images/*.svg \
    qml/components/*.js \
    qml/components/*.qml \
    icons/*.svg \
    translations/*.ts

# App

INCLUDEPATH += \
    src

HEADERS += \
    src/QrCodeDecoder.h \
    src/QrCodeScanner.h \
    src/YubiKey.h \
    src/YubiKeyAppSettings.h \
    src/YubiKeyAuth.h \
    src/YubiKeyAuthDataModel.h \
    src/YubiKeyDefs.h \
    src/YubiKeyConstants.h \
    src/YubiKeyImportModel.h \
    src/YubiKeyIo.h \
    src/YubiKeyIoManager.h \
    src/YubiKeyNdefHandler.h \
    src/YubiKeyNfcIo.h \
    src/YubiKeyOp.h \
    src/YubiKeyOpQueue.h \
    src/YubiKeyOpTracker.h \
    src/YubiKeyOtp.h \
    src/YubiKeyOtpListModel.h \
    src/YubiKeyOtpSearchModel.h \
    src/YubiKeySettings.h \
    src/YubiKeyToken.h \
    src/YubiKeyTypes.h \
    src/YubiKeyUtil.h

SOURCES += \
    src/main.cpp \
    src/QrCodeDecoder.cpp \
    src/QrCodeScanner.cpp \
    src/YubiKey.cpp \
    src/YubiKeyAppSettings.cpp \
    src/YubiKeyAuth.cpp \
    src/YubiKeyAuthDataModel.cpp \
    src/YubiKeyImportModel.cpp \
    src/YubiKeyIo.cpp \
    src/YubiKeyIoManager.cpp \
    src/YubiKeyNdefHandler.cpp \
    src/YubiKeyNfcIo.cpp \
    src/YubiKeyOp.cpp \
    src/YubiKeyOpQueue.cpp \
    src/YubiKeyOpTracker.cpp \
    src/YubiKeyOtp.cpp \
    src/YubiKeyOtpListModel.cpp \
    src/YubiKeyOtpSearchModel.cpp \
    src/YubiKeySettings.cpp \
    src/YubiKeyToken.cpp \
    src/YubiKeyUtil.cpp

# USB

!CONFIG(yubikey_disable_usb) {
HEADERS += \
    src/YubiKeyUsbIo.h \

SOURCES += \
    src/YubiKeyUsbIo.cpp \

OTHER_FILES += \
    00-harbour-yubikey.rules
}


# libfoil

LIBFOIL_DIR = $${FOIL_DIR}/libfoil
LIBFOIL_INCLUDE = $${LIBFOIL_DIR}/include
LIBFOIL_SRC = $${LIBFOIL_DIR}/src
LIBFOIL_OPENSSL_SRC = $${LIBFOIL_SRC}/openssl

INCLUDEPATH += \
    $${LIBFOIL_INCLUDE} \
    $${LIBFOIL_SRC}

HEADERS += \
    $${LIBFOIL_INCLUDE}/*.h

SOURCES += \
    $${LIBFOIL_SRC}/foil_digest.c \
    $${LIBFOIL_SRC}/foil_digest_sha1.c \
    $${LIBFOIL_SRC}/foil_digest_sha256.c \
    $${LIBFOIL_SRC}/foil_digest_sha512.c \
    $${LIBFOIL_SRC}/foil_hmac.c \
    $${LIBFOIL_SRC}/foil_input.c \
    $${LIBFOIL_SRC}/foil_input_mem.c \
    $${LIBFOIL_SRC}/foil_input_base64.c \
    $${LIBFOIL_SRC}/foil_kdf.c \
    $${LIBFOIL_SRC}/foil_output.c \
    $${LIBFOIL_SRC}/foil_random.c \
    $${LIBFOIL_SRC}/foil_util.c \
    $${LIBFOIL_OPENSSL_SRC}/foil_openssl_digest_sha1.c \
    $${LIBFOIL_OPENSSL_SRC}/foil_openssl_digest_sha256.c \
    $${LIBFOIL_OPENSSL_SRC}/foil_openssl_digest_sha512.c \
    $${LIBFOIL_OPENSSL_SRC}/foil_openssl_random.c

# libglibutil

LIBGLIBUTIL_SRC = $${LIBGLIBUTIL_DIR}/src
LIBGLIBUTIL_INCLUDE = $${LIBGLIBUTIL_DIR}/include

INCLUDEPATH += \
    $${LIBGLIBUTIL_INCLUDE}

HEADERS += \
    $${LIBGLIBUTIL_INCLUDE}/*.h

SOURCES += \
    $${LIBGLIBUTIL_SRC}/gutil_log.c \
    $${LIBGLIBUTIL_SRC}/gutil_misc.c \
    $${LIBGLIBUTIL_SRC}/gutil_strv.c

# libgnfcdc

LIBGNFCDC_INCLUDE = $${LIBGNFCDC_DIR}/include
LIBGNFCDC_SRC = $${LIBGNFCDC_DIR}/src
LIBGNFCDC_SPEC = $${LIBGNFCDC_DIR}/spec

INCLUDEPATH += \
    $${LIBGNFCDC_INCLUDE}

HEADERS += \
    $${LIBGNFCDC_INCLUDE}/*.h \
    $${LIBGNFCDC_SRC}/*.h

SOURCES += \
    $${LIBGNFCDC_SRC}/nfcdc_adapter.c \
    $${LIBGNFCDC_SRC}/nfcdc_base.c \
    $${LIBGNFCDC_SRC}/nfcdc_daemon.c \
    $${LIBGNFCDC_SRC}/nfcdc_default_adapter.c \
    $${LIBGNFCDC_SRC}/nfcdc_error.c \
    $${LIBGNFCDC_SRC}/nfcdc_isodep.c \
    $${LIBGNFCDC_SRC}/nfcdc_log.c \
    $${LIBGNFCDC_SRC}/nfcdc_tag.c \
    $${LIBGNFCDC_SRC}/nfcdc_util.c

OTHER_FILES += \
    $${LIBGNFCDC_SPEC}/org.sailfishos.nfc.Adapter.xml \
    $${LIBGNFCDC_SPEC}/org.sailfishos.nfc.Daemon.xml \
    $${LIBGNFCDC_SPEC}/org.sailfishos.nfc.IsoDep.xml \
    $${LIBGNFCDC_SPEC}/org.sailfishos.nfc.Tag.xml

defineTest(generateStub) {
    target_base = org_sailfishos_nfc_$${1}
    gen_base = org.sailfishos.nfc.$${1}
    xml = $${LIBGNFCDC_SPEC}/$${gen_base}.xml
    cmd = gdbus-codegen --generate-c-code $${gen_base} $${xml}

    gen_h = $${gen_base}.h
    gen_c = $${gen_base}.c
    target_gen = $${target_base}_gen
    target_dep = $${target_base}_dep

    $${target_gen}.target = $${gen_c}
    $${target_gen}.depends = $${xml}
    $${target_gen}.commands = $${cmd}
    export($${target_gen}.target)
    export($${target_gen}.depends)
    export($${target_gen}.commands)

    $${target_dep}.target = $$relative_path($${LIBGNFCDC_SRC}/$${2}.c,$${OUT_PWD})
    $${target_dep}.depends = $${gen_c}
    export($${target_dep}.target)
    export($${target_dep}.depends)

    GENERATED_SOURCES += $${gen_c}
    PRE_TARGETDEPS += $${gen_c}
    QMAKE_EXTRA_TARGETS += $${target_gen} $${target_dep}

    export(GENERATED_SOURCES)
    export(PRE_TARGETDEPS)
    export(QMAKE_EXTRA_TARGETS)
}

generateStub(Adapter,nfcdc_adapter)
generateStub(Daemon,nfcdc_daemon)
generateStub(IsoDep,nfcdc_isodep)
generateStub(Settings,nfcdc_daemon)
generateStub(Tag,nfcdc_tag)

# libqnfcdc

LIBQNFCDC_INCLUDE = $${LIBQNFCDC_DIR}/include
LIBQNFCDC_SRC = $${LIBQNFCDC_DIR}/src

INCLUDEPATH += \
    $${LIBQNFCDC_INCLUDE}

HEADERS += \
    $${LIBQNFCDC_INCLUDE}/NfcAdapter.h \
    $${LIBQNFCDC_INCLUDE}/NfcMode.h \
    $${LIBQNFCDC_INCLUDE}/NfcSystem.h

SOURCES += \
    $${LIBQNFCDC_SRC}/NfcAdapter.cpp \
    $${LIBQNFCDC_SRC}/NfcMode.cpp \
    $${LIBQNFCDC_SRC}/NfcSystem.cpp

# harbour-lib

HARBOUR_LIB_INCLUDE = $${HARBOUR_LIB_DIR}/include
HARBOUR_LIB_SRC = $${HARBOUR_LIB_DIR}/src
HARBOUR_LIB_QML = $${HARBOUR_LIB_DIR}/qml

INCLUDEPATH += \
    $${HARBOUR_LIB_INCLUDE}

HEADERS += \
    $${HARBOUR_LIB_INCLUDE}/HarbourBase32.h \
    $${HARBOUR_LIB_INCLUDE}/HarbourDebug.h \
    $${HARBOUR_LIB_INCLUDE}/HarbourParentSignalQueueObject.h \
    $${HARBOUR_LIB_INCLUDE}/HarbourProtoBuf.h \
    $${HARBOUR_LIB_INCLUDE}/HarbourSingleImageProvider.h \
    $${HARBOUR_LIB_INCLUDE}/HarbourUtil.h

SOURCES += \
    $${HARBOUR_LIB_SRC}/HarbourBase32.cpp \
    $${HARBOUR_LIB_SRC}/HarbourProtoBuf.cpp \
    $${HARBOUR_LIB_SRC}/HarbourSingleImageProvider.cpp \
    $${HARBOUR_LIB_SRC}/HarbourUtil.cpp

HARBOUR_QML_COMPONENTS = \
    $${HARBOUR_LIB_QML}/HarbourHighlightEffect.qml \
    $${HARBOUR_LIB_QML}/HarbourHighlightIcon.qml \
    $${HARBOUR_LIB_QML}/HarbourIconButton.qml \
    $${HARBOUR_LIB_QML}/HarbourMarqueeText.qml \
    $${HARBOUR_LIB_QML}/HarbourPasswordInputField.qml \
    $${HARBOUR_LIB_QML}/HarbourTextFlip.qml

OTHER_FILES += $${HARBOUR_QML_COMPONENTS}

qml_components.files = $${HARBOUR_QML_COMPONENTS}
qml_components.path = $${TARGET_DATA_DIR}/qml/harbour
INSTALLS += qml_components

# openssl

!equals(QT_ARCH, arm64){
SOURCES += \
    $${HARBOUR_LIB_SRC}/libcrypto.c
}

# zbar

INCLUDEPATH += \
    $${ZBAR_DIR}/include \
    $${ZBAR_DIR}/zbar

LIBS += zbar/libzbar.a

# Config files

dbus_config.files = $${_PRO_FILE_PWD_}/harbour.yubikey.conf
dbus_config.path = /etc/dbus-1/system.d
INSTALLS += dbus_config

nfcd_config.files = $${_PRO_FILE_PWD_}/_harbour-yubikey.conf
nfcd_config.path = /etc/nfcd/ndef-handlers
INSTALLS += nfcd_config

!CONFIG(yubikey_disable_usb) {
    udev_config.files = $${_PRO_FILE_PWD_}/00-harbour-yubikey.rules
    udev_config.path = /lib/udev/rules.d/
    INSTALLS += udev_config
}

# Icons

ICON_SIZES = 86 108 128 172 256
for(s, ICON_SIZES) {
    icon_target = icon_$${s}
    icon_dir = icons/$${s}x$${s}
    $${icon_target}.files = $${icon_dir}/$${TARGET}.png
    $${icon_target}.path = /usr/share/icons/hicolor/$${s}x$${s}/apps
    INSTALLS += $${icon_target}
}

# Translations

TRANSLATIONS_PATH = $${TARGET_DATA_DIR}/translations
TRANSLATION_IDBASED = -idbased
TRANSLATION_SOURCES = \
  $${_PRO_FILE_PWD_}/qml

defineTest(addTrFile) {
    rel = translations/$${1}
    OTHER_FILES += $${rel}.ts
    export(OTHER_FILES)

    in = $${_PRO_FILE_PWD_}/$$rel
    out = $${OUT_PWD}/$$rel

    s = $$replace(1,-,_)
    lupdate_target = lupdate_$$s
    qm_target = qm_$$s

    $${lupdate_target}.commands = lupdate -noobsolete -locations none $${TRANSLATION_SOURCES} -ts \"$${in}.ts\" && \
        mkdir -p \"$${OUT_PWD}/translations\" &&  [ \"$${in}.ts\" != \"$${out}.ts\" ] && \
        cp -af \"$${in}.ts\" \"$${out}.ts\" || :

    $${qm_target}.path = $$TRANSLATIONS_PATH
    $${qm_target}.depends = $${lupdate_target}
    $${qm_target}.commands = lrelease $$TRANSLATION_IDBASED \"$${out}.ts\" && \
        $(INSTALL_FILE) \"$${out}.qm\" $(INSTALL_ROOT)$${TRANSLATIONS_PATH}/

    QMAKE_EXTRA_TARGETS += $${lupdate_target} $${qm_target}
    INSTALLS += $${qm_target}

    export($${lupdate_target}.commands)
    export($${qm_target}.path)
    export($${qm_target}.depends)
    export($${qm_target}.commands)
    export(QMAKE_EXTRA_TARGETS)
    export(INSTALLS)
}

LANGUAGES = fr it nb ru sv

addTrFile($${TARGET})
for(l, LANGUAGES) {
    addTrFile($${TARGET}-$$l)
}

qm.path = $$TRANSLATIONS_PATH
qm.CONFIG += no_check_exist
INSTALLS += qm
