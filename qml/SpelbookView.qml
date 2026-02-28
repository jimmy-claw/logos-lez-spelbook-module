import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

/**
 * SpelbookView — main SPELbook registry browser panel.
 *
 * Expects context properties:
 *   - spelbookModel  : SpelbookListModel*
 *   - spelbookModule : LezSpelbookModulePlugin*
 */
Item {
    id: root

    property int currentView: 0   // 0=list, 1=register
    property string lastError: ""

    // ── Root background ────────────────────────────────────────────────────
    Rectangle {
        anchors.fill: parent
        color: Theme.palette.background
    }

    // ── Header ─────────────────────────────────────────────────────────────
    Rectangle {
        id: header
        anchors { left: parent.left; right: parent.right; top: parent.top }
        height: 56
        color: Theme.palette.backgroundSecondary

        RowLayout {
            anchors { fill: parent; leftMargin: Theme.spacing.large; rightMargin: Theme.spacing.large }
            spacing: 10

            Text {
                text: "\u2B21 SPELbook"
                color: Theme.palette.primary
                font { pixelSize: 18; bold: true; family: "monospace" }
            }

            Rectangle {
                visible: spelbookModel.count > 0
                width: countText.implicitWidth + Theme.spacing.medium
                height: 20
                radius: 10
                color: Theme.palette.backgroundSecondary

                Text {
                    id: countText
                    anchors.centerIn: parent
                    text: spelbookModel.count + " programs"
                    color: Theme.palette.textSecondary
                    font.pixelSize: 11
                }
            }

            Item { Layout.fillWidth: true }

            // Refresh
            Button {
                text: "\u21BA"
                visible: root.currentView === 0
                onClicked: {
                    var result = spelbookModule.listPrograms("", "http://localhost:9000")
                    spelbookModel.loadFromJson(result)
                }
                contentItem: Text {
                    text: parent.text
                    color: Theme.palette.primary
                    font.pixelSize: 18
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: parent.hovered ? Theme.palette.backgroundSecondary : "transparent"
                    radius: Theme.spacing.tiny
                }
                width: 32; height: 32
            }

            // Register button
            Button {
                text: "+ Register"
                visible: root.currentView === 0
                onClicked: root.currentView = 1
                contentItem: Text {
                    text: parent.text
                    color: Theme.palette.primary
                    font.pixelSize: 13
                    horizontalAlignment: Text.AlignHCenter
                }
                background: Rectangle {
                    color: parent.hovered ? Theme.palette.backgroundSecondary : "transparent"
                    radius: Theme.spacing.tiny
                    border { color: Theme.palette.primary; width: 1 }
                }
                height: 30
            }
        }
    }

    // ── Body ────────────────────────────────────────────────────────────────
    Item {
        anchors {
            left: parent.left; right: parent.right
            top: header.bottom; bottom: parent.bottom
        }

        // ── VIEW 0: Program List ────────────────────────────────────────────
        Item {
            anchors.fill: parent
            visible: root.currentView === 0

            // Empty state
            Column {
                anchors.centerIn: parent
                spacing: Theme.spacing.medium
                visible: spelbookModel.count === 0

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: "\u2B21"
                    color: Theme.palette.textTertiary
                    font.pixelSize: 48
                }
                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: "No programs registered"
                    color: Theme.palette.textTertiary
                    font.pixelSize: 15
                }
            }

            ListView {
                id: programList
                anchors { fill: parent; margins: Theme.spacing.medium }
                spacing: Theme.spacing.small
                clip: true
                model: spelbookModel

                ScrollBar.vertical: ScrollBar {}

                delegate: ProgramCard {
                    width: programList.width
                    programName:    model.name       || ""
                    programVersion: model.version    || ""
                    programAuthor:  model.author     || ""
                    programId:      model.programId  || ""
                    idlCid:         model.idlCid     || ""
                }
            }
        }

        // ── VIEW 1: Register Form ──────────────────────────────────────────
        RegisterForm {
            anchors.fill: parent
            visible: root.currentView === 1

            onCancelled: root.currentView = 0

            onSubmitRequested: function(argsJson) {
                var result = spelbookModule.registerProgram(argsJson, walletPath, "http://localhost:9000")
                var parsed = JSON.parse(result)
                if (parsed.success) {
                    root.currentView = 0
                    var listResult = spelbookModule.listPrograms("", "http://localhost:9000")
                    spelbookModel.loadFromJson(listResult)
                } else {
                    root.lastError = parsed.error || "Registration failed"
                }
            }
        }
    }

    // Auto-load
    Component.onCompleted: {
        var result = spelbookModule.listPrograms("", "http://localhost:9000")
        spelbookModel.loadFromJson(result)
    }
}
