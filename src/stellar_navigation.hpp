#pragma once
#include "galaxy.hpp"
// bearings.js1.6.11, coordinates/advice only. No drive, authorisations or save mutation.
namespace vy::stellar {
inline std::optional<size_t> firstLeg(const galaxy::Atlas&a,size_t from,size_t to){
 if(from>=a.stars.size()||to>=a.stars.size()||from==to)return {};
 const size_t n=a.stars.size();std::vector<int> price(n,INT_MAX);std::vector<bool> used(n,false);std::vector<std::optional<size_t>> first(n);price[from]=0;
 for(size_t t=0;t<n;++t){size_t u=n;for(size_t i=0;i<n;++i)if(!used[i]&&(u==n||price[i]<price[u]))u=i;
  if(u==n||price[u]==INT_MAX)break;
  if(u==to)return first[u];
  used[u]=true;
  for(size_t v=0;v<n;++v){if(used[v])continue;auto cost=galaxy::fare(&a.stars[u],&a.stars[v]);if(!cost||!*cost)continue;int sum=price[u]+*cost*100+1;if(sum<price[v]){price[v]=sum;first[v]=first[u]?first[u]:std::optional<size_t>{v};}}
 }return {};
}
inline std::optional<size_t> nextPort(const galaxy::Atlas&a,size_t from,size_t selected){
 if(from>=a.stars.size())return {};
 std::vector<size_t> ports;for(size_t i=0;i<a.stars.size();++i)if(a.stars[i].port)ports.push_back(i);
 auto dd=[&](size_t i){double x=double(a.stars[i].x)-a.stars[from].x,y=double(a.stars[i].y)-a.stars[from].y;return x*x+y*y;};
 std::stable_sort(ports.begin(),ports.end(),[&](size_t i,size_t j){if((i==from)!=(j==from))return i!=from;if(dd(i)!=dd(j))return dd(i)<dd(j);return a.stars[i].i<a.stars[j].i;});
 if(ports.empty())return {};
 auto p=std::find(ports.begin(),ports.end(),selected);return p==ports.end()||++p==ports.end()?ports[0]:*p;
}
struct Route {std::vector<size_t> stops;int cost=0;};
inline std::optional<Route> route(const galaxy::Atlas&a,size_t from,size_t to){
 if(from>=a.stars.size()||to>=a.stars.size())return {};
 Route r;r.stops.push_back(from);
 while(from!=to){auto leg=firstLeg(a,from,to);if(!leg||std::find(r.stops.begin(),r.stops.end(),*leg)!=r.stops.end())return {};auto cost=galaxy::fare(&a.stars[from],&a.stars[*leg]);if(!cost||!*cost)return {};r.cost+=*cost;r.stops.push_back(*leg);from=*leg;}
 return r;
}
} // namespace vy::stellar
