import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

/**
 * RegisterForm — form to register a new program in the SPELbook registry.
 */
Item {
    id: root

    property string walletPath: ""
    property string submitError: ""

    signal submitRequested(string argsJson)
    signal cancelled()

    Rectangle {
        anchors.fill: parent
        color: Theme.palette.background
    }

    ColumnLayout {
        anchors {
            fill: parent
            margins: Theme.spacing.large
        }
        spacing: Theme.spacing.medium

        // Header
        RowLayout {
            spacing: Theme.spacing.small
            Button {
                text: "\u2190 Back"
                onClicked: root.cancelled()
                contentItem: Text {
                    text: parent.text
                    color: Theme.palette.primary
                    font.pixelSize: 13
                }
                background: Rectangle { color: "transparent" }
            }
            Text {
                text: "Register Program"
                color: Theme.palette.text
                font { pixelSize: 16; bold: true }
            }
        }

        // Form fields
        component FormField : ColumnLayout {
            property string label: ""
            property alias text: input.text
            property bool required: false
            spacing: 4
            Layout.fillWidth: true

            Text {
                text: parent.label + (parent.required ? " *" : "")
                color: Theme.palette.textSecondary
                font.pixelSize: 12
            }
            TextField {
                id: input
                Layout.fillWidth: true
                color: Theme.palette.text
                font.pixelSize: 13
                background: Rectangle {
                    color: Theme.palette.backgroundTertiary
                    border { color: Theme.palette.borderSecondary; width: 1 }
                    radius: Theme.spacing.tiny
                }
            }
        }

        FormField { id: nameField;      label: "Name";       required: true }
        FormField { id: versionField;   label: "Version";    required: true }
        FormField { id: programIdField; label: "Program ID"; required: true }
        FormField { id: descField;      label: "Description" }
        FormField { id: idlCidField;    label: "IDL CID" }
        FormField { id: walletField;    label: "Wallet Path"; required: true }

        // Error
        Text {
            visible: root.submitError.length > 0
            text: "\u26A0 " + root.submitError
            color: Theme.palette.error
            font.pixelSize: 12
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        // Submit
        Button {
            text: "Submit"
            enabled: nameField.text.length > 0 && versionField.text.length > 0
                     && programIdField.text.length > 0 && walletField.text.length > 0
            onClicked: {
                root.walletPath = walletField.text
                var args = JSON.stringify({
                    name:        nameField.text,
                    version:     versionField.text,
                    program_id:  programIdField.text,
                    description: descField.text,
                    idl_cid:     idlCidField.text
                })
                root.submitRequested(args)
            }
            contentItem: Text {
                text: parent.text
                color: parent.enabled ? "#FFFFFF" : Theme.palette.textTertiary
                font.pixelSize: 14
                horizontalAlignment: Text.AlignHCenter
            }
            background: Rectangle {
                color: parent.enabled ? Theme.palette.primary : Theme.palette.backgroundSecondary
                radius: Theme.spacing.tiny
            }
            Layout.fillWidth: true
            height: 40
        }

        Item { Layout.fillHeight: true }
    }
}
