#include "../src/ship_cabin.hpp"
#include <iostream>
#include <sstream>
using namespace vy;
int main() {
  try {
    int cases = 0;
    uint64_t diffs[2] = {}, pixels[2] = {};
    int alphaMax[2] = {}, rgbMax[2] = {};
    ship::CabinCompositor cabin;
    auto gz = gzopen("reference/ship-cabin-1.6.7/rgba.gz", "rb");
    if (!gz)
      throw std::runtime_error("corpus");
    std::ifstream in("reference/ship-cabin-1.6.7/art.txt");
    std::string line;
    while (std::getline(in, line)) {
      std::istringstream row(line);
      ship::CabinPose c;
      ship::GroundPose p;
      row >> c.time >> c.hatch;
      double ramp;
      row >> ramp >> c.pilot >> c.inDoor >> c.leaving >> c.lights >> p.legL >> p.legR >>
          p.anchorL >> p.anchorR;
      for (auto &a : p.deck)
        row >> a[0] >> a[1];
      if (!row)
        throw std::runtime_error("art row");
      auto &body = cabin.get(c);
      for (int sc = 0; sc < 2; sc++) {
        auto native = ship::render(p, std::sin(c.time * 2.75) > .65, 320, 320, 140, 140,
                                   sc ? .8 : 1, true, &body, ramp);
        std::vector<uint8_t> want(native.data.size());
        if (gzread(gz, want.data(), want.size()) != int(want.size()))
          throw std::runtime_error("RGBA row");
        int frameMax = 0;
        for (size_t j = 0; j < want.size(); j += 4) {
          int da = native.data[j + 3], sa = want[j + 3];
          alphaMax[sc] = std::max(alphaMax[sc], std::abs(da - sa));
          for (int k = 0; k < 4; k++)
            diffs[sc] += native.data[j + k] != want[j + k];
          pixels[sc]++;
          for (int bg : {0, 32, 255})
            for (int k = 0; k < 3; k++) {
              int a = jr((native.data[j + k] * da + bg * (255 - da)) / 255.),
                  b = jr((want[j + k] * sa + bg * (255 - sa)) / 255.);
              frameMax = std::max(frameMax, std::abs(a - b));
            }
        }
        rgbMax[sc] = std::max(rgbMax[sc], frameMax);
        if (frameMax > 10)
          std::cerr << "large error case=" << cases << " scale=" << sc << " rgb=" << frameMax
                    << "\n";
        if (cases == 39 && sc == 0) {
          std::ofstream a("qa/cabin-native.rgba", std::ios::binary),
              b("qa/cabin-original.rgba", std::ios::binary);
          a.write((char *)native.data.data(), native.data.size());
          b.write((char *)want.data(), want.size());
        }
      }
      cases++;
    }
    gzclose(gz);
    std::cout << "cabin cases=" << cases << " pixels=" << pixels[0] << "," << pixels[1]
              << " diffBytes=" << diffs[0] << "," << diffs[1] << " alphaMax=" << alphaMax[0] << ","
              << alphaMax[1] << " compositeMax=" << rgbMax[0] << "," << rgbMax[1] << "\n";
    if (cases != 104 || rgbMax[0] > 3 || alphaMax[0] > 1 || rgbMax[1] > 6 || alphaMax[1] > 6)
      throw std::runtime_error("cabin raster tolerance");

    World w;
    w.cols = 64;
    w.rows = 80;
    w.seed = 12345;
    w.surface.assign(64, 720);
    w.tiles.resize(64 * 80);
    for (int y = 45; y < 80; y++)
      for (int x = 0; x < 64; x++)
        w.tiles[y * 64 + x] = y == 79 ? 9 : 1;
    ship::Access access;
    access.x = 512;
    access.y = ship::floor(w, 512);
    ship::Passenger eva;
    eva.putOnSurface(w, ship::foot(w, 512) - 25);
    std::ifstream trace("reference/ship-cabin-1.6.7/trace.txt");
    auto movie = gzopen("reference/ship-cabin-1.6.7/movie.gz", "rb");
    if (!movie)
      throw std::runtime_error("movie corpus");
    int frame = -1, movieFrames = 0, movieRGB = 0, movieAlpha = 0;
    ship::CabinCompositor replay;
    auto ground = ship::pose(w, 512);
    auto close = [](double a, double b) {
      if (std::abs(a - b) > 1e-9 * std::max({1., std::abs(a), std::abs(b)}))
        throw std::runtime_error("native replay drift");
    };
    while (std::getline(trace, line)) {
      std::istringstream row(line);
      int target;
      std::string phase;
      ship::CabinPose want;
      double ramp, dx, dy;
      bool visible;
      eva::Pose ev;
      double scale;
      row >> target >> phase >> want.time >> want.hatch >> ramp >> want.pilot >> want.inDoor >>
          want.leaving >> want.lights >> visible >> dx >> dy >> ev.time >> ev.phase >> ev.walk >>
          ev.air >> ev.fly >> ev.thrust >> ev.crouch >> ev.rise >> ev.direction >> scale;
      if (!row)
        throw std::runtime_error("trace row");
      while (frame < target) {
        frame++;
        if (frame == 0)
          access.board(w, eva);
        if (access.seated() && access.elapsed > .6)
          access.exit();
        access.step(w, eva, 1. / 60);
      }
      if (access.phase != phase || access.visibleEVA() != visible)
        throw std::runtime_error("phase or visibility drift");
      auto pose = ship::accessCabinPose(access);
      close(pose.time, want.time);
      close(pose.hatch, want.hatch);
      close(pose.pilot, want.pilot);
      close(access.ramp, ramp);
      close(eva.x - access.x, dx);
      close(eva.y - access.y, dy);
      close(eva.evaScale * .8, scale);
      if (pose.inDoor != want.inDoor || pose.leaving != want.leaving || pose.lights != want.lights)
        throw std::runtime_error("door/light flags drift");
      auto &body = replay.get(pose);
      auto native = ship::render(ground, std::sin(pose.time * 2.75) > .65, 320, 270, 160, 190, .8,
                                 true, &body, access.ramp);
      startup::Canvas scene(320, 270);
      scene.r = std::move(native);
      if (visible) {
        auto image = eva::scaled(ev, scale);
        ship::cabinBlit(scene, image, jr(160 + dx - 42 * scale), jr(190 + dy - 73 * scale));
      }
      std::vector<uint8_t> original(scene.r.data.size());
      if (gzread(movie, original.data(), original.size()) != int(original.size()))
        throw std::runtime_error("movie frame");
      for (size_t j = 0; j < original.size(); j += 4) {
        int da = scene.r.data[j + 3], sa = original[j + 3];
        movieAlpha = std::max(movieAlpha, std::abs(da - sa));
        for (int bg : {0, 32, 255})
          for (int k = 0; k < 3; k++) {
            int a = jr((scene.r.data[j + k] * da + bg * (255 - da)) / 255.),
                b = jr((original[j + k] * sa + bg * (255 - sa)) / 255.);
            movieRGB = std::max(movieRGB, std::abs(a - b));
          }
      }
      movieFrames++;
    }
    gzclose(movie);
    std::cout << "native replay frames=" << movieFrames << " movie_alpha=" << movieAlpha
              << " movie_composite=" << movieRGB << "\n";
    if (movieFrames < 90 || movieAlpha > 6 || movieRGB > 6)
      throw std::runtime_error("movie raster tolerance");
    ship::CabinCompositor idle;
    ship::CabinPose still;
    idle.get(still);
    auto rev = idle.revision;
    still.time = .001;
    idle.get(still);
    if (idle.revision != rev)
      throw std::runtime_error("idle hull rebuilt");
    still.inDoor = true;
    still.leaving = false;
    still.hatch = .3;
    idle.get(still);
    rev = idle.revision;
    still.leaving = true;
    idle.get(still);
    if (idle.revision == rev)
      throw std::runtime_error("leaving direction stale");
    for (double bad : {-1., double(INFINITY), double(NAN), 1.1}) {
      still.hatch = bad;
      bool rejected = false;
      try {
        idle.get(still);
      } catch (...) {
        rejected = true;
      }
      if (!rejected)
        throw std::runtime_error("invalid hatch accepted");
    }
    std::cout << "PASS cabin art bits=" << sizeof(void *) * 8 << "\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL cabin art " << e.what() << "\n";
    return 1;
  }
}
