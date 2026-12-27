#ifndef UIBASE_GMM_GAME_H
#define UIBASE_GMM_GAME_H

// GMM additions for game plugins. All optional: a plugin that implements only
// MOBase::IPluginGame keeps working. Implement them next to it:
//
//   class MyGame : public MOBase::IPluginGame, public MOBase::gmm::IGameBuilds {
//     Q_OBJECT
//     Q_INTERFACES(MOBase::IPlugin MOBase::IPluginGame MOBase::gmm::IGameBuilds)
//
// These interfaces never change once published; additions get a new interface.

#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QtPlugin>

namespace MOBase::gmm
{

// The platform a build of the game is made for, not the one GMM runs on. A
// Windows build runs natively on Windows and under Proton/Wine on Linux.
enum class Platform
{
  Windows,
  Linux,
  MacOS
};

struct GameBuild
{
  Platform platform = Platform::Windows;
  QString variant;       // one of gameVariants(), e.g. "GOG"; empty = any
  QStringList versions;  // wildcards, e.g. "1.10.163*"; empty = any
  QString executable;    // relative to the game folder; empty = binaryName()
};

class IGameBuilds
{
public:
  virtual ~IGameBuilds() = default;

  // The game builds this plugin supports. None = one Windows build.
  virtual QList<GameBuild> gameBuilds() const = 0;
};

struct GameTab
{
  QString id;
  QString title;
  QString dataPath;
  QString description;
  QString protocolHandler;
  QString website;
  QString insertBefore;
  QString insertAfter;
};

class IGameLayout
{
public:
  virtual ~IGameLayout() = default;

  // Tabs GMM's main window shows for this game.
  virtual QList<GameTab> gameTabs() const = 0;

  // Game facts MO2's interface has no method for, by GMM knowledge key
  // ("mod_valid_dirs", ...). An entry overrides what GMM derived from
  // IPluginGame.
  virtual QMap<QString, QString> gameKnowledge() const = 0;
};

}  // namespace MOBase::gmm

Q_DECLARE_INTERFACE(MOBase::gmm::IGameBuilds, "org.gamemodmanager.IGameBuilds/1.0")
Q_DECLARE_INTERFACE(MOBase::gmm::IGameLayout, "org.gamemodmanager.IGameLayout/1.0")

#endif
