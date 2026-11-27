#pragma once
#include <vector>
#include <raylib.h>
#include "Engine/Graphics.h"
#include "Engine/DataStructure.h"
#include "../Spawner/EnemySpawner.h"
#include "../Spawner/ItemSpawner.h"
#include "../Character/Combat/Target.h"
#include "./Room/Room.h"

class GameVisitor;

//  Manage room hierarchy using N-ary tree, contains current room display, controls the camera and enemy and item spawning
class World : public Engine::DataStructure::TreeNode {
public:
    World();

    typedef Engine::DataStructure::NTree<UniquePtr<Room>, 3> RoomTree;

    //  Maximum distance used when exploring the room
    static constexpr float exploreRadius = 300.0f;

    static constexpr float Deadzone = 0.1f;

    EnemySpawner& getEnemySpawner();
    ItemSpawner& getItemSpawner();

    Vector2 getFocus() const;
    void setFocus(const Vector2& focus);

    Engine::Graphics::CameraController& getCamera();
    const Engine::Graphics::CameraController& getCamera() const;

    UniquePtr<RoomTree>& getRooms();

    Room* getCurrentRoom();
    void setCurrentRoom(Room* room);

    // Moves the camera and updates the current room state
    void update(
        float deltaTime,
        const Vector2& playerPosition
    );

    // Draws the current room, puzzle objects, prisoner, items and enemies.
    void render(Engine::Graphics::Renderer& renderer);

    // Collects living enemies of the current room near the camera focus.
    void collectTargets(std::vector<Zombie*>& targets);

    // Lets a visitor act on the spawners and on the current room.
    void accept(GameVisitor& visitor);

private:
    //  Render entities in the current room
    void renderEntities(Engine::Graphics::Renderer& renderer);

    //  Keep the camera following the moving character
    void followDeadzone(const Vector2& target);

    UniquePtr<RoomTree> rooms;
    Room* currentRoom;
    Engine::Graphics::CameraController camera;
    EnemySpawner enemySpawner;
    ItemSpawner itemSpawner;
};