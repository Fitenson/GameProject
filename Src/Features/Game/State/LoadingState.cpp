
#include "LoadingState.h"

#include "../../Player/Player.h"
#include "../../Character/Character.h"
#include "../../Character/NPC/Ally.h"
#include "../../World/World.h"
#include "../../Character/Weapon/WeaponFactory.h"

void GameState::Loading::update(GameFSM::FullControl& control)
{
    GameContext& context = control.context();

    context.dialog.reset();

    if (!context.player || !context.world)
    {
        context.navigation.update(context.deltaTime);
        return;
    }

    control.changeTo<GameState::Playing>();
}

void GameState::Loading::react(
    const RenderEvent&,
    GameFSM::EventControl& control
)
{
    GameContext& context = control.context();

    context.navigation.render(context.renderer);
}