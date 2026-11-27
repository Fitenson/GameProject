#include <raylib.h>
#include "Engine/Core.h"
#include "Src/Features/Game/Game.h"
#include "Src/Features/Game/Visitor/GameVisitor.h"
#include "Src/Features/Visitor/MoveVisitor.h"
#include "Src/Features/Visitor/RoomVisitor.h"
#include "Src/Features/Visitor/AttackVisitor.h"
#include "Src/Features/Visitor/AssemblyWeaponVisitor.h"
#include "Src/Features/Visitor/SpawnVisitor.h"
#include "Src/Features/Visitor/InteractVisitor.h"

int main()
{
    Engine::ApplicationConfig config{
        .width = 1280,
        .height = 720,
        .title = "Attack",
        .targetFPS = 60,
        .exitOnEscape = false
    };

    Engine::Application app(config);
    Game game(app);

    GameVisitor gameVisitor;
    MoveVisitor moveVisitor;
    RoomVisitor roomVisitor;
    AttackVisitor attackVisitor;
    AssemblyWeaponVisitor assemblyWeaponVisitor;
    SpawnVisitor spawnVisitor;
    InteractVisitor interactVisitor;

    app.run([&](float deltaTime) {
        GameContext& context = game.getContext();
        context.deltaTime = deltaTime;

        moveVisitor.setDeltaTime(deltaTime);
        attackVisitor.setDeltaTime(deltaTime);
        spawnVisitor.setDeltaTime(deltaTime);

        Player* player = (context.player && context.player->getCharacter().getAvatar())
            ? context.player.get()
            : nullptr;
        World* world = context.world ? context.world.get() : nullptr;

        assemblyWeaponVisitor.setPlayer(player);
        moveVisitor.setPlayer(player);
        spawnVisitor.setPlayer(player);
        attackVisitor.setPlayer(player);
        interactVisitor.setPlayer(player);
        roomVisitor.setContext(&context);

        if (!context.isPaused) {
            if (player != nullptr) {
                player->accept(assemblyWeaponVisitor);
                player->accept(moveVisitor);
                player->accept(roomVisitor);
                player->accept(attackVisitor);
            }

            if (world != nullptr) {
                world->accept(moveVisitor);
                world->accept(spawnVisitor);
                world->accept(attackVisitor);
                world->accept(interactVisitor);
            }
        }

        game.accept(gameVisitor);
    });

    return 0;
}