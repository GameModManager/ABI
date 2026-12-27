#ifndef UIBASE_GMM_SAVES_H
#define UIBASE_GMM_SAVES_H

// Save details for GMM's Saves tab. MOBase::ISaveGame only names a save.

#include <QImage>
#include <QList>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QtPlugin>

#include <memory>

#include <uibase/isavegame.h>

namespace MOBase::gmm
{

struct SaveDetails
{
  QString characterName;
  int level = 0;
  QString location;
  unsigned saveNumber = 0;
  QStringList plugins;
  QStringList lightPlugins;
  QStringList mediumPlugins;
  QImage screenshot;
  QList<QPair<QString, QString>> rows;  // extra "label: value" lines
};

// Implemented by the plugin's ISaveGame objects.
class ISaveDetails
{
public:
  virtual ~ISaveDetails() = default;
  virtual SaveDetails details() const = 0;
};

// Implemented by the game plugin.
class ISaveReader
{
public:
  virtual ~ISaveReader() = default;

  // Reads one save file; nullptr if it is not a readable save of this game.
  virtual std::shared_ptr<const MOBase::ISaveGame>
  readSave(const QString& path) const = 0;
};

}  // namespace MOBase::gmm

Q_DECLARE_INTERFACE(MOBase::gmm::ISaveReader, "org.gamemodmanager.ISaveReader/1.0")

#endif
