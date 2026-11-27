#pragma once
class Game;
class World;
class Map;
class Entity;
class Player;
class Zombie;
class ZombieKing;
class Ally;
class Avatar;
class Assasin;
class Soldier;
class Tanker;

//  World
class Room;
class Entrance;
class Highway;

//  Weapons
class Weapon;
class Gun;
class Sword;
class HeavyGun;

//  Spawner
class EnemySpawner;
class ItemSpawner;

//  Items
class Key;
class Cage;

class GameVisitor {
protected:
    static constexpr int CoinPerKill = 5;

public:
    GameVisitor() = default;

	virtual void visit(Game& game);
	virtual void visit(World& world);
    virtual void visit(Map& map);
	virtual void visit(Player& player);
    virtual void visit(Zombie& zombie);
    virtual void visit(ZombieKing& zombie);
    virtual void visit(Ally& ally);
    
    virtual void visit(Avatar& avatar);
    virtual void visit(Soldier& soldier);
    virtual void visit(Assasin& assasin);
    virtual void visit(Tanker& tanker);

    virtual void visit(Room& room);
    virtual void visit(Entrance& entrance);
    virtual void visit(Highway& highway);

    virtual void visit(class Weapon& weapon);
    virtual void visit(class Gun& gun);
    virtual void visit(class Sword& sword);
    virtual void visit(class HeavyGun& heavyGun);

    virtual void visit(EnemySpawner& enemySpawner);
    virtual void visit(ItemSpawner& itemSpawner);

    virtual void visit(Key& key);
    virtual void visit(Cage& cage);
};