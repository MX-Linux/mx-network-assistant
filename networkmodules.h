// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <QDirIterator>
#include <QSet>
#include <QStringList>

inline QString moduleKey(QString name)
{
    return name.replace('-', '_');
}

inline QString blocklistedModule(const QString &line)
{
    const QString directive = line.section('#', 0, 0).simplified();
    if (!directive.startsWith("blacklist ")) {
        return {};
    }
    return moduleKey(directive.section(' ', 1, 1));
}

inline bool blocksModule(const QString &line, const QString &name)
{
    return !name.isEmpty() && blocklistedModule(line) == moduleKey(name);
}

inline QStringList loadedNetworkModules(const QString &kernelModulesDir, const QStringList &loadedKernelModules)
{
    QSet<QString> completeKernelNetModules;
    QDirIterator modules(kernelModulesDir, {"*.ko", "*.ko.gz", "*.ko.xz", "*.ko.zst"}, QDir::Files,
                         QDirIterator::Subdirectories);
    while (modules.hasNext()) {
        modules.next();
        // lsmod uses underscores for hyphens and omits the module and compression suffixes.
        const QString file = modules.fileName();
        completeKernelNetModules.insert(moduleKey(file.left(file.lastIndexOf(".ko"))));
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
