// SPDX-FileCopyrightText: 2026 n4n0
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QByteArray>
#include <QObject>
#include <QString>
#include <QThreadPool>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

namespace Indeks
{

/**
 * The user's list of things to do, and the calendar file that is kept of it.
 *
 * A part of Library (Library::todos()), which is where the user interface gets it from:
 * `App.library.todos`. It is a class of its own because it is a subject of its own. A to-do
 * may be about a document, and that is all it has to do with the rest of the library; what
 * follows from it comes and goes through the three places named at the end.
 *
 * Like Library, this lives in the main thread and works on its connection to the index.
 */
class Todos : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Part of Library")
public:
    explicit Todos(QObject *parent = nullptr);
    ~Todos() override;

    /**
     * The list, those that are still open first and of them the ones that are due soonest.
     * Each has: id, text, done, due (2026-11-30, or empty), dueText, state ("overdue", "soon"
     * or empty), and, if it is about a document, documentId, documentName, documentIcon and
     * documentTrashed.
     */
    Q_INVOKABLE QVariantList all() const;
    /**
     * From how many days before its day a to-do counts as due soon. With none, only what is
     * due today does.
     */
    static constexpr int MaxWarningDays = 365;
    int warningDays() const
    {
        return m_warningDays;
    }
    void setWarningDays(int days);
    /** How many are "open", how many of those are due "soon" or "overdue", and how many "done". */
    Q_INVOKABLE QVariantMap counts() const;
    Q_INVOKABLE QVariantMap todo(qint64 id) const;
    /** @p due as 2026-11-30, or empty for something that has no day. */
    Q_INVOKABLE qint64 add(const QString &text, qint64 documentId = 0, const QString &due = QString());
    Q_INVOKABLE void update(qint64 id, const QString &text, qint64 documentId, const QString &due);
    Q_INVOKABLE void setDone(qint64 id, bool done);
    Q_INVOKABLE void remove(qint64 id);
    /** Takes what is done off the list; returns how many that were. */
    Q_INVOKABLE int removeDone();

    /**
     * Whether the to-dos of this database that are open and have a deadline are kept as a
     * calendar file in its folder, for calendar programs to show (see TodoCalendar). The file
     * follows the list: a to-do that is done, or lost its day, is no longer in it. This is
     * set for each database, in the database, so that whoever opens it keeps the file up.
     * Turning it off removes the file.
     */
    Q_INVOKABLE bool calendarEnabled() const;
    Q_INVOKABLE void setCalendarEnabled(bool enabled);
    /** Where that file is, whether it is kept or not. */
    Q_INVOKABLE QString calendarFile() const;
    /** Why the file could not be written the last time; empty if it could. */
    Q_INVOKABLE QString calendarProblem() const
    {
        return m_calendarProblem;
    }
    /** What calendar programs are to call the calendar. */
    void setCalendarName(const QString &name);
    /** Writes the calendar now, if there is something to write, and waits until it is there. */
    void flushCalendar();

    // What Library tells this, which alone knows of documents and of databases ---------------
    /**
     * Has the calendar written shortly, once for all that changes until then. The list
     * asks for it by itself; Library does when documents change, whose names are in it.
     */
    void scheduleCalendar();
    /** The open database is about to be left: its calendar is brought up to date first. */
    void aboutToLeaveDatabase();
    /** Another database is open, with other to-dos and a calendar of its own. */
    void databaseChanged();
    /** The folder of the database cannot be reached: nothing is written until it can. */
    void setDatabaseLost(bool lost);

Q_SIGNALS:
    void changed();
    /** Whether the calendar is kept, where, or what is wrong with it. */
    void calendarChanged();
    /**
     * A to-do let go of a document, which may have been kept for it alone; see
     * Store::hasUserData(). Library looks whether it is to go.
     */
    void documentReleased();

private:
    void writeCalendar();

    int m_warningDays = 3;
    bool m_databaseLost = false;

    // The calendar is written away from the user interface, one write after the other: the
    // folder of a database may be on a server that takes its time.
    QThreadPool m_calendarPool;
    QTimer m_calendarTimer;
    QString m_calendarName;
    QString m_calendarProblem;
    QString m_calendarPath; ///< where m_calendarWritten was sent to
    QByteArray m_calendarWritten; ///< what was last sent there: the same again is not written
};

}
