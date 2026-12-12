#pragma once
#include "journey_pack.hpp"
#include "journey_service_art.hpp"
namespace vy::expedition {
//173 Stateless ORBE original1750 composition; quotations are borrowed snapshots.
struct JourneyTrade {
 static constexpr uint32_t PAPER=0xf1e6cbff,MINT=0xa9e0c8ff,DIM=0xc1cdbbff,WARM=0xffc38cff,WELL=0x12252dff,RAIL=0x667b78ff;
 template<class F>static void image(int item,double x,double y,int size,F fill){
  std::array<uint32_t,144>pixels{};JourneyPack::icon(item,0,0,[&](double a,double b,double,double,uint32_t c){pixels[size_t(b)*12+size_t(a)]=c;});
  for(int yy=0;yy<size;++yy)for(int xx=0;xx<size;++xx){int sx=((2*xx+1)*12-1)/(2*size),sy=((2*yy+1)*12-1)/(2*size);auto c=pixels[size_t(sy)*12+sx];if(c)fill(x+xx,y+yy,1,1,c);}
 }
 template<class F,class T>static void draw(const JourneyPanel&p,F fill,T text){
  if(!p.tradeOpen)return;using L=JourneyTradeLayout;auto r=L::panel(p.modal);double x=r.x,y=r.y,W=r.w,H=r.h,right=x+W-10;
  auto label=[&](std::string s,double xx,double yy,double w,uint32_t c=PAPER){size_t max=size_t(std::max(0.,std::floor(w/6)));auto cp=JourneyVisual::codepoints(s);if(cp.size()>max){cp.resize(max>3?max-3:0);s.clear();for(auto ch:cp)s+=ch<128?char(ch):'?';s+="...";}text(s,xx,yy,w,c);};
  auto align=[&](const std::string&s,double xx,double yy,uint32_t c,bool center=false){label(s,xx-std::floor((s.size()*6-1)*(center?.5:1)),yy,s.size()*6,c);};
  auto plate=[&](double xx,double yy,double w,double h,uint32_t color=WELL,uint32_t edge=RAIL){JourneyInk::plate(fill,xx,yy,w,h,color,edge);};
  uint32_t back=p.modal=="shop"?0x12232cff:p.modal=="orbeOre"?0x13232fff:p.modal=="orbeMetals"?0x14252dff:WELL;
  uint32_t edge=p.modal=="shop"?0x576a6bff:p.modal=="orbeOre"?0x587277ff:p.modal=="orbeMetals"?0x697d79ff:RAIL;
  uint32_t face=p.modal=="shop"?0x21343cff:p.modal=="orbeOre"?0x293e44ff:p.modal=="orbeMetals"?0x293e45ff:0x304444ff;
  uint32_t accent=p.modal=="shop"?0xf3ae72ff:p.modal=="orbeOre"?0xe28964ff:p.modal=="orbeMetals"?0xf2af7dff:WARM;
  int header=p.modal=="shop"?17:p.modal=="orbeOre"?16:18;
  fill(0,0,480,270,0x060e13c2);plate(x,y,W,H,back,edge);fill(x+3,y+3,W-6,header,face);fill(x+3,y+3,3,header,accent);
  label(p.modal=="shop"?"ORBE / SUMINISTROS":p.modal=="recycle"?"ORBE / CANJE":p.modal=="orbeOre"?"ORBE / LOTES TX":"ORBE / METALES",x+10,y+9,210);
  align(p.modal=="shop"||p.modal=="orbeOre"?"A-01":std::to_string(p.credits.value_or(0))+" CR",right,y+9,MINT);
  if(p.modal=="shop"){
   double wide=108,xx=x+wide+12,yp=y+24;fill(x+7,yp,wide-2,59,0x192e39ff);for(int i=8;i<wide-6;i+=11)fill(x+7+i,yp,1,58,0x253c43ff);
   services140::Canvas canvas([&](const services140::Command&a){fill(a[0],a[1],a[2],a[3],uint32_t(a[4])<<24|uint32_t(a[5])<<16|uint32_t(a[6])<<8|255);});services140::supply::caseArt(canvas,x+6+wide/2,yp+39,80,25);
   align("N-01",x+6+wide/2,yp+46,WARM,true);label("MALETIN DE HABITAT",xx,yp+2,212);fill(xx,yp+13,x+W-9-xx,1,RAIL);
   label("PRECIO / IOLITA",xx,yp+19,164);align("20",right,yp+19,0xdea0f6ff);label("LIBRES EN MOCHILA",xx,yp+33,164);align(std::to_string(p.tradeIolite),right,yp+33,MINT);label("UNA UNIDAD N-01",xx,yp+47,198,0xdea0f6ff);
   label(p.engineeringLines.empty()?"":p.engineeringLines[0],x+9,y+H-76,W-18,MINT);label("Compra explicita / pilas libres",x+9,y+H-65,W-18,DIM);
  }else if(p.modal=="orbeOre"){
   double iw=100,lx=x+iw+14;plate(x+7,y+24,iw-1,71,0x233644ff,0x587277ff);for(int j=10;j<iw-4;j+=9)fill(x+7+j,y+26,1,63,0x304855ff);image(2,x+7+std::floor((iw-49)/2),y+28,49,fill);align("TX / 20",x+7+iw/2,y+80,WARM,true);
   label("LOTE DE TERMOXITA",lx,y+27,222);fill(lx,y+40,x+W-9-lx,1,RAIL);label("PRECIO",lx,y+47,160);align("10 CR",right,y+47,WARM);label("SALDO",lx,y+63,160);align(std::to_string(p.credits.value_or(0)),right,y+63,MINT);label("EN MOCHILA",lx,y+79,160);align(std::to_string(p.tradeTX),right,y+79,MINT);
   label(p.tradeReceipt?"RECIBIDO / vuelve para otro lote":p.engineeringLines.empty()?"":p.engineeringLines[0],x+9,y+H-47,W-18,p.tradeReceipt?MINT:WARM);
  }else{
   bool exchange=p.modal=="recycle";double rate=x+195,qty=x+296;
   label("MATERIAL",x+10,y+25,120,DIM);align(exchange?"UD/CR":"CR/UD",rate,y+25,DIM,true);if(exchange)align("LIBRES",right,y+25,DIM);else align("LIBRES",qty,y+25,DIM,true);
   for(size_t k=0;k<p.tradeRows.size();++k){const auto&q=p.tradeRows[k];auto a=L::row(p.modal,k);bool active=k==p.tradeRow;fill(a.x,a.y,a.w,a.h,exchange?(active?0x335352ff:k%2?0x20343cff:0x253c42ff):(active?0x365352ff:k?0x253943ff:0x2c4043ff));bool focus=false;for(size_t bi=0;bi<p.buttons.size();++bi)if(bi==p.selected&&p.buttons[bi].kind==JourneyPanel::Kind::TradeRow&&p.buttons[bi].cargoIndex==int(k))focus=true;if(focus)fill(a.x,a.y+a.h-1,a.w,1,MINT);if(active){fill(a.x,a.y,3,a.h,WARM);fill(a.x+3,a.y,a.w-3,1,RAIL);}
    int size=exchange?13:24;double mid=a.y+std::floor(a.h/2);image(q.item,a.x+(exchange?5:7),mid-std::floor(size/2),size,fill);label(JourneyServicePanel::name(q.id),a.x+(exchange?26:37),mid-3,130,active?PAPER:DIM);align(std::to_string(q.rate)+(exchange?"":" CR"),rate,mid-3,WARM,true);align(std::to_string(q.free),exchange?right-4:qty,mid-3,q.free?MINT:DIM,!exchange);
   }
   if(p.tradeRow<p.tradeRows.size()){const auto&q=p.tradeRows[p.tradeRow];std::string msg=exchange?"TODOS: "+std::to_string(q.lots*q.rate)+" uds > "+std::to_string(q.lots)+" CR / resto "+std::to_string(q.remainder):"UNA UNIDAD / "+std::to_string(q.rate)+" CR / a mochila";label(msg,x+10,y+H-(exchange?42:51),W-22,PAPER);if(!exchange)label(p.engineeringLines.empty()?"":p.engineeringLines[0],x+11,y+H-40,W-22,MINT);}
  }
  // The very same rectangles feed pointer hit testing and this paint loop.
  for(size_t i=0;i<p.buttons.size();++i){const auto&b=p.buttons[i];if(b.kind==JourneyPanel::Kind::TradeRow)continue;auto a=p.layout.targets[i];a.x/=2;a.y/=2;a.w/=2;a.h/=2;if(a.w<=0||a.h<=0)continue;bool focus=i==p.selected;plate(a.x,a.y,a.w,a.h,!b.enabled?0x21343cff:focus?0x314d4dff:0x12232cff,!b.enabled?0x576a6bff:focus?MINT:0x9ba699ff);if(focus&&b.enabled)fill(a.x+2,a.y+2,2,a.h-4,WARM);
   std::string caption=b.kind==JourneyPanel::Kind::Checkpoint?"GUARDAR F5":b.kind==JourneyPanel::Kind::Reload?"RECARGAR":b.kind==JourneyPanel::Kind::AskDiscard?"DESCARTAR...":b.kind==JourneyPanel::Kind::Pause?"PAUSA":b.kind==JourneyPanel::Kind::Resume?"CONTINUAR":b.label;double ww=std::min(a.w-10,double(caption.size()*6));label(caption,a.x+(a.w-ww)/2,a.y+std::floor((a.h-7)/2),ww,b.enabled?PAPER:0x9baca8ff);
  }
  label(p.state.paused?"PAUSA / Esc continua":p.storage,66,229,348,p.state.blocked?WARM:DIM);
 }
};
}
