#ifndef UIBASE_GMM_SORTING_H
#define UIBASE_GMM_SORTING_H

// GMM addition: sort a game's mod list, for games whose mods (not plugin files)
// have the load order. The interface never changes once published.

#include <QList>
#include <QString>
#include <QStringList>
#include <QtPlugin>

namespace MOBase::gmm
{

struct SortableMod
{
  QString name;  // internal (folder) name
  QString displayName;
  qint64 workshopId = 0;
  QStringList tags;
};

struct SortNote
{
  QString mod;
  QString type;  // "deprecated", "note", "warning"
  QString message;
};

struct SortResult
{
  QStringList order;  // internal names, top of the list first
  QList<SortNote> notes;
};

class IModSorter
{
public:
  virtual ~IModSorter() = default;
  virtual QString sorterName() const                             = 0;
  virtual bool sortsGame(const QString& gameShortName) const     = 0;
  // May be called from a worker thread.
  virtual SortResult sortMods(const QList<SortableMod>& mods) const = 0;
};

}  // namespace MOBase::gmm

Q_DECLARE_INTERFACE(MOBase::gmm::IModSorter, "org.gamemodmanager.IModSorter/1.0")

#endif
