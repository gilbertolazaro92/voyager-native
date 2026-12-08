#pragma once
namespace vy::expedition {
inline constexpr int APP_TO_JOURNEY=86;
// Sequential entry functions MUST release App/host/audio/window/SDL before returning.
// No recursion, nested App, shared inventory or background simulation.
template<class AppEntry,class ManagerEntry>int sessionLoop(AppEntry app,ManagerEntry manager){
 bool returning=false;
 for(;;){int code=app(returning);if(code!=APP_TO_JOURNEY)return code;int next=manager();if(next!=0)return next;returning=true;}
}
} // namespace vy::expedition
