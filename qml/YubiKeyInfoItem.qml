import QtQuick 2.0
import Sailfish.Silica 1.0

Column {
    property string yubiKeyId
    property int yubiKeySerial
    property string yubiKeyFirmware
    property alias bottomPadding: bottom.height

    Label {
        anchors.horizontalCenter: parent.horizontalCenter
        font.pixelSize: Theme.fontSizeSmall
        color: Theme.secondaryHighlightColor
        visible: yubiKey.yubiKeySerial !== 0
        //: Card info label
        //% "Serial: %1"
        text: qsTrId("yubikey-info-serial").arg(yubiKeySerial)
    }

    Label {
        anchors.horizontalCenter: parent.horizontalCenter
        font.pixelSize: Theme.fontSizeSmall
        color: Theme.secondaryHighlightColor
        visible: yubiKey.yubiKeyVersionString !== ""
        //: Card info label
        //% "Firmware: %1"
        text: qsTrId("yubikey-info-firmware").arg(yubiKeyFirmware)
    }

    Label {
        anchors.horizontalCenter: parent.horizontalCenter
        font.pixelSize: Theme.fontSizeSmall
        color: Theme.secondaryHighlightColor
        text: yubiKeyId
    }

    Item {
        id: bottom

        width: 1
        visible: height > 0
    }
}
