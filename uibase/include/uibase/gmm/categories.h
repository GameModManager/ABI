#ifndef UIBASE_GMM_CATEGORIES_H
#define UIBASE_GMM_CATEGORIES_H

// GMM addition: add mod categories for a game. The interface never changes once
// published.

#include <QList>
#include <QString>
#include <QtPlugin>

namespace MOBase::gmm
{

struct Category
{
  int id = 0;
  QString name;
  int parentId = 0;  // 0 = top level
};

class ICategorySource
{
public:
  virtual ~ICategorySource() = default;
  virtual QList<Category> categories(const QString& gameShortName) const = 0;
};

}  // namespace MOBase::gmm

Q_DECLARE_INTERFACE(MOBase::gmm::ICategorySource,
                    "org.gamemodmanager.ICategorySource/1.0")

#endif
