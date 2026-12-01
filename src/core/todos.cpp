// SPDX-FileCopyrightText: 2026 n4n0
// SPDX-License-Identifier: GPL-2.0-or-later

#include "todos.h"

#include "database.h"
#include "indeks_core_debug.h"
#include "paths.h"
#include "store.h"
#include "todocalendar.h"
#include "types.h"

#include <KLocalizedString>

#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QLocale>
#include <QMimeDatabase>
#include <QSqlQuery>
#include <QUrl>
#include <QUuid>

using namespace Qt::StringLiterals;

namespace Indeks
{

Todos::Todos(QObject *parent)
    : QObject(parent)
{
    m_calendarPool.setMaxThreadCount(1);
    // The calendar follows the list; Library says when the documents the to-dos are about
    // change, whose names are in it (scheduleCalendar()).
    m_calendarTimer.setSingleShot(true);
    m_calendarTimer.setInterval(400);
    connect(&m_calendarTimer, &QTimer::timeout, this, &Todos::writeCalendar);
    connect(this, &Todos::changed, this, &Todos::scheduleCalendar);
    scheduleCalendar();
}

Todos::~Todos()
{
    // What is on its way to the file is not to come back to something that is gone.
    m_calendarPool.waitForDone();
}

void Todos::aboutToLeaveDatabase()
{
    // What changed in the to-dos of this database goes into its calendar before it is closed.
    flushCalendar();
    m_calendarProblem.clear();
}

void Todos::databaseChanged()
{
    Q_EMIT changed();
    Q_EMIT calendarChanged();
}

void Todos::setDatabaseLost(bool lost)
{
    m_databaseLost = lost;
}

namespace
{
QDate todoDay(const QString &due)
{
    return QDate::fromString(due.trimmed(), Qt::ISODate);
}

/** @p warningDays: from how many days before it is due a to-do is pointed out. */
QVariantMap readTodo(const QSqlQuery &query, int warningDays)
{
    // id, text, doc_id, due, done, document's name, mime, kind, trashed
    static const QMimeDatabase mimeDatabase;
    QVariantMap todo{
        {u"id"_s, query.value(0).toLongLong()},
        {u"text"_s, query.value(1).toString()},
        {u"done"_s, query.value(4).toBool()},
        {u"due"_s, QString()},
        {u"dueText"_s, QString()},
        {u"state"_s, QString()},
        {u"documentId"_s, 0},
    };
    const QDate due = todoDay(query.value(3).toString());
    if (due.isValid()) {
        const qint64 days = QDate::currentDate().daysTo(due);
        todo[u"due"_s] = due.toString(Qt::ISODate);
        todo[u"dueText"_s] = days == 0 ? i18nc("@info when a to-do is due", "Today")
            : days == 1                ? i18nc("@info when a to-do is due", "Tomorrow")
            : days == -1               ? i18nc("@info when a to-do was due", "Yesterday")
                                       : QLocale().toString(due, QLocale::ShortFormat);
        if (!todo.value(u"done"_s).toBool()) {
            todo[u"state"_s] = days < 0 ? u"overdue"_s : days <= warningDays ? u"soon"_s : QString();
        }
    }
    // Only a document that is still in the index: the name is none otherwise.
    if (!query.value(5).isNull()) {
        const QString mimeType = query.value(6).toString();
        const QMimeType mime = mimeDatabase.mimeTypeForName(mimeType);
        todo[u"documentId"_s] = query.value(2).toLongLong();
        todo[u"documentName"_s] = query.value(5).toString();
        todo[u"documentIcon"_s] = isContainerMimeType(mimeType) ? u"folder-mail"_s : mime.isValid() ? mime.iconName() : u"text-x-generic"_s;
        todo[u"documentTrashed"_s] = query.value(8).toInt() != 0;
    }
    return todo;
}

const QString TodoColumns = u"t.id, t.text, t.doc_id, t.due, t.done, d.name, d.mime, d.kind, d.trashed"_s;
}

void Todos::setWarningDays(int days)
{
    days = qBound(0, days, MaxWarningDays);
    if (days != m_warningDays) {
        m_warningDays = days;
        // The same to-dos, but other ones stand out now.
        Q_EMIT changed();
    }
}

QVariantList Todos::all() const
{
    // What is open before what is done; what has a day before what has none, the nearest day
    // first; and otherwise as they were written down. What is done: the latest first.
    QVariantList result;
    QSqlQuery query = Database::exec(u"SELECT %1 FROM todos t LEFT JOIN documents d ON d.id = t.doc_id AND t.doc_id <> 0 "
                                     "ORDER BY t.done, CASE WHEN t.done = 1 THEN -t.finished ELSE 0 END, t.due = '', t.due, t.created, t.id"_s.arg(TodoColumns));
    while (query.next()) {
        result.append(readTodo(query, m_warningDays));
    }
    return result;
}

QVariantMap Todos::todo(qint64 id) const
{
    QSqlQuery query = Database::exec(u"SELECT %1 FROM todos t LEFT JOIN documents d ON d.id = t.doc_id AND t.doc_id <> 0 WHERE t.id = ?"_s.arg(TodoColumns), {id});
    return query.next() ? readTodo(query, m_warningDays) : QVariantMap();
}

QVariantMap Todos::counts() const
{
    const QString today = QDate::currentDate().toString(Qt::ISODate);
    const QString horizon = QDate::currentDate().addDays(m_warningDays).toString(Qt::ISODate);
    QSqlQuery query = Database::exec(u"SELECT COALESCE(SUM(done = 0), 0), COALESCE(SUM(done = 0 AND due <> '' AND due < ?), 0), "
                                     "COALESCE(SUM(done = 0 AND due <> '' AND due >= ? AND due <= ?), 0), COALESCE(SUM(done = 1), 0) FROM todos"_s,
                                     {today, today, horizon});
    query.next();
    return {
        {u"open"_s, query.value(0).toInt()},
        {u"overdue"_s, query.value(1).toInt()},
        {u"soon"_s, query.value(2).toInt()},
        {u"done"_s, query.value(3).toInt()},
    };
}

qint64 Todos::add(const QString &text, qint64 documentId, const QString &due)
{
    const QString line = text.simplified();
    if (line.isEmpty()) {
        return 0;
    }
    const qint64 about = Store::document(documentId).isValid() ? documentId : 0;
    const QDate day = todoDay(due);
    const qint64 id = Database::exec(u"INSERT INTO todos (text, doc_id, due, created) VALUES (?, ?, ?, ?)"_s,
                                     {line, about, day.isValid() ? day.toString(Qt::ISODate) : u""_s, QDateTime::currentSecsSinceEpoch()})
                          .lastInsertId()
                          .toLongLong();
    Q_EMIT changed();
    return id;
}

void Todos::update(qint64 id, const QString &text, qint64 documentId, const QString &due)
{
    const QString line = text.simplified();
    if (line.isEmpty()) {
        return;
    }
    const qint64 about = Store::document(documentId).isValid() ? documentId : 0;
    const QDate day = todoDay(due);
    Database::exec(u"UPDATE todos SET text = ?, doc_id = ?, due = ? WHERE id = ?"_s, {line, about, day.isValid() ? day.toString(Qt::ISODate) : u""_s, id});
    Q_EMIT changed();
    // The document it was about before may have been kept for it alone.
    Q_EMIT documentReleased();
}

void Todos::setDone(qint64 id, bool done)
{
    Database::exec(u"UPDATE todos SET done = ?, finished = ? WHERE id = ?"_s, {done, done ? QDateTime::currentSecsSinceEpoch() : 0, id});
    Q_EMIT changed();
    if (done) {
        Q_EMIT documentReleased();
    }
}

void Todos::remove(qint64 id)
{
    Database::exec(u"DELETE FROM todos WHERE id = ?"_s, {id});
    Q_EMIT changed();
    Q_EMIT documentReleased();
}

int Todos::removeDone()
{
    const int removed = int(Database::exec(u"DELETE FROM todos WHERE done = 1"_s).numRowsAffected());
    if (removed > 0) {
        Q_EMIT changed();
    }
    return removed;
}

namespace
{
/** How long after the calendar of to-dos could not be written it is tried again. */
constexpr int CalendarRetryMs = 60 * 1000;
}

bool Todos::calendarEnabled() const
{
    return Database::isOpen() && Database::value(u"SELECT value FROM meta WHERE key = 'todo-calendar'"_s).toInt() == 1;
}

QString Todos::calendarFile() const
{
    return QDir::cleanPath(Paths::dataDir() + u'/' + TodoCalendar::fileName());
}

void Todos::setCalendarEnabled(bool enabled)
{
    if (!Database::isOpen() || enabled == calendarEnabled()) {
        return;
    }
    m_calendarTimer.stop();
    m_calendarProblem.clear();
    m_calendarPath.clear();
    m_calendarWritten.clear();
    if (enabled) {
        Database::exec(u"INSERT OR REPLACE INTO meta (key, value) VALUES ('todo-calendar', '1')"_s);
        // What the to-dos of this database are told by from those of any other; see
        // TodoCalendar::render(). It stays when the calendar is turned off and on again, so
        // that the calendar programs know the to-dos again.
        if (Database::value(u"SELECT value FROM meta WHERE key = 'todo-calendar-id'"_s).toString().isEmpty()) {
            Database::exec(u"INSERT OR REPLACE INTO meta (key, value) VALUES ('todo-calendar-id', ?)"_s, {QUuid::createUuid().toString(QUuid::WithoutBraces)});
        }
        writeCalendar();
    } else {
        Database::exec(u"DELETE FROM meta WHERE key = 'todo-calendar'"_s);
        const QString path = calendarFile();
        m_calendarPool.start([path] {
            TodoCalendar::remove(path);
        });
    }
    Q_EMIT calendarChanged();
}

void Todos::setCalendarName(const QString &name)
{
    if (name != m_calendarName) {
        m_calendarName = name;
        scheduleCalendar();
    }
}

void Todos::scheduleCalendar()
{
    if (!m_calendarTimer.isActive()) {
        m_calendarTimer.start();
    }
}

void Todos::flushCalendar()
{
    if (m_calendarTimer.isActive()) {
        writeCalendar();
    }
    m_calendarPool.waitForDone();
}

void Todos::writeCalendar()
{
    m_calendarTimer.stop();
    if (m_databaseLost || !calendarEnabled()) {
        return;
    }
    QList<TodoCalendar::Entry> entries;
    QSqlQuery query = Database::exec(u"SELECT t.id, t.text, t.due, t.created, d.name, d.url FROM todos t "
                                     "LEFT JOIN documents d ON d.id = t.doc_id AND t.doc_id <> 0 WHERE t.done = 0 AND t.due <> ''"_s);
    while (query.next()) {
        TodoCalendar::Entry entry;
        entry.id = query.value(0).toLongLong();
        entry.text = query.value(1).toString();
        entry.due = todoDay(query.value(2).toString());
        entry.created = query.value(3).toLongLong();
        entry.documentName = query.value(4).toString();
        entry.documentUrl = QUrl(query.value(5).toString());
        entries.append(entry);
    }
    const QString id = Database::value(u"SELECT value FROM meta WHERE key = 'todo-calendar-id'"_s).toString();
    const QByteArray calendar = TodoCalendar::render(entries, m_calendarName, id);
    const QString path = calendarFile();
    if (path == m_calendarPath && calendar == m_calendarWritten) {
        return;
    }
    m_calendarPath = path;
    m_calendarWritten = calendar;
    m_calendarPool.start([this, path, calendar] {
        const QString problem = TodoCalendar::write(path, calendar);
        QMetaObject::invokeMethod(
            this,
            [this, path, problem] {
                if (path != m_calendarPath) {
                    return; // another database by now
                }
                if (!problem.isEmpty()) {
                    qCWarning(INDEKS_CORE) << problem;
                    // Tried again in a while, and before that if the to-dos change: not
                    // with everything that happens to a document in the meantime.
                    QTimer::singleShot(CalendarRetryMs, this, [this, path] {
                        if (path == m_calendarPath) {
                            m_calendarWritten.clear();
                            scheduleCalendar();
                        }
                    });
                }
                if (problem != m_calendarProblem) {
                    m_calendarProblem = problem;
                    Q_EMIT calendarChanged();
                }
            },
            Qt::QueuedConnection);
    });
}

}

#include "moc_todos.cpp"
