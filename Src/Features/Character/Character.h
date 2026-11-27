#pragma once
#include <array>
#include <cstddef>
#include <string>
#include <vector>
#include "Engine/Core.h"
#include "Engine/Graphics.h"
#include "Engine/DataStructure/List.h"
#include "Avatar/Avatar.h"
#include "../World/Puzzle/Key.h"
#include "../Character/Weapon/Weapon.h"
#include "../Character/Weapon/Shield/Shield.h"

class GameVisitor;

class Character {
public:
    Character() = default;
    Character(const std::string& name, int level, UniquePtr<Avatar> avatar);

    std::string& getName();
    void setName(const std::string& name);

    int getLevel() const;
    void setLevel(int level);

    float getDamage() const;
    void setDamage(float damage);

    float getArmor() const;
    void setArmor(float armor);

    float getMovementSpeed() const;
    void setMovementSpeed(float speed);

    float getAttackSpeed() const;
    void setAttackSpeed(float speed);

    const AvatarVariant& getAvatarVariant();
    void setAvatarVariant(AvatarVariant avatarVariant);

    UniquePtr<Avatar>& getAvatar();
    const UniquePtr<Avatar>& getAvatar() const;
    void setAvatar(UniquePtr<Avatar> avatar);

    float getHp() const;
    void setHp(float hp);

    float getMaxHp() const;

    // Inventory access.
    using Inventory = Engine::DataStructure::List<
        Attachment,
        Engine::DataStructure::ListType::Singly
    >;

    Inventory& getInventory();
    const Inventory& getInventory() const;

    bool getIsUnlimitedAmmo();
    void setIsUnlimitedAmmo(bool isUnlimitedAmmo);

    void accept(GameVisitor& visitor);

    bool isDead() const;
    void takeDamage(float rawDamage);
    void heal(float amount);

    bool getIsWeaponReady() const;
    void setIsWeaponReady(bool isWeaponReady);

    void equip(UniquePtr<Weapon> weapon);
    void equip(UniquePtr<Shield> shield);

    Shield* getShield();
    const Shield* getShield() const;

    std::vector<Key>& getKeys();

    // Weapon access (used by the armory).
    size_t getWeaponCount() const;
    Weapon* getWeapon(size_t index);

    void selectWeapon(int index);
    void selectNextWeapon();
    void selectPreviousWeapon();

    const std::string& getCurrentWeaponName() const;
    AmmoInfo getCurrentAmmoInfo() const;

    float getMovementMultiplier() const;
    bool activateAbility();

    void update(float deltaTime);

    HandPose getHandPose(
        const Vector2& position,
        const Vector2& direction
    ) const;

    void renderWeaponEffects(
        Engine::Graphics::Renderer& renderer
    ) const;

    void renderHeldWeapon(
        Engine::Graphics::Renderer& renderer,
        const Vector2& origin,
        const Vector2& direction
    ) const;

private:
    std::string name;
    AvatarVariant avatarVariant;
    UniquePtr<Avatar> avatar;
    std::vector<UniquePtr<Weapon>> weapons;
    UniquePtr<Shield> shield;
    Inventory inventory;
    std::vector<Key> keys;
    int current = 0;
    int level = 1;
    bool isWeaponReady = false;
    bool isUnlimitedAmmo = false;
};
