#pragma once
#include "startup_console.hpp"
#include "changelog_data.hpp"
#include <vector>
namespace vy::startup {
// Native PC forms on original1750 enamel. No input, config mutation or IO.
struct SecondaryUI {
 using C=StartupConsole;using I=expedition::JourneyInk;
 static Box seed(int i){if(i==6)return {64,72,352,20};if(i==4)return {64,94,352,20};if(i==5)return {64,116,352,20};if(i==7)return {64,138,352,20};if(i==8)return {64,160,352,20};return {64+(i%2)*184,184+(i/2)*24,168,20};}
 static constexpr Box creditsFrame{100,53,280,170},controlsFrame{61,34,358,202},controlsBack{174,213,132,19};
 static Box credit(int i){return {147,122+24*i,186,20};}
 static void text(Canvas&c,const std::string&s,int x,int y,int w,const char*color="#bfd0c4",int align=0){uiText(c,C::shorten(s,w),x,y,color,align);}
 static void frame(Canvas&c,Box b,const std::string&title){c.R(0,0,480,270,"#122128");C::plate(c,b);text(c,title,240,b.y+8,b.w-16,"#f8eac4",1);}
 static Canvas credits(bool es,int selected){Canvas c(480,270);C::plate(c,creditsFrame);
  const std::string heading=es?"CRÉDITOS":"CREDITS";Canvas h(130,12);uiText(h,heading,0,1,"#ffcf6b",0,true);int hx=jr(240-C::width(heading));for(int y=0;y<12;++y)for(int x=0;x<130;++x){auto*p=&h.r.data[(y*130+x)*4];if(p[3])c.rect(hx+x*2,64+y*2,2,2,{p[0],p[1],p[2]});}text(c,es?"CREADO PARA LA COMUNIDAD":"CREATED FOR THE COMMUNITY",240,94,260,"#bfd0c4",1);text(c,"GILBERTO LAZARO",240,108,260,"#f7ecd1",1);
  const char*ids[]={"contact","resume","news","back"};const char*a[]={"CONTACTO","Repetir presentación","NOVEDADES 1.8.x","ESC: Volver"};const char*b[]={"CONTACT","Replay presentation","WHAT'S NEW 1.8.x","ESC: Back"};for(int i=0;i<4;++i)C::button(c,credit(i),ids[i],es?a[i]:b[i],selected==i);return c;
 }
  // Visor "Novedades 1.8.x" (ronda-244): scroll con FLECHAS/PGUP/PGDN; ESC vuelve
  // a Créditos. Contenido verbatim saneado en changelog_data.hpp.
  static Canvas changelog(bool es,int scroll){
   Canvas c(480,270);C::plate(c,{8,8,464,254});
   text(c,es?"NOVEDADES 1.8.x":"WHAT'S NEW 1.8.x",240,14,440,"#f8eac4",1);
   auto raw=vy::changelog::lines(es);
   std::vector<std::pair<std::string,const char*>> wrapped; // línea + color, por línea CRUDA
   for(const auto&l:raw){
     const char*col=l.rfind("PORT:",0)==0?"#a5e6cf":(l.rfind("- ",0)==0?"#f7ecd1":"#ffcf6b");
     auto wl=C::words(l,440,100);
     for(auto&x:wl)wrapped.emplace_back(x,col);
   }
   const int y0=30,stride=10,visible=20;
   const int maxScroll=std::max(0,int(wrapped.size())-visible);
   const int at=std::max(0,std::min(scroll,maxScroll));
   for(int i=0;i<visible&&at+i<int(wrapped.size());++i){
     const auto&[line,col]=wrapped[size_t(at+i)];
     text(c,line,20,y0+i*stride,444,col,0);
   }
   text(c,(es?"Lineas ":"Lines ")+std::to_string(at+1)+"-"+std::to_string(std::min(at+visible,int(wrapped.size())))+" "+(es?"de":"of")+" "+std::to_string(wrapped.size()),20,236,200,"#a5e6cf",0);
   text(c,es?"FLECHAS: DESPLAZAR   ESC: VOLVER":"ARROWS: SCROLL   ESC: BACK",240,246,440,"#bfd0c4",1);
   return c;
  }
 static Canvas controls(bool es){Canvas c(480,270);C::plate(c,controlsFrame);text(c,es?"CONTROLES / PC NATIVO":"CONTROLS / NATIVE PC",240,41,334,"#f8eac4",1);
  // Entry controls apply to BOTH launch paths. In-game F1 is context-specific;
  // do not silently advertise Web flight/E shortcuts in the legacy laboratory.
  const char*a[]={"MENÚS / TECLADO Y MANDO","FLECHAS / CRUCETA: SELECCIONAR","ENTER / A: CONFIRMAR   ESC / B: VOLVER","RATÓN: ELEGIR EL BOTÓN VISIBLE","JUEGO NORMAL / ALONDRA","TAB: ACCIONES DEL PANEL ACTUAL","F5: GUARDAR   ESC: PAUSA","LABORATORIO / SUPERFICIE","A/D: MOVER   ESPACIO: SALTO   W: JET","E / CLIC: USAR   C: ACCESO A ALONDRA","I: MOCHILA   K: CUADERNO EN CABINA","F1: GUÍA   F9: CARGAR   F2: AJUSTES"};
  const char*b[]={"MENUS / KEYBOARD AND GAMEPAD","ARROWS / D-PAD: SELECT","ENTER / A: CONFIRM   ESC / B: BACK","MOUSE: CHOOSE A VISIBLE BUTTON","NORMAL GAME / ALONDRA","TAB: ACTIONS FOR THE CURRENT PANEL","F5: SAVE   ESC: PAUSE","LABORATORY / SURFACE","A/D: MOVE   SPACE: JUMP   W: JET","E / CLICK: USE   C: ALONDRA ACCESS","I: BACKPACK   K: LIBRARY IN CABIN","F1: GUIDE   F9: LOAD   F2: SETTINGS"};
  for(int i=0;i<12;++i)text(c,es?a[i]:b[i],73,57+i*12,334,(i==0||i==4||i==7)?"#f0aa68":"#f7ecd1");C::button(c,controlsBack,"back",es?"ESC: Volver":"ESC: Back",true);return c;
 }
};
}
