// SPDX-FileCopyrightText: 2026 n4n0
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.formcard as FormCard

// How documents are opened from the list: what a double click does.
FormCard.FormCardPage {
    id: root

    title: i18nc("@title:window", "Opening Documents")

    FormCard.FormHeader {
        title: i18nc("@title:group", "A double click on a document opens it")
    }
    FormCard.FormCard {
        FormCard.FormRadioDelegate {
            text: i18nc("@option:radio", "In the application for its kind of file")
            description: i18nc("@info", "The application your system opens such files with, as a file manager would.")
            checked: !Config.doubleClickOpensWindow
            onToggled: if (checked) {
                Config.doubleClickOpensWindow = false;
                Config.save();
            }
        }
        FormCard.FormRadioDelegate {
            text: i18nc("@option:radio", "In a preview window of Indeks")
            description: i18nc("@info", "A window of its own that shows the document as the preview does, with everything that can be done there. Each document gets its own window.")
            checked: Config.doubleClickOpensWindow
            onToggled: if (checked) {
                Config.doubleClickOpensWindow = true;
                Config.save();
            }
        }
    }
    FormCard.FormSectionText {
        text: i18nc("@info", "Enter in the list of documents does the same as a double click. Whichever is chosen here, the other is always at hand: “Open File” (Ctrl+Enter) opens the selected documents in their applications, and “Open in Preview Window” (Shift+Enter) in windows of Indeks. Both are in the context menu of a document.")
    }
}
