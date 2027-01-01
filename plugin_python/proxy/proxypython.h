// Loads MO2 Python plugins. Linux version of the proxy in ModOrganizer2's
// modorganizer-plugin_python (GPL-3.0-or-later).
#ifndef GMM_PROXYPYTHON_H
#define GMM_PROXYPYTHON_H

#include <memory>

#include <uibase/iplugindiagnose.h>
#include <uibase/ipluginproxy.h>

#include "../runner/pythonrunner.h"

class ProxyPython : public QObject,
                    public MOBase::IPluginProxy,
                    public MOBase::IPluginDiagnose
{
  Q_OBJECT
  Q_INTERFACES(MOBase::IPlugin MOBase::IPluginProxy MOBase::IPluginDiagnose)
  Q_PLUGIN_METADATA(IID "org.mo2.ProxyPython")

public:
  bool init(MOBase::IOrganizer* organizer) override;
  QString name() const override { return "Python Proxy"; }
  QString localizedName() const override { return tr("Python Proxy"); }
  QString author() const override { return "AnyOldName3, Holt59, Silarn, Tannin"; }
  QString description() const override;
  MOBase::VersionInfo version() const override;
  QList<MOBase::PluginSetting> settings() const override { return {}; }

  QStringList pluginList(const QDir& pluginPath) const override;
  QList<QObject*> load(const QString& identifier) override;
  void unload(const QString& identifier) override;

  std::vector<unsigned int> activeProblems() const override;
  QString shortDescription(unsigned int key) const override;
  QString fullDescription(unsigned int key) const override;
  bool hasGuidedFix(unsigned int) const override { return false; }
  void startGuidedFix(unsigned int) const override {}

private:
  std::unique_ptr<mo2::python::IPythonRunner> runner_;
};

#endif
