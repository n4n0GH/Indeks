<!--
    SPDX-FileCopyrightText: 2026 n4n0
    SPDX-License-Identifier: CC0-1.0
-->

# The Window

Indeks has one window. It is divided into the toolbar at the top, the sidebar on the left,
the list of documents with the preview in the middle, and the side panel on the right.

![The main window](images/main-window.png)

## Toolbar

From left to right, the toolbar holds at first:

- **The sidebar button** (`Ctrl+B` or `F9`), which shows and hides the sidebar.
- **Buttons for commands:** *Add*, *New*, *Add Tag…*, *Add to Group…*, *Pin*, *Open File* and
  *Move to Trash*.
- **The search field** (`Ctrl+F`). See *Finding*.
- **The filter button** (`Ctrl+Alt+F`), which opens the filter bar, and *Save Search…*.
- **The Preview button**, with a menu that says whether there is a preview and where: *No
  Preview*, *Preview Below Documents* or *Preview Beside Documents*; see *Preview*.
- **The side panel button** (`Ctrl+Shift+B` or `F11`).
- **The menu**, which holds every command, sorted into *Go*, *Document*, *Preview*, *Sidebar*
  and *Scripts*.

The sidebar button, the side panel button and the menu keep their places. Everything
between them is yours to arrange, the search field included.

**The Add menu.** *Add Indexed Folder…*, *Add Remote Location…*, *Add Database…* and *New
Database…*.

**The New menu.** New plain text, Markdown and formatted documents and *New Document from
Clipboard…*; *New Group…*, *New Tag…*, *New Rule…* and *New Script…*; and *New To-Do…*.

**Arranging the toolbar.** Right-click the toolbar and choose *Configure Toolbar…*. See
*Settings → Toolbar*. Buttons that do not fit the window move into a menu.

## Sidebar

The sidebar is the panel on the left. It has tabs at its top, shown by their icons: at
first *Database* and *Automation*. `Ctrl+B` or `F9` shows and hides it: it slides in and out
at its edge of the window, and the middle of the window takes the room. Which tabs it has is
yours to say; see *Arranging the panels* below.

### The Database tab

This tab chooses what the list shows. Its sections can be folded with the arrow before
their title, and put into another order: drag a section by its title, *Smart Searches* or
*Tags* for instance, to where it is to stand; a line shows where that is. The places at the
top, from *Inbox* to *Trash*, stay where they are. The numbers on the right count the documents in each entry. They are worked
out in the background: in a large database they follow a change a moment later, and after a
database was opened they appear a moment after the entries.

- **Inbox:** Documents that still need your attention.
- **All Documents:** Everything in the open database.
- **Pinned:** Documents you pinned.
- **Trash:** Documents you removed, and documents whose file went away.
- **Smart Searches:** Searches with a name and an icon, which always list what matches at
  the moment. A database starts out with *Added Today*, *Added This Week*, *Not in a Group*,
  *Untagged*, *Annotated* and *Duplicates*; they are yours to change and to delete, and the
  searches you save stand beside them. *Missing Files* appears here when there are any. See
  *Finding → Smart searches*.
- **Groups:** Your groups, with groups inside groups indented.
- **Tags:** Your tags.
- **Locations:** *Local Storage*, which lists the documents that are stored in Indeks' own
  folder, and the indexed folders and servers. A location that cannot be reached is marked.

**Context menus.** A right-click on an entry offers what can be done with it: *Edit…*,
*Delete…*, *New Subgroup…*, *New Smart Search…*, *Update Now*, *Show in File Manager*,
*Empty Trash…*, *Save Search…*. A right-click on a section title offers to make a new entry of that kind.

**Dropping.** Documents dragged from the list can be dropped onto a group, a tag, the inbox
or the trash.

### The Automation tab

This tab has two entries, *Rules* and *Scripts*, with the number of each. A click on the
tab or on one of the two makes the middle of the window about them instead of about
documents:

- **The list** shows the rules or the scripts of the open database, where the documents are
  listed otherwise.
- **Where the preview is**, the rule or script that is selected in the list is shown and can
  be changed. *Save* in the bar above it stores the changes.

`Ctrl+5` goes to the rules and `Ctrl+6` to the scripts. The *Database* tab, an entry of
it, a search, or any of the commands that go to documents, such as *Go to Inbox*, brings
the documents back. What you were changing stays as it was until you return. See
*Automation*.

Commands and keys for documents rest while the middle of the window is about rules or
scripts: `Del` removes the selected rule or script then, not a document.

