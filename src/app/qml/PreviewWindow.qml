// SPDX-FileCopyrightText: 2026 n4n0
// SPDX-License-Identifier: GPL-2.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

// A window of its own that shows one document as the preview in the main window does, with
// the bar across the top and all that can be done there: zooming, drawing, writing, notes,
// the file as it is. For those who would rather not have the preview in the window all the
// time, and for looking at several documents side by side: there is one of these for every
// document that is opened this way (Main.qml keeps count of them).
//
// It stands by itself beside the main window, which it does not belong to as a dialog
// would; but it closes with it, since it is the main window that the application lives in.
//
// What the application's commands do to the document that is selected in the main window
// is done here to this window's document by commands of its own (PreviewPane with
// `standalone`), and by the shortcuts below, which are the ones the user gave the
// application's commands.
Kirigami.AbstractApplicationWindow {
    id: root

    required property Actions actions
    /** The document this window shows. */
    required property real documentId
    /** The words the document was found by when it was opened, to be marked in it. */
    property var searchTerms: []

    readonly property string documentName: pane.shownInfo.name ?? App.library.documentInfo(documentId).name ?? ""

    title: documentName
    // Beside the main window, not above it.
    transientParent: null
    width: Config.previewWindowWidth > 0 ? Config.previewWindowWidth : Kirigami.Units.gridUnit * 56
    height: Config.previewWindowHeight > 0 ? Config.previewWindowHeight : Kirigami.Units.gridUnit * 46
    minimumWidth: Kirigami.Units.gridUnit * 20
    minimumHeight: Kirigami.Units.gridUnit * 14

    onClosing: {
        // What is being written is kept, and the next window opens as large as this one was.
        pane.closeViewer();
        if (visibility === Window.Windowed && (Config.previewWindowWidth !== width || Config.previewWindowHeight !== height)) {
            Config.previewWindowWidth = width;
            Config.previewWindowHeight = height;
            Config.save();
        }
    }

    // A document that left the index has nothing to show any more.
    Connections {
        target: App.library
        function onChanged(): void {
            if (App.library.documentInfo(root.documentId).id === undefined) {
                root.close();
            }
        }
    }

    function showFind(): void {
        findPane.shown = true;
        findPane.focusField();
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        PreviewPane {
            id: pane

            Layout.fillWidth: true
            Layout.fillHeight: true
            actions: root.actions
            standalone: true
            fixedDocumentId: root.documentId
            searchTerms: root.searchTerms
            findText: findPane.wanted
            extraActions: [
                Kirigami.Action {
                    text: i18nc("@action", "Find in Document…")
                    icon.name: "search"
                    displayHint: Kirigami.DisplayHint.IconOnly
                    checkable: true
                    checked: findPane.shown
                    onTriggered: {
                        if (findPane.shown) {
                            findPane.shown = false;
                        } else {
                            root.showFind();
                        }
                        checked = Qt.binding(() => findPane.shown);
                    }
                }
            ]
            onNoteRequested: noteDialog.ask(root.documentId, root.documentName)
            onTodoRequested: todoDialog.ask(root.documentId)
        }

        Kirigami.Separator {
            Layout.fillHeight: true
            visible: findPane.shown
        }

        // What the Find tab of the side panel is in the main window.
        FindPane {
            id: findPane

            property bool shown: false
            // What it asks the preview to find: what is typed there, while it is in view.
            readonly property string wanted: shown ? text : ""

            Layout.fillHeight: true
            Layout.preferredWidth: Kirigami.Units.gridUnit * 15
            visible: shown
            actions: root.actions
            preview: pane
            previousAction: Kirigami.Action {
                text: i18nc("@action", "Find Previous in Document")
                icon.name: "go-up"
                onTriggered: pane.findPrevious()
            }
            nextAction: Kirigami.Action {
                text: i18nc("@action", "Find Next in Document")
                icon.name: "go-down"
                onTriggered: pane.findNext()
            }
        }
    }

    NoteDialog {
        id: noteDialog
    }
    TodoDialog {
        id: todoDialog
    }

    // The keys of the application's commands, for what they do in this window.
    Shortcut {
        sequences: App.shortcutsOf("view_zoom_in")
        onActivated: pane.zoomIn()
    }
    Shortcut {
        sequences: App.shortcutsOf("view_zoom_out")
        onActivated: pane.zoomOut()
    }
    Shortcut {
        sequences: App.shortcutsOf("view_zoom_reset")
        onActivated: pane.zoomReset()
    }
    Shortcut {
        sequences: App.shortcutsOf("view_raw")
        onActivated: pane.toggleRaw()
    }
    Shortcut {
        sequences: App.shortcutsOf("view_turn_right")
        onActivated: pane.turnPage(90)
    }
    Shortcut {
        sequences: App.shortcutsOf("view_turn_left")
        onActivated: pane.turnPage(-90)
    }
    Shortcut {
        sequences: App.shortcutsOf("doc_edit")
        onActivated: pane.toggleWork()
    }
    Shortcut {
        sequences: App.shortcutsOf("doc_note")
        onActivated: noteDialog.ask(root.documentId, root.documentName)
    }
    Shortcut {
        sequences: App.shortcutsOf("doc_open")
        onActivated: App.openExternally(root.documentId)
    }
    Shortcut {
        sequences: App.shortcutsOf("doc_find")
        onActivated: root.showFind()
    }
    Shortcut {
        sequences: App.shortcutsOf("find_next")
        onActivated: pane.findNext()
    }
    Shortcut {
        sequences: App.shortcutsOf("find_previous")
        onActivated: pane.findPrevious()
    }
    Shortcut {
        sequences: [StandardKey.Close]
        onActivated: root.close()
    }
}
