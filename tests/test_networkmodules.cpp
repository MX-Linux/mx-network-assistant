// SPDX-License-Identifier: Apache-2.0
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QTest>

#include "networkmodules.h"

class TestNetworkModules : public QObject
{
    Q_OBJECT

private slots:
    void matchWholeBlocklistTokens()
    {
        QVERIFY(blocksModule("blacklist b43\n", "b43"));
        QVERIFY(!blocksModule("blacklist b43legacy\n", "b43"));
        QVERIFY(!blocksModule("#blacklist b43", "b43"));
        QVERIFY(!blocksModule("blacklistb43", "b43"));
        QVERIFY(!blocksModule("options b43 test=1", "b43"));
        QVERIFY(!blocksModule("blacklist", ""));
        QVERIFY(blocksModule("  blacklist\twifi-usb  # disabled", "wifi_usb"));
        QVERIFY(blocksModule("blacklist wifi_usb", "wifi-usb"));
        QCOMPARE(blocklistedModule("blacklist wifi-usb # note"), QString("wifi_usb"));
    }

    void matchLoadedDriversAcrossCompressionFormats()
    {
        QTemporaryDir root;
        QVERIFY(root.isValid());
        const QDir modules(root.path());
        QVERIFY(modules.mkpath("wireless/vendor"));
        for (const QString &file : QStringList {"ethernet.ko", "wireless/wifi-usb.ko.gz",
                                                "wireless/vendor/wifi-pci.ko.xz", "wireless/vendor/mac-80211.ko.zst",
                                                "unused.ko", "backup.ko.old"}) {
            QFile module(modules.filePath(file));
            QVERIFY(module.open(QIODevice::WriteOnly));
        }

        const QStringList lsmod {"Module                  Size  Used by", "wifi_pci  1024  1", "backup  4096  0",
                                 "wl  4096  0", "ethernet  4096  0", "wifi_usb  8192  0", "atl2  8192  0",
                                 "mac_80211  4096  2 wifi_usb,wifi_pci", "sound  4096  0", "ndiswrapper  4096  0"};
        const QStringList expected {"wifi_pci", "wl", "ethernet", "wifi_usb", "atl2", "mac_80211", "ndiswrapper"};
        QCOMPARE(loadedNetworkModules(root.path(), lsmod), expected);

        // A second diagnosis must use the current module list.
        QCOMPARE(loadedNetworkModules(root.path(), {"unused  1024  0", "sound  4096  0"}), QStringList {"unused"});
    }
};

QTEST_GUILESS_MAIN(TestNetworkModules)
#include "test_networkmodules.moc"
