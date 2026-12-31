#ifndef UIBASE_GMM_ARCHIVES_H
#define UIBASE_GMM_ARCHIVES_H

#include <QString>

// GMM extension. Implement next to MOBase::DataArchives to name the INI setting
// that lists extra archives. GMM adds the profile's archives to it for the run
// and keeps what it already lists.
namespace MOBase::gmm
{

class IArchiveListKey
{
public:
  virtual ~IArchiveListKey() = default;

  // The INI under the game's documents folder, e.g. "Fallout4.ini".
  virtual QString archiveListIni() const     = 0;
  virtual QString archiveListSection() const = 0;
  virtual QString archiveListKey() const     = 0;
};

}  // namespace MOBase::gmm

#endif
