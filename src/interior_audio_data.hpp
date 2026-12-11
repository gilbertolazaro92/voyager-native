#pragma once
#include "foley_data.hpp"
//162 Original1750 CUES/mixer classification. Generated for build time only.
namespace vy::foley {
inline const std::vector<Spec> interiorSpecs = {
{"pursuitServo",6,{{0.2,154,266,0.28,0,0.016,0,0,0,2},{0.11,0,0,0.31,0.031,0.005,530,1600,0,0},{0.04,894,880.59,0.16,0.108,0.002,0,0,0,2}}},
{"shieldHit",6,{{0.18,1160,423,0.3,0,0.004,0,0,0,3},{0.1,0,0,0.39,0,0.005,1250,4500,0,0}}},
{"shieldBreak",6,{{0.32,1080,129,0.41,0,0.006,0,0,0,3},{0.25,0,0,0.68,0.02,0.003,970,4200,52,0},{0.075,206,202.91,0.22,0.24,0.002,0,0,0,2}}},
{"suitHit",6,{{0.22,139.4,64.78,0.65,0,0.004,0,0,0,1},{0.15,0,0,0.68,0,0.003,285,1800,52,0},{0.075,248,244.28,0.2,0.085,0.002,0,0,0,2}}},
{"wall",6,{{0.07,490,482.65,0.21,0,0.002,0,0,0,2},{0.13,0,0,0.81,0,0.003,610,3150,52,0}}},
{"toolReady",7,{{0.095,613,617.904,0.25,0,0.008,0,0,0,1},{0.14,920,927.36,0.27,0.072,0.008,0,0,0,1}}},
};
inline constexpr double interiorRoomSpec[6]={95,110,850,0.19,0.32,0};
inline bool interiorUICue(const std::string&id){return id=="radioCut"||id=="linkPair"||id=="returnLatch"||id=="logEntry"||id=="chartStamp"||id=="relayReady"||id=="boardApproach"||id=="boardTransfer"||id=="manifestSeal"||id=="acRay"||id=="acSeeker"||id=="acIncoming"||id=="acImpact"||id=="reactorBurst"||id=="boardClamp"||id=="gateWake"||id=="passAccept"||id=="passReject"||id=="pageTurn"||id=="orePress"||id=="portalLatch"||id=="packClose"||id=="stack"||id=="mark"||id=="detent"||id=="panel"||id=="send"||id=="receive"||id=="partial"||id=="deny"||id=="switchOn";}
inline bool interiorAlarmCue(const std::string&id){return id=="acImpact"||id=="passAccept"||id=="passReject"||id=="relayReady"||id=="manifestSeal"||id=="dry"||id=="reserve"||id=="radarRisk"||id=="shieldBreak"||id=="suitHit"||id=="toolReady";}
}
