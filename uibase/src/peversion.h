#pragma once

#include <QString>

// The version resource of a Windows executable or DLL, read without Windows.
namespace MOBase::pe {

QString fileVersion(const QString &path);     // "a.b.c.d", or empty
QString productVersion(const QString &path);  // the ProductVersion string, or empty

}  // namespace MOBase::pe
