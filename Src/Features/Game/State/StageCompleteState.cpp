#include "StageCompleteState.h"

void GameState::StageComplete::enter(GameFSM::Control& control)
{
    GameContext& context = control.context();

    leaving = false;
    context.isPaused = true;   // stop the visitors while the dialog is open

    context.dialog = makeUnique<Engine::UI::Dialog>(
        "GAME COMPLETE",
        "You defeated the Zombie King!"
    );
    context.dialog->addButton("MAIN MENU");
}

void GameState::StageComplete::update(GameFSM::FullControl& control)
{
    GameContext& context = control.context();

    if (leaving)
    {
        leaving = false;

        context.navigation.pop();   // WorldScreen, shows AvatarMenuScreen
        context.navigation.pop();   // AvatarMenuScreen, shows MainMenuScreen

        context.world.reset();
        context.player.reset();
        control.changeTo<GameState::Loading>();
        return;
    }

    if (!context.dialog)
        return;

    if (context.dialog->update(context.deltaTime) == 0)
    {
        context.dialog.reset();
        context.lockedRoom = nullptr;
        leaving = true;
    }
}

void GameState::StageComplete::react(
    const RenderEvent& event,
    GameFSM::EventControl& control)
{
    GameContext& context = control.context();

    if (context.dialog)
    {
        context.dialog->render(context.renderer);
    }
}

void GameState::StageComplete::exit(GameFSM::Control& control)
{
    GameContext& context = control.context();

    context.isPaused = false;
    context.dialog.reset();
}