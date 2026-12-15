#pragma once
struct ReferenceSceneArt213:SceneArt{
  void sky(Painter &ink,double cameraY,BiomeMix m,Daylight day){
    background::sky(vw,vh,atmosphere,currentStars,[&](double x,double y,double w,double h,RGB c,double a){ink.rect(x,y,w,h,color(c,a));},cameraY,m,day);
  }
  void foliage(Painter &ink, double cameraX, double cameraY, const Quality &q, double time = 0,
               double wind = 0) {
    for (size_t i = 0; i < vegetation().nativeTrees.size(); ++i) {
      const auto &tree = vegetation().nativeTrees[i];
      if (tree.cut)
        continue;
      double sx = wrapDelta(cameraX, tree.x, strata.p->width());
      if (sx < -100 || sx > vw + 100)
        continue;
      bool canopy = botany::canopyKind(tree.kind);
      if (canopy && q.variants > 1)
        roots(ink, tree, jr(sx), jr(tree.y - cameraY));
      bool windy = canopy && tree.kind != "cactus" && tree.phase != 0 && q.wind &&
                   botany::sway(tree, time, wind);
      int id = -1000000 - int(i) * 2 - int(windy);
      const auto &t = picture(id, ink);
      image(id, jr(sx) - t.ax, jr(tree.y - cameraY) - t.ay, ink);
    }
    for (size_t i = 0; i < vegetation().nativePlants.size(); ++i) {
      const auto &p = vegetation().nativePlants[i];
      if (p.cut)
        continue;
      double sx = wrapDelta(cameraX, p.x, strata.p->width());
      if (sx < -24 || sx > vw + 24)
        continue;
      image(-1000 - int(i), jr(sx) - 11, jr(p.y - cameraY) - 15, ink);
    }
  }
};
