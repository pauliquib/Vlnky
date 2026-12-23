// SPDX-FileCopyrightText: 2026 Pavel Švec
// SPDX-License-Identifier: GPL-2.0-or-later

#include "own_wave.hpp"

#include <QTemporaryFile>
#include <QTest>

#include <algorithm>
#include <cmath>

namespace {

float maxDiff(const std::vector<float> &a, const std::vector<float> &b)
{
    float d = 0.f;
    for (size_t i = 0; i < a.size(); i += 6) // positions only
        for (size_t k = 0; k < 3; ++k)
            d = std::max(d, std::abs(a[i + k] - b[i + k]));
    return d;
}

} // namespace

class TstOwnWave : public QObject
{
    Q_OBJECT

private slots:
    void shapesMoveInASeamlessLoop_data()
    {
        QTest::addColumn<QString>("name");
        for (const char *n : {"blue", "violet", "orange", "blue/white"})
            QTest::newRow(n) << QString::fromLatin1(n);
    }

    void shapesMoveInASeamlessLoop()
    {
        QFETCH(QString, name);
        xmb::PspWave wave;
        const auto r = xmb::loadPspWaveRco("builtin:" + name.toStdString(), wave);
        QVERIFY2(r.ok, r.error.c_str());
        const size_t cps = size_t(wave.uCount) * size_t(wave.vCount) * 3;
        QCOMPARE(wave.ctrl.size(), cps * size_t(wave.morphCount));
        QCOMPARE(wave.knotsU.size(), size_t(wave.uCount + 4));
        QCOMPARE(wave.knotsV.size(), size_t(wave.vCount + 4));
        QVERIFY(std::is_sorted(wave.knotsU.begin(), wave.knotsU.end()));
        QCOMPARE(wave.rgba.size(), size_t(wave.texW) * size_t(wave.texH) * 4);
        QVERIFY(wave.morphTrack.valid());

        xmb::PspWaveTessellator tess;
        tess.setup(wave, 64, 24);
        std::vector<float> first, prev, cur;
        tess.evaluate(wave, 0.f, first);
        prev = first;
        float maxStep = 0.f, travel = 0.f;
        const int frames = int(wave.loopFrames());
        for (int f = 1; f <= frames; ++f) {
            tess.evaluate(wave, float(f), cur);
            QCOMPARE(cur.size(), first.size());
            QVERIFY(std::all_of(cur.begin(), cur.end(), [](float v) { return std::isfinite(v); }));
            maxStep = std::max(maxStep, maxDiff(prev, cur));
            travel = std::max(travel, maxDiff(first, cur));
            prev = cur;
        }
        qInfo("%s: largest step %.3f, travel %.1f units", qPrintable(name), maxStep, travel);
        QVERIFY(travel > 20.f);                 // it really moves
        QVERIFY(maxStep < 1.f);                 // no jump between two frames
        QVERIFY(maxDiff(first, prev) < 0.01f);  // the end of the loop meets its start
    }

    void whiteVariantDropsTheMaterialColour()
    {
        xmb::PspWave a, b;
        QVERIFY(xmb::makeOwnWave("orange", a).ok);
        QVERIFY(xmb::makeOwnWave("orange/white", b).ok);
        QCOMPARE(a.ctrl, b.ctrl);
        QCOMPARE(b.diffuse[2], 1.f);
        QVERIFY(a.diffuse[2] < 1.f);
    }

    void unknownNameIsAnError()
    {
        for (const char *path : {"builtin:", "builtin:nope", "builtin:blue/red", "builtin:/white"}) {
            xmb::PspWave wave;
            const auto r = xmb::loadPspWaveRco(path, wave);
            QVERIFY2(!r.ok, path);
            QVERIFY(!r.error.empty());
        }
    }

    void damagedFileIsAnError()
    {
        for (const QByteArray &data : {QByteArray(), QByteArray("PRF"), QByteArray(5000, char(0xff)), QByteArray(5000, 'S')}) {
            QTemporaryFile f;
            QVERIFY(f.open());
            f.write(data);
            f.close();
            xmb::PspWave wave;
            QVERIFY(!xmb::loadPspWaveRco(f.fileName().toStdString(), wave).ok);
        }
    }
};

QTEST_GUILESS_MAIN(TstOwnWave)
#include "tst_own_wave.moc"
