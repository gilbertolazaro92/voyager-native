#pragma once
#include "field_book_ui.hpp"
namespace vy::expedition {
struct JourneyBook {
 bool open=false;int selected=0,sheet=-1;
 static constexpr double scale=674./480.,top=32;
 void close(){open=false;selected=0;sheet=-1;}
 void show(const book::Field&b){close();open=true;selected=!b.data.unread.empty()?b.data.unread.front():!b.data.known.empty()?b.data.known.front():0;}
 startup::BookUI view()const{startup::BookUI ui;ui.open=open;ui.selected=selected;ui.sheet=sheet;ui.rows=7;return ui;}
 startup::Canvas render(const book::Field&b,bool pad=false)const{auto ui=view();return ui.render(b,true,pad);}
 std::optional<int>hit(const book::Field&b,double x,double y)const{
  if(!open)return {};auto ui=view();(void)ui.render(b,true);
  x/=scale;y=(y-top)/scale;for(const auto&c:ui.controls)if(c.box.contains(x,y))return c.id;return {};
 }
 void move(int delta){if(sheet<0)selected=((selected+delta)%items::COUNT+items::COUNT)%items::COUNT;}
 void back(){if(sheet>=0)sheet=-1;else close();}
};
} // namespace vy::expedition
