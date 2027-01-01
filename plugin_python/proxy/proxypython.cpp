#include "proxypython.h"

#include <filesystem>

#include <dlfcn.h>

#include <QDirIterator>
#include <QFile>

#include <uibase/log.h>
#include <uibase/versioninfo.h>

namespace fs = std::filesystem;
using namespace MOBase;

namespace
{

// The folder this module was loaded from.
fs::path moduleFolder()
{
  static const char here = 0;
  Dl_info info{};
  return dladdr(&here, &info) && info.dli_fname
             ? fs::path(info.dli_fname).parent_path()
             : fs::path();
}

// MO2 plugins are told apart from GMM's own register(ctx) Python plugins.
bool isMo2Plugin(const QString& file)
{
  QFile f(file);
  return f.open(QIODevice::ReadOnly) && f.readAll().contains("def createPlugin");
}

}  // namespace

bool ProxyPython::init(IOrganizer*)
{
  runner_ = mo2::python::createPythonRunner();
  if (!runner_->initialize({moduleFolder() / "python"})) {
    log::error("Python plugins are unavailable: Python did not start");
  }
  return true;
}

QString ProxyPython::description() const
{
  return tr("Proxy Plugin to allow plugins written in python to be loaded");
}

VersionInfo ProxyPython::version() const
{
  return VersionInfo(3, 0, 0, VersionInfo::RELEASE_FINAL);
}

QStringList ProxyPython::pluginList(const QDir& pluginPath) const
{
  QStringList result;
  const auto entries = pluginPath.entryInfoList(
      QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
  for (const auto& entry : entries) {
    const QString path = entry.absoluteFilePath();
    if (entry.isFile() ? path.endsWith(".py") && isMo2Plugin(path)
                       : QFile::exists(path + "/__init__.py")) {
      result.append(path);
    }
  }
  return result;
}

QList<QObject*> ProxyPython::load(const QString& identifier)
{
  if (!runner_ || !runner_->isInitialized()) {
    return {};
  }
  // One broken plugin must not stop the others.
  try {
    return runner_->load(identifier);
  } catch (const std::exception& error) {
    log::error("Python plugin {} failed to load: {}", identifier, error.what());
    return {};
  }
}

void ProxyPython::unload(const QString& identifier)
{
  if (runner_) {
    runner_->unload(identifier);
  }
}

std::vector<unsigned int> ProxyPython::activeProblems() const
{
  if (runner_ && !runner_->isInitialized()) {
    return {1};
  }
  return {};
}

QString ProxyPython::shortDescription(unsigned int) const
{
  return tr("Initializing Python failed");
}

QString ProxyPython::fullDescription(unsigned int) const
{
  return tr("Python plugins are not loaded. The log has the error; PyQt6 must be "
            "installed for the Python GameModManager was built with.");
}
