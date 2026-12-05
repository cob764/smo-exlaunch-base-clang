#include <exl/lib.hpp>
#include <mallow/mallow.hpp>
#include "Library/Controller/InputFunction.h"
#include "Player/PlayerActorHakoniwa.h"
#include "System/GameDataFunction.h"
#include "Library/LiveActor/ActorPoseUtil.h"
extern bool deathbgmtrigger;  // defined in StageSceneStateModConfig.cpp
extern bool deathoncmdtrigger;  // defined in StageSceneStateModConfig.cpp
extern bool moonjumptrigger;  // defined in StageSceneStateModConfig.cpp
extern int kMoonJumpValues;  // defined in StageSceneStateModConfig.cpp
using mallow::log::logLine;
namespace ca {
HOOK_DEFINE_TRAMPOLINE(MoonJumpHook) {
    static void Callback(PlayerActorHakoniwa* player) {
        Orig(player);  // run the real movement/physics first
        if (moonjumptrigger) {
            //mallow::log::logLine("MoonJumpValues=%d", kMoonJumpValues);
            if (al::isPadHoldR(-1)) {
                f32 y = al::getTrans(player).y;
                switch (kMoonJumpValues) {
                case 0:
                    al::setTransY(player, y + 50.0f);  // adjust speed to taste
                    break;
                case 1:
                    al::setTransY(player, y + 100.0f);  // adjust
                    break;
                case 2:
                    al::setTransY(player, y + 200.0f);  // adjust
                    break;
                default:
                    al::setTransY(player, y + 200.0f);  // adjust
                    break;
                }
            }
        }
    }
};
void installMoonJump() {
    MoonJumpHook::InstallAtSymbol("_ZN19PlayerActorHakoniwa8movementEv");
}
HOOK_DEFINE_TRAMPOLINE(DeathHook) {
    static void Callback(PlayerActorHakoniwa* player) {
        if (deathoncmdtrigger) {
            if (al::isPadTriggerL(-1)) {
            logLine("Death hook triggered");
            GameDataFunction::killPlayer(player);
            }
        }
        Orig(player);
    }
};
void installDeathHook() {
    DeathHook::InstallAtSymbol("_ZN19PlayerActorHakoniwa8movementEv");
}
}