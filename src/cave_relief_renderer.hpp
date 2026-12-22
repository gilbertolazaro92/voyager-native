#pragma once
#include "cave_relief.hpp"
#include <zlib.h>
#include <filesystem>
namespace vy::relief {
inline std::vector<uint8_t> readAtlas(const std::filesystem::path &file) {
  gzFile f = gzopen(file.c_str(), "rb");
  if (!f)
    throw std::runtime_error("Missing cave relief atlas");
  std::vector<uint8_t> data(512 * 512 * 4);
  size_t done = 0;
  int n = 0;
  while (done < data.size() &&
         (n = gzread(f, data.data() + done, unsigned(data.size() - done))) > 0)
    done += n;
  uint8_t extra;
  int tail = gzread(f, &extra, 1), code = gzclose(f);
  if (done != data.size() || n < 0 || tail != 0 || code != Z_OK)
    throw std::runtime_error("Invalid cave relief atlas");
  return data;
}
struct Renderer {
  GLuint texture = 0;
  int uploads = 0, draws = 0;
  template <class Painter> void init(Painter &ink, const std::filesystem::path &file) {
    if (texture)
      return;
    auto data = readAtlas(file);
    ink.end();
    glGenTextures(1, &texture);
    ink.selectTexture(texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 512, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
    if (glGetError() != GL_NO_ERROR) {
      glDeleteTextures(1, &texture);
      texture = 0;
      ink.boundTexture = 0;
      throw std::runtime_error("Cave relief texture upload failed");
    }
    ++uploads;
  }
  template <class Painter>
  void draw(Painter &ink, const Field &field, const World &w, const std::optional<Eye> &eye,
            double cx, double cy, double width, double height) {
    draws = 0;
    if (!texture)
      return;
    draws = field.visible(w, eye, cx, cy, width, height, [&](const Part &p) {
      int slot = atlasSlot(p.anchor, p.part);
      ink.textureQuad(texture, 512, 512, slot % 32 * 16, slot / 32 * 16, 16, 16, p.x, p.y, 16, 16,
                      {1, 1, 1, float(p.alpha)});
    });
  }
  template <class Painter> void destroy(Painter &ink) {
    ink.end();
    if (texture)
      glDeleteTextures(1, &texture);
    if (ink.boundTexture == texture)
      ink.boundTexture = 0;
    texture = 0;
  }
};
} // namespace vy::relief
