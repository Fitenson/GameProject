#include "PausedState.h"
#include "../../Menu/ArmoryMenuScreen.h"

namespace
{
    UniquePtr<Engine::UI::Dialog> createPauseDialog()
    {
        auto dialog = makeUnique<Engine::UI::Dialog>("PAUSED");

        dialog->addButton("RESUME");
        dialog->addButton("ARMORY");
        dialog->addButton("MAIN MENU");

        return dialog;
    }
}

void GameState::Paused::enter(GameFSM::Control& control)
{
    GameContext& context = control.context();

    leaving = false;
    context.isPaused = true;
    context.dialog = createPauseDialog();
}

void GameState::Paused::update(GameFSM::FullControl& control)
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

    // Armory was closed. Return to Gameplay
    if (!context.dialog)
    {
        if (!context.isPaused)
        {
            control.changeTo<GameState::Playing>();
        }

        return;
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        context.isPaused = false;
        control.changeTo<GameState::Playing>();
        return;
    }

    switch (context.dialog->update(context.deltaTime))
    {
    case 0:
        // Resume gameplay.
        context.isPaused = false;
        control.changeTo<GameState::Playing>();
        break;

    case 1:
        // Open Armory while keeping gameplay paused.
        context.dialog.reset();

        context.navigation.push(
            makeUnique<ArmoryMenuScreen>(context)
        );
        break;

    case 2:
        context.dialog.reset();
        context.lockedRoom = nullptr;
        leaving = true;
        break;

    default:
        break;
    }
}

void GameState::Paused::react(
    const RenderEvent&,
    GameFSM::EventControl& control
)
{
    GameContext& context = control.context();

    if (context.dialog)
    {
        context.dialog->render(context.renderer);
    }
}

void GameState::Paused::exit(GameFSM::Control& control)
{
    GameContext& context = control.context();

    context.isPaused = false;
    context.dialog.reset();
}