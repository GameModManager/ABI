#include "peversion.h"

#include <QFile>
#include <QtEndian>

namespace MOBase::pe {
namespace {

// Bounds-checked little-endian reads: the file is untrusted.
struct Bytes {
  const uchar *data = nullptr;
  qint64 size       = 0;
  bool has(qint64 at, qint64 count) const {
    return at >= 0 && count >= 0 && at <= size - count;
  }
  quint16 u16(qint64 at) const {
    return has(at, 2) ? qFromLittleEndian<quint16>(data + at) : 0;
  }
  quint32 u32(qint64 at) const {
    return has(at, 4) ? qFromLittleEndian<quint32>(data + at) : 0;
  }
};

// The raw VS_VERSIONINFO block, found through the resource directory.
QByteArray versionResource(const QString &path)
{
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly) || file.size() < 64) {
    return {};
  }
  const uchar *map = file.map(0, file.size());
  if (!map) {
    return {};
  }
  const Bytes in{map, file.size()};
  if (in.u16(0) != 0x5A4D) {  // "MZ"
    return {};
  }
  const qint64 nt = in.u32(0x3C);
  if (in.u32(nt) != 0x00004550) {  // "PE\0\0"
    return {};
  }
  const int sections      = in.u16(nt + 6);
  const int optionalSize  = in.u16(nt + 20);
  const qint64 optional   = nt + 24;
  const quint16 magic     = in.u16(optional);
  const qint64 directories = optional + (magic == 0x20B ? 112 : 96);
  const quint32 resources = in.u32(directories + 2 * 8);
  if ((magic != 0x10B && magic != 0x20B) || resources == 0) {
    return {};
  }

  const auto offsetOf = [&](quint32 rva) -> qint64 {
    for (int i = 0; i < sections; ++i) {
      const qint64 header = optional + optionalSize + i * 40;
      const quint32 start = in.u32(header + 12);
      const quint32 size  = qMax(in.u32(header + 8), in.u32(header + 16));
      if (rva >= start && rva - start < size) {
        return qint64(in.u32(header + 20)) + (rva - start);
      }
    }
    return -1;
  };

  const qint64 root = offsetOf(resources);
  if (root < 0) {
    return {};
  }
  // type (16 = version) -> name -> language; take the first of the last two.
  qint64 directory = root;
  quint32 entry    = 0;
  for (int level = 0; level < 3; ++level) {
    const int count = in.u16(directory + 12) + in.u16(directory + 14);
    entry           = 0;
    for (int i = 0; i < count && !entry; ++i) {
      const qint64 at = directory + 16 + i * 8;
      if (level != 0 || in.u32(at) == 16) {
        entry = in.u32(at + 4);
      }
    }
    if (!entry || bool(entry & 0x80000000u) != (level < 2)) {
      return {};
    }
    directory = root + (entry & 0x7FFFFFFFu);
  }
  const quint32 size = in.u32(directory + 4);
  const qint64 at    = offsetOf(in.u32(directory));
  if (size > 1u << 20 || !in.has(at, size)) {
    return {};
  }
  return QByteArray(reinterpret_cast<const char *>(map + at), size);
}

}  // namespace

QString fileVersion(const QString &path)
{
  const QByteArray block = versionResource(path);
  const Bytes in{reinterpret_cast<const uchar *>(block.constData()), block.size()};
  // VS_FIXEDFILEINFO sits on a 4-byte boundary behind its signature.
  for (qint64 at = 0; in.has(at, 16); at += 4) {
    if (in.u32(at) != 0xFEEF04BDu) {
      continue;
    }
    const quint32 ms = in.u32(at + 8), ls = in.u32(at + 12);
    return QStringLiteral("%1.%2.%3.%4")
        .arg(ms >> 16)
        .arg(ms & 0xFFFF)
        .arg(ls >> 16)
        .arg(ls & 0xFFFF);
  }
  return {};
}

QString productVersion(const QString &path)
{
  const QByteArray block = versionResource(path);
  const QString key      = QStringLiteral("ProductVersion");
  const QByteArray needle(reinterpret_cast<const char *>(key.utf16()),
                          (key.size() + 1) * 2);
  const qsizetype found = block.indexOf(needle);
  // A String entry: wLength, wValueLength, wType, key, padding, value.
  if (found < 6) {
    return {};
  }
  const Bytes in{reinterpret_cast<const uchar *>(block.constData()), block.size()};
  const int length  = in.u16(found - 4);  // in UTF-16 units
  const qint64 value = (found + needle.size() + 3) & ~qsizetype(3);
  QString out;
  for (int i = 0; i < length && in.has(value + i * 2, 2); ++i) {
    const quint16 c = in.u16(value + i * 2);
    if (c == 0) {
      break;
    }
    out += QChar(c);
  }
  return out;
}

}  // namespace MOBase::pe
