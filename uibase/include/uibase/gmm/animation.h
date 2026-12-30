#ifndef UIBASE_GMM_ANIMATION_H
#define UIBASE_GMM_ANIMATION_H

// GMM addition: play an animation file format in the file preview. Implement it
// next to IPlugin and list it in Q_INTERFACES. The interface never changes once
// published.

#include <QImage>
#include <QList>
#include <QPointF>
#include <QString>
#include <QStringList>
#include <QtPlugin>

namespace MOBase::gmm
{

struct AnimationLayer
{
  QPointF position;  // on the canvas
  QImage image;
};

struct AnimationFrame
{
  QList<AnimationLayer> layers;  // drawn in order
  int delayMs = 33;
};

struct AnimationState
{
  QString name;
  QList<AnimationFrame> frames;
  int canvasWidth  = 0;
  int canvasHeight = 0;
};

struct Animation
{
  int fps = 30;
  // At least one; with several, the preview offers a choice.
  QList<AnimationState> states;
};

class IAnimationParser
{
public:
  virtual ~IAnimationParser() = default;
  virtual QStringList animationExtensions() const = 0;  // without the dot
  // An animation without states means the file could not be read.
  // baseDir is the mod folder the file's own references are relative to.
  virtual Animation parseAnimation(const QString& file,
                                   const QString& baseDir) const = 0;
};

}  // namespace MOBase::gmm

Q_DECLARE_INTERFACE(MOBase::gmm::IAnimationParser,
                    "org.gamemodmanager.IAnimationParser/1.0")

#endif