**The database button.** The bottom of the sidebar names the open database, and at its
right end how much room the database takes on the disk: its folder with the index, the
documents made in Indeks and the working copies. The number is brought up to date every
minute. A click lists the other databases; a right-click offers *Rename Database…*,
*Databases…*, *Add Database…* and *New Database…*.

**The activity display.** While Indeks opens a database, reads files, recognises text,
fetches remote files or runs scripts, a line above the database button says what it is
doing. A click on it lists the file being worked on and everything that waits.

The database button and the activity display stand at the bottom of the panel that has the
*Database* tab, should you move that tab to the other side.

*Opening database…* stands there, with the name of the database, from the moment the window
comes up or another database is switched to until its list of documents and the numbers in
the sidebar are there. In a small database that is over before it can be read; in one of
some hundred thousand documents it takes a few seconds, the first time after the computer
was started most of all. The window can be used meanwhile.

*Listing documents…* stands there, with the name of the entry, when a list takes more than a
moment to come: the duplicates among some hundred thousand documents take about a second.
What the list showed before stays, dimmed, until the new one is there. A search through the
text of all documents that takes that long says *Searching…*.

## List of documents

The list shows the documents of the entry selected in the sidebar, narrowed down by the
search field and the filters. It shows them as rows with columns, or as thumbnails in a
grid; see *Thumbnails* below.

**The bar above the documents** is always there, as high as the bar above the preview:

- On the left, how many documents are listed, and how many of them are selected.
- **Sort By:** What the documents are sorted by, *Name*, *Type*, *Date Modified*, *Date
  Added*, *Size*, *From*, *Location*, *Pages* or *Comment*, and whether *Descending*.
- **List** and **Thumbnails:** The two ways of showing the documents.
- **The slider:** How large the documents are shown: the height of the rows of the list,
  in three steps, or the size of the thumbnails. It is left out where the bar is narrow.

**Selecting.** Click a document to select it. `Ctrl`-click adds or removes one, `Shift`-click
selects a range, `Ctrl+A` selects all. The arrow keys, `Page Up`, `Page Down`, `Home` and
`End` move the selection.

**Sorting.** Click a column title to sort by it; click again to turn the order around. The
*Sort By* menu of the bar does the same, and is the way to sort the thumbnails.

**Marks in a row.** A pin marks a pinned document, a note sign one with a comment, notes or
drawings. A struck-out name with a warning sign means the file is missing. A faded row with
its name in italics is a document that no longer belongs in this list; see *Organising →
Documents stay in view*.

**Mailboxes.** A mailbox has an arrow before its name. Click it, or press the right arrow
key, to list its messages below it. The left arrow key closes it again.

**The context menu.** A right-click on a document offers the commands for it: opening,
tagging, grouping, pinning, notes, to-dos, linked documents, editing, text recognition,
scripts, inbox and trash.

**Dragging.** Documents can be dragged onto the sidebar and into other applications. A folder
dragged in from elsewhere becomes an indexed location; single files are not taken.

### Columns

Right-click the column titles, or choose *Choose List Columns and Row Height…* from the menu,
to say what the list shows beside the name: *Type*, *Tags*, *Groups*, *From*, *Location*,
*Comment*, *Pages*, *Modified*, *Added* and *Size*.

- **Order:** Drag a title sideways to move its column. The other columns step aside.
- **Width:** Drag the line before a title to make its column wider or narrower.
- **Too many columns:** If more columns are chosen than fit, all of them shrink a little.
  Only when that is not enough are some left out, and the menu says how many.
- **Row height:** *Compact*, *Normal* or *Tall*.

**Every view has its own columns.** The inbox can show other columns than a group, a tag or a
smart search. The menu names the view it is for.

- A view you have not chosen columns for shows the standard ones.
- Ticking or moving a column changes the view you are looking at, and no other.
- *Use Standard Columns Here* takes a view back to the standard.
- *Use These Columns in All Views* makes what you see the standard for every view.
- *Reset Columns and Rows in All Views* returns everything to how it was at first.

Column widths and the row height are the same in every view.

### Thumbnails

*Thumbnails* in the bar above the documents, or the command *Show Documents as Thumbnails*,
shows the documents as small pictures in a grid, with their names below; *List* goes back
to rows and columns. Indeks remembers which it was.

![Documents as thumbnails](images/grid.png)

- **What a thumbnail shows:** A picture is shown as itself, a PDF as its first page, a text
  file, Markdown and tables among them, as the beginning of its text on a sheet. Every other
  document, an e-mail or an Office document for one, is shown as the icon of its type, and
  so is every document until its thumbnail is made. A picture or a first page that the
  preview shows turned, because it was scanned the wrong way round or because you turned
  it, is turned in its thumbnail too.
