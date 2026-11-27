#include "World.h"
#include "../Game/Visitor/GameVisitor.h"
#include "./Room/Entrance.h"
#include "./Room/Highway.h"
#include "./Room/Forest.h"
#include "./Room/Hospital.h"
#include "./Room/HospitalLobby.h"
#include "./Room/Office.h"
#include "./Room/MedicalBay.h"
#include "./Room/ParkingLot.h"

World::World() : rooms(nullptr), currentRoom(nullptr) {
    //  Get cell size to calculate room transition position
    const float cell = static_cast<float>(Cell::Size);

    //  Create Entrance room and set it as root
    rooms = World::RoomTree::create(makeUnique<Entrance>());
    Room* entrance = rooms->getValue().get();

    //  Create Highway room and attach it to the tree
    UniquePtr<World::RoomTree> highwayNode = World::RoomTree::create(makeUnique<Highway>());
    World::RoomTree* highwayTree = highwayNode.get();
    Highway* highway = static_cast<Highway*>(highwayTree->getValue().get());
    rooms->attachNTree(std::move(highwayNode));

    //  Create Forest room and attach it to the tree
    UniquePtr<World::RoomTree> forestNode = World::RoomTree::create(makeUnique<Forest>());
    Forest* forest = static_cast<Forest*>(forestNode->getValue().get());
    highwayTree->attachNTree(std::move(forestNode));

    //  Create Hospital room and attach it to the tree
    UniquePtr<World::RoomTree> hospitalNode = World::RoomTree::create(makeUnique<Hospital>());
    World::RoomTree* hospitalTree = hospitalNode.get();
    Hospital* hospital = static_cast<Hospital*>(hospitalTree->getValue().get());
    highwayTree->attachNTree(std::move(hospitalNode));

    // Create HospitalLobby room and attach it to the tree
    UniquePtr<World::RoomTree> lobbyNode = World::RoomTree::create(makeUnique<HospitalLobby>());
    World::RoomTree* lobbyTree = lobbyNode.get();
    HospitalLobby* lobby = static_cast<HospitalLobby*>(lobbyTree->getValue().get());
    hospitalTree->attachNTree(std::move(lobbyNode));

    //  Create Office room and attach it to the tree
    UniquePtr<World::RoomTree> officeNode = World::RoomTree::create(makeUnique<Office>());
    Office* office = static_cast<Office*>(officeNode->getValue().get());
    lobbyTree->attachNTree(std::move(officeNode));

    //  Create Medical Bay room and attach it to the tree
    UniquePtr<World::RoomTree> medicalBayNode = World::RoomTree::create(makeUnique<MedicalBay>());
    MedicalBay* medicalBay = static_cast<MedicalBay*>(medicalBayNode->getValue().get());
    lobbyTree->attachNTree(std::move(medicalBayNode));

    entrance->addExit({ entrance->getExitPoint(), highway, highway->getEntranceArrival() });
    highway->addExit({
        highway->getEntryPoint(),
        entrance,
        Vector2{ entrance->getExitPoint().x - 6.0f * cell, entrance->getExitPoint().y }
     });

    highway->addExit({ highway->getForestExit(), forest, forest->getMap().getSpawn() });
    forest->addExit({ forest->getEntryPoint(), highway, highway->getForestArrival() });

    highway->addExit({ highway->getHospitalExit(), hospital, hospital->getMap().getSpawn() });
    hospital->addExit({ hospital->getEntryPoint(), highway, highway->getHospitalArrival() });

    hospital->addExit({ hospital->getExitPoint(), lobby, lobby->getMap().getSpawn() });
    lobby->addExit({
        lobby->getEntryPoint(),
        hospital,
        Vector2{ hospital->getExitPoint().x, hospital->getExitPoint().y + 9.0f * cell }
    });

    lobby->addExit({ lobby->getOfficeExit(), office, office->getMap().getSpawn() });
    office->addExit({ office->getEntryPoint(), lobby, lobby->getOfficeEntry() });

    lobby->addExit({ lobby->getMedicalBayExit(), medicalBay, medicalBay->getMap().getSpawn() });
    medicalBay->addExit({ medicalBay->getEntryPoint(), lobby, lobby->getMedicalEntry() });

    UniquePtr<World::RoomTree> parkingNode = World::RoomTree::create(makeUnique<ParkingLot>());
    ParkingLot* parking = static_cast<ParkingLot*>(parkingNode->getValue().get());
    lobbyTree->attachNTree(std::move(parkingNode));

    lobby->addExit({ lobby->getParkingLotExit(), parking, parking->getMap().getSpawn() });
    parking->addExit({ parking->getEntryPoint(), lobby, lobby->getParkingLotEntry() });

    currentRoom = entrance;
}

Vector2 World::getFocus() const { return camera.getPosition(); }
void World::setFocus(const Vector2& focus) { camera.setPosition(focus); }

UniquePtr<World::RoomTree>& World::getRooms() { return rooms; }

Room* World::getCurrentRoom() { return currentRoom; }
void World::setCurrentRoom(Room* room) { this->currentRoom = room; }

EnemySpawner& World::getEnemySpawner() { return enemySpawner; }
ItemSpawner& World::getItemSpawner() { return itemSpawner; }

Engine::Graphics::CameraController& World::getCamera() { return camera; }
const Engine::Graphics::CameraController& World::getCamera() const { return camera; }

void World::update(
    float deltaTime,
    const Vector2& playerPosition
)
{
    camera.refreshViewport();
    followDeadzone(playerPosition);
    currentRoom->update(deltaTime, playerPosition, exploreRadius);
}

void World::render(Engine::Graphics::Renderer& renderer)
{
    currentRoom->render(renderer, getFocus(), exploreRadius);
    renderEntities(renderer);
}

void World::renderEntities(Engine::Graphics::Renderer& renderer)
{
    const Vector2 center = getFocus();

    // Draw the room's items and enemies.
    currentRoom->renderItems(renderer, center, exploreRadius);
    currentRoom->renderEnemies(renderer, center, exploreRadius);
    currentRoom->renderFeatures(renderer, center, exploreRadius);
}

void World::collectTargets(std::vector<Zombie*>& targets)
{
    currentRoom->collectTargets(targets, getFocus(), exploreRadius);
}

void World::accept(GameVisitor& visitor)
{
    enemySpawner.accept(visitor);
    itemSpawner.accept(visitor);
    currentRoom->accept(visitor);
}

void World::followDeadzone(const Vector2& target)
{
    camera.setZoom(1.15f);

    const float zoom = camera.getCamera().zoom;
    const float halfWidth = GetScreenWidth() * 0.5f * World::Deadzone / zoom;
    const float halfHeight = GetScreenHeight() * 0.5f * World::Deadzone / zoom;

    Vector2 center = camera.getPosition();

    //  Adjust the horizontal camera position if the character move outside the horizontal deadzone
    if (target.x < center.x - halfWidth) {
        center.x = target.x + halfWidth;
    } else if (target.x > center.x + halfWidth) {
        center.x = target.x - halfWidth;
    }

    //  Adjust the vertical camera position if the character move outside the vertical deadzone
    if (target.y < center.y - halfHeight) {
        center.y = target.y + halfHeight;
    } else if (target.y > center.y + halfHeight) {
        center.y = target.y - halfHeight;
    } 

    //  Apply new position
    camera.setPosition(center);
}