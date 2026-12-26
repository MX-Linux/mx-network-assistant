// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <QDirIterator>
#include <QSet>
#include <QStringList>

inline QStringList loadedNetworkModules(const QString &kernelModulesDir, const QStringList &loadedKernelModules)
{
    QSet<QString> completeKernelNetModules;
    QDirIterator modules(kernelModulesDir, {"*.ko", "*.ko.gz", "*.ko.xz", "*.ko.zst"}, QDir::Files,
                         QDirIterator::Subdirectories);
    while (modules.hasNext()) {
        modules.next();
        // lsmod uses underscores for hyphens and omits the module and compression suffixes.
        const QString file = modules.fileName();
        completeKernelNetModules.insert(file.left(file.lastIndexOf(".ko")).replace('-', '_'));
    }
    // These drivers are installed outside drivers/net.
    completeKernelNetModules << "ndiswrapper" << "atl2" << "wl";

    QStringList loadedModules;
    for (const QString &mod : loadedKernelModules) {
        const QString name = mod.left(mod.indexOf(' '));
        if (completeKernelNetModules.contains(name)) {
            loadedModules.append(name);
        }
    }
    return loadedModules;
}
