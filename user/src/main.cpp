#include <exl/lib.hpp>
#include <mallow/mallow.hpp>

#include "ActorFactory/actorPatches.h"
#include "Kingdom-18/Kingdom-18-patches.h"
#include "Bgm/DisableBgmResetOnDeath.h"
#include "Library/Controller/InputFunction.h"
#include "ModOptions.h"
#include "Scene/StageScene.h"
#include "Bgm/CustomMusicList.h"
#include "Scene/PauseMenuHooks.h"
#include "DebugOptions.h"

using mallow::log::logLine;

extern "C" void userMain() {
    mallow::init::installHooks();
    ca::actorPatches();
    installKingdom18Patches();
    ca::addMusicList();
    ca::installBgmTraceHooks(); //Reports all BGM start/stop calls to the log, useful for debugging its defined in the DisableBgmResetOnDeath.cpp file
    PauseMenuHooks::installPauseMenuHooks();
    ca::installDisableBgmResetOnDeath();
    ca::installMoonJump();
    ca::installDeathHook();
}