- **Size:** The slider in the bar, `Ctrl` with the mouse wheel over the grid, or the commands
  *Larger Thumbnails* and *Smaller Thumbnails*. The tiles share the width of the grid.
- **Sorting:** The *Sort By* menu of the bar.
- **Everything else is as in the list:** selecting with the mouse and the arrow keys, which
  move left, right, up and down here, the context menu, dragging, a double click to open
  (see *Settings → Opening Documents* for where it opens).
  The marks for pinned, annotated and missing documents stand at the upper right corner of
  a tile. A mailbox has a button at its upper left corner that shows and hides its messages.
- **A name that is cut short** is shown in full when the pointer rests on the tile.

Thumbnails are made in the background, a few at a time, and only of files that can be read
on this computer at that moment: not of files on a server, and not of files of a location
that is not connected. They are kept in the cache folder of Indeks, so that they are there
at once the next time, and removed when they were not looked at for three months. Where the
search words were found is not shown in the grid; switch to the list for that.

## Preview

The preview shows the selected document. `F10` shows and hides it. Drag the border between
list and preview to change its size.

**Below or beside the list.** The *Preview* button in the toolbar, and *Menu → Preview*,
offer three choices:

- **No Preview:** The list has the room to itself.
- **Preview Below Documents:** As at first.
- **Preview Beside Documents:** The preview stands to the right of the list, which suits a
  wide screen: the list keeps its full height, and a page is shown larger.

The menu marks the one that holds. The button keeps its icon whichever it is. Indeks
remembers the choice.

- Beside the list the preview takes half of the room until you drag the border.
- The list is narrower then. If its columns no longer fit, some are left out; see *List of
  documents*.
- The commands *Show Preview* and *Preview Beside the List* are still there for the command
  bar and for keys; *Preview Beside the List* shows the preview if it was hidden.

![A PDF in the preview with a sticky note](images/preview.png)

**The bar above the preview** is always there:

- On the left, a word about the document: pages, pixels, rows, or a hint.
- *Edit*, which is called *Edit Text* for text documents and *Draw on Document* for PDFs,
  pictures and Office documents (`Ctrl+E`).
- *Add Note…* (`Ctrl+Shift+M`). On PDFs, pictures and Office documents this is a button
  with a menu: *Add Note…* for a note on the whole document and *Add Sticky* for a note
  stuck to a place.
- What the viewer of this kind of document offers, such as *Copy Selected Text*.
- *Show Unformatted* or *View Raw* (`Ctrl+U`), where a document is laid out for reading,
  and *Show Recognized Text* for a scan.
- The zoom.

Pages and pictures can be turned with a right-click on them, or with *Turn Page Clockwise*
(`Ctrl+R`) and *Turn Page Counterclockwise* (`Ctrl+Shift+R`); see *Documents → Scanned
pages*.

Buttons that do not fit move into a menu at the end of the bar.

### Preview windows

A document can also be shown in a window of its own, beside the main window: for looking at
several documents at once, or for working without the preview in the main window at all
(*No Preview*).

![A document in a preview window](images/preview-window.png)

- **Opening one:** *Open in Preview Window* (`Shift+Return`), in the context menu of a
  document and in the command bar. A double click and `Enter` do the same if you say so
  under *Settings → Opening Documents*.
- **One window for each document.** Several selected documents open a window each, up to
  ten at a time. A document that has a window already gets that window brought to the
  front.
- **The bar** is that of the preview, and does all it does there: *Draw on Document* or
  *Edit Text*, *Add Note…* with *Add Sticky*, what the viewer offers, *Show Unformatted*,
  the zoom. Before these stand three buttons more:
  - *Open in …* opens the document in its usual application.
  - *New To-Do…* writes down a to-do about this document.
  - The magnifying glass opens *Find in Document* beside the page, which is what the *Find*
    tab of the side panel is in the main window.
- **Keys** are those of the main window: `Ctrl+E` to draw or write, `Ctrl+Shift+M` for a
  note, `Ctrl+D` to find, `F3` and `Shift+F3` to step through what was found, `Ctrl++`,
  `Ctrl+-` and `Ctrl+0` to zoom, `Ctrl+U`, `Ctrl+R`, `Ctrl+Return`. `Ctrl+W` closes the
  window.
- **What you do in a preview window is done to the document**, as in the main window:
  drawings, notes and changed text are there wherever the document is shown next.
- **Size:** A new window opens as large as the last one you closed.
- **Closing the main window** closes the preview windows with it, and so does opening
  another database. A window whose document leaves the index closes by itself.

> **Note:** Work on a document in one place at a time. Text that is being written in a
> preview window and in the main window at once is saved by whichever finishes last.

## Side panel

The side panel is the panel on the right. At first it has two areas, one above the other,
each with its tabs at the top: *Information* and *Find* above, and *To-Do* below.
`Ctrl+Shift+B` or `F11` shows and hides the panel, which slides in and out like the
sidebar. Which tabs it has, and in which area, is yours to say; see *Arranging the panels*
below.

### Information

This tab shows what Indeks knows about the selected document.

- **Facts:** Name, type, size, when it was modified and added, where it is, which location it
  belongs to, and metadata found in the file, such as the author or the number of pages.
- **Tags:** Type into the field to add a tag; click the cross on a tag to remove it.
- **Groups:** The groups the document is in, with a button to add it to another.
- **Linked Documents:** The documents this one is linked to. Click a name to go to that
  document; the button beside it removes the link. *Manage Linked Documents…* finds
  documents to link. See *Organising → Linked documents*.
- **Comment:** A free text about the document. Comments are searchable.
- **Notes:** The notes on the document, with a button to add one. A note that is stuck to a
  page says so; a click on *On page 3* turns to that page.
- **Messages:** A warning when the file is missing or the location is not connected.

With several documents selected, the tab offers to tag and group all of them at once, and
to link them with one another.

### To-Do

This tab is the list of things to do. It has the lower area of the side panel to itself at
first, so that the list stays in view while the tabs above it change. See
*Organising → To-dos*.

![The to-do list, in the lower area of the side panel](images/todo.png)

### Find

This tab, with the magnifying glass, searches within the document that is shown in the
preview: a field for what to find, the number of places it stands at with arrows to step
through them, and those places as a list. See *Finding → Finding inside a document*.

## Arranging the panels

The tabs of the sidebar and the side panel are not tied to their panel. Each of the five,
*Database*, *Automation*, *Information*, *To-Do* and *Find*, can be put into either panel,
and each panel can show two of them at once, one above the other.

**Drag a tab** to where its view is to be. While you drag, the place the view would take
is marked:

![A tab being dragged to the lower part of the sidebar](images/panel-drag.png)

- **Along its row of tabs:** A line shows between which tabs it goes. This is how the tabs
  are put in order.
- **Onto another row of tabs, or the view below it:** The tab joins the tabs of that area,
  in the other panel or the other area of its own.
- **Onto the lower part of a panel** that has only one area: The tab gets an area of its
  own there, below the others.
- **To the edge of the window** where a panel is hidden or has no tabs: A strip appears
  there while you drag; the tab goes into that panel, and the panel is shown.

**Or right-click a tab:**

![The menu of a tab](images/panel-menu.png)

- **Move to Right Panel**, **Move to Left Panel:** Puts the tab into the other panel, as
  the last tab of its upper area.
- **Split Below:** Gives the tab the lower area of its panel: a second row of tabs with its
  own view below it. Further tabs that you split below join it there. The last tab of the
  upper area stays where it is.
- **Merge to Top:** Puts a tab of the lower area back among those of the upper one. When
  the last one has gone, so has the lower area.

Drag the line between the two areas to say how much of the panel each gets. A panel without
tabs is not shown.

**Areas with one tab.** A row with a single tab says little. *Settings → Panels → Hide the
tab bar where there is only one view*, or the command of the same name, leaves it out: the
view takes the whole area. There is no tab to drag or to right-click then; move such a view
with the commands named below, or switch the setting off for the moment. Another tab can
still be dragged into the area, and the row of tabs is back as soon as there are two.

The rows of tabs are as high as the bars above the documents and the preview, so that the
three stand in one line across the window.

The same commands are in the command bar, with the name of the tab in them, such as *Move
To-Do to the Left Panel*, *Split Find Below in Its Panel* or *Move the Find Tab One Place to
the Left*. *Reset Sidebar and Side Panel* puts everything back where it was at first. Indeks remembers the arrangement, and which tab
each area shows.

## Command bar

`Ctrl+Alt+I` opens the command bar. It lists every function of Indeks. Type a few letters of
a command's name and press `Enter` to run it.

![The command bar](images/command-bar.png)

Every script has an entry of its own there, *Run Script “name”*.

## Messages

Indeks reports what it did in short messages at the bottom of the window, for example that a
rule was applied or that files went to the trash. They go away by themselves.
