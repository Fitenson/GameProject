#include <raylib.h>
#include "GameVisitor.h"
#include "../Game.h"
#include "../../Menu/MainMenuScreen.h"

void GameVisitor::visit(Game& game)
{
    GameContext& context = game.getContext();

    // Initialize the first screen.
    if (context.navigation.isEmpty())
    {
        context.navigation.push(
            makeUnique<MainMenuScreen>(context)
        );
    }

    game.getState().update();

    // Update and render the navigation stack.
    context.navigation.update(context.deltaTime);
    context.navigation.render(context.renderer);

    // Render the active game state.
    game.getState().react(RenderEvent{});
}

void GameVisitor::visit(World& world) {}
void GameVisitor::visit(Map& map) {}
void GameVisitor::visit(Player& player) {}
void GameVisitor::visit(Zombie& zombie) {}
void GameVisitor::visit(ZombieKing& zombie) {}
void GameVisitor::visit(Ally& ally) {}

void GameVisitor::visit(Avatar& avatar) {}
void GameVisitor::visit(Soldier& soldier) {}
void GameVisitor::visit(Assasin& assasin) {}
void GameVisitor::visit(Tanker& tanker) {}

void GameVisitor::visit(Room& room) {}
void GameVisitor::visit(Entrance& entrance) {}
void GameVisitor::visit(Highway& highway) {}

void GameVisitor::visit(class Weapon& weapon) {}
void GameVisitor::visit(class Gun& gun) {}
void GameVisitor::visit(class Sword& sword) {}
void GameVisitor::visit(class HeavyGun& heavyGun) {}

void GameVisitor::visit(EnemySpawner& enemySpawner) {}
void GameVisitor::visit(ItemSpawner& itemSpawner) {}

void GameVisitor::visit(Key& key) {}
void GameVisitor::visit(Cage& cage) {}