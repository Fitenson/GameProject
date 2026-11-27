#include "GameOverState.h"

void GameState::GameOver::enter(GameFSM::Control& control)
{
    leaving = false;
}

void GameState::GameOver::update(GameFSM::FullControl& control)
{
    GameContext& context = control.context();

    if (leaving)
    {
        leaving = false;

        context.navigation.pop();   // Pop WorldScreen, show AvatarMenuScreen
        context.navigation.pop();   // Pop AvatarMenuScreen, show MainMenuScreen

        context.world.reset();
        context.player.reset();
        control.changeTo<GameState::Loading>();
        return;
    }

    // Create the dialog once.
    if (!context.dialog) {
        context.dialog = makeUnique<Engine::UI::Dialog>(
            "GAME OVER",
            "You have been defeated."
        );

        context.dialog->addButton("RETRY");
    }

    const int result = context.dialog->update(context.deltaTime);

    switch (result)
    {
    case 0:
        context.dialog.reset();
        context.lockedRoom = nullptr;
        leaving = true;
        return;

    default:
        break;
    }
}

void GameState::GameOver::react(
    const RenderEvent& event,
    GameFSM::EventControl& control)
{
    GameContext& context = control.context();

    if (context.dialog) {
        context.dialog->render(context.renderer);
    }
}

void GameState::GameOver::exit(GameFSM::Control& control)
{
    GameContext& context = control.context();

    context.isPaused = false;
    context.dialog.reset();
}