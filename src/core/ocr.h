// SPDX-FileCopyrightText: 2026 n4n0
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QHash>
#include <QImage>
#include <QList>
#include <QPointF>
#include <QRectF>
#include <QSize>
#include <QString>
#include <QStringList>

#include <functional>

namespace Indeks::Ocr
{
/** Whether the tesseract program is installed. */
bool isAvailable();

/** Language codes tesseract has trained data for, e.g. "eng", "deu". */
QStringList installedLanguages();

/**
 * Whether tesseract can tell which way up a page stands: it needs data of its own for that
 * ("osd"), which is not part of every installation. Without it, a page is read as it is.
 */
bool canTellOrientation();

/** Reduces a "+"-separated wish list to the installed languages; falls back to what is there. */
QString usableLanguages(const QString &wanted);

/**
 * A word tesseract read, and where it stands. With these, text can be selected on a scan and
 * a place that was found can be pointed at, although the scan is a picture.
 */
struct Word {
    QString text;
    /** Where it stands, as shares of the width and the height of the image (0 to 1). */
    QRectF box;
    /** Which line of the image it is on, counted from 0 in the order of reading. */
    int line = 0;
    /** The first word of a paragraph: an empty line stands before it in the text. */
    bool paragraph = false;
};
/** The words of an image, or of a page, in the order of reading. */
using Page = QList<Word>;

// A turn is how a page has to be turned for its text to stand upright: by 0, 90, 180 or 270
// degrees, clockwise. A scan is easily put on the glass the wrong way round, and a page that
// stands on its head is read as nothing, or as nonsense.
//
// The words of a page that is turned are noted where they stand on the page once it is
// upright, which is where reading them makes sense: lines run from left to right there. A
// viewer shows the page turned, and these two go from one to the other, in shares of the
// width and the height (0 to 1).

/** Where a place on the page as it is in the file stands once the page is upright. */
QPointF uprightPlace(const QPointF &onPage, int turn);
/** Where on the page as it is in the file something stands that is given on the upright page. */
QRectF placeOnPage(const QRectF &upright, int turn);
/** The other way round: where something on the page as it is in the file stands once the page is upright. */
QRectF uprightRect(const QRectF &onPage, int turn);

/** What tesseract made of one image. */
struct Recognized {
    QString text;
    Page words;
    int turn = 0; ///< how the image had to be turned to be read; see uprightPlace()
    bool ok = false; ///< false if the image could not be read or tesseract failed on it
};

/**
 * The words in what tesseract writes about an image of @p size when it is asked for "tsv":
 * a table with a row for every block, paragraph, line and word, and where each stands.
 * @p certainty, if given, gets how much was read from lines that run from left to right,
 * and how sure tesseract is of it: the letters and digits of every word that is wider than
 * high, weighed by the confidence the word was read with. Of two readings of one page, the
 * one of the upright page has by far the more: a page on its head reads as nonsense, and
 * the words of a page on its side, which tesseract reads all the same, stand on end.
 */
Page parseLayout(const QByteArray &tsv, const QSize &size, double *certainty = nullptr);

/**
 * What tesseract says about how an image stands when it is asked for that alone ("--psm
 * 0"): the turn that makes it upright, and in @p confidence how sure it is. 0 if it says
 * nothing that can be used, as of a page with too little text to go by.
 */
int parseOrientation(const QByteArray &output, double *confidence = nullptr);

/** Words as text: a line for each line of the image, an empty one between paragraphs. */
QString textOf(const Page &words);

/** How many tesseract processes run at once unless told otherwise: most of the cores. */
int defaultParallelism();

/** Whether an image of this size is too small to hold text worth looking for. */
bool isTooSmallForText(const QSize &size);

/**
 * Recognises text in @p count images, several at a time. Reading text is by far the slowest
 * part of indexing and each image is a job of its own, so this is where the cores go.
 *
 * @p image is asked for the images one by one, in order and on the calling thread, each just
 * before it is needed. @p parallel is the number of tesseract processes to run at once (0:
 * defaultParallelism()). @p progress hears how many images are done.
 * Blocks until all is done or the calling thread's task is aborted (see Task).
 *
 * Where tesseract can tell (canTellOrientation()), each image is first asked which way up
 * it stands. One that seems to be turned is read both ways, and the turned reading is
 * taken only if it is clearly the better one (see parseLayout()): showing an upright page
 * on its head would be worse than leaving one that is not.
 *
 * @p knownTurn, if given, is asked of each image how it is to be turned. Where it says (0,
 * 90, 180 or 270), the image is read that way and tesseract is not asked: this is how a page
 * that the user turned is read the way the user turned it. -1 leaves it to tesseract.
 */
QList<Recognized> recognizeAll(int count,
                               const std::function<QImage(int)> &image,
                               const QString &languages,
                               int parallel = 0,
                               const std::function<void(int)> &progress = {},
                               const std::function<int(int)> &knownTurn = {});

/** Recognises text in @p image. @p ok is false if tesseract could not be run. */
QString recognize(const QImage &image, const QString &languages, bool *ok = nullptr);

/** Reads an image file of any format Qt can read, as recognition wants it. */
QImage readImageFile(const QString &path);

/**
 * Recognises text in an image file of any format Qt can read. @p layout, if given, gets
 * the words and where they stand: one page; @p turns how that page had to be turned.
 * @p knownTurn is how it is to be turned, if that is known; see recognizeAll().
 */
QString recognizeImageFile(const QString &path,
                           const QString &languages,
                           bool *ok = nullptr,
                           QList<Page> *layout = nullptr,
                           QList<int> *turns = nullptr,
                           int knownTurn = -1);

/**
 * Renders up to @p maxPages pages of a PDF and recognises the text on them, @p parallel at a
 * time. @p layout, if given, gets the words of each of those pages and where they stand,
 * and @p turns how each of them had to be turned. @p knownTurns says of the pages it has
 * how they are to be turned; see recognizeAll().
 */
QString recognizePdfFile(const QString &path,
                         const QString &languages,
                         int maxPages = 200,
                         int parallel = 0,
                         bool *ok = nullptr,
                         QList<Page> *layout = nullptr,
                         QList<int> *turns = nullptr,
                         const QHash<int, int> &knownTurns = {});
}
