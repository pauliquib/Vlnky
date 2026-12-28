// SPDX-FileCopyrightText: 2026 Pavel Švec
// SPDX-License-Identifier: GPL-2.0-or-later

#include "wave_scanner.h"

#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class TstSlideshowImages : public QObject
{
    Q_OBJECT
private slots:
    void listsImagesInNaturalOrder()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir dir(tmp.path());
        QVERIFY(dir.mkpath(QStringLiteral("sub")));
        for (const char *name : {"10.png", "2.JPG", "1 #?.webp", "notes.txt", "sub/3.jpeg"}) {
            QFile f(dir.filePath(QString::fromLatin1(name)));
            QVERIFY(f.open(QIODevice::WriteOnly));
        }
        const QStringList expected = {dir.filePath(QStringLiteral("1 #?.webp")), dir.filePath(QStringLiteral("2.JPG")),
                                      dir.filePath(QStringLiteral("10.png")), dir.filePath(QStringLiteral("sub/3.jpeg"))};
        QCOMPARE(WaveScanner::imagesIn(tmp.path()), expected);
        QCOMPARE(WaveScanner::imagesIn(QStringLiteral("file://") + tmp.path()), expected);
    }

    void missingFolderIsEmpty()
    {
        QVERIFY(WaveScanner::imagesIn(QString()).isEmpty());
        QVERIFY(WaveScanner::imagesIn(QStringLiteral("/nonexistent/vlnky")).isEmpty());
    }
};

QTEST_GUILESS_MAIN(TstSlideshowImages)
#include "tst_slideshow_images.moc"
