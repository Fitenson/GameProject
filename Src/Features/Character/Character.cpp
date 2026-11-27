#include "Character.h"
#include "../Game/Visitor/GameVisitor.h"
#include <algorithm>
#include <utility>

Character::Character(
    const std::string& name,
    int level,
    UniquePtr<Avatar> avatar
) :
    name(name),
    level(level),
    avatar(std::move(avatar)) {}

std::string& Character::getName() { return name; }
void Character::setName(const std::string& name) { this->name = name; }

int Character::getLevel() const { return level; }
void Character::setLevel(int level) { this->level = level; }

UniquePtr<Avatar>& Character::getAvatar() { return avatar; }
const UniquePtr<Avatar>& Character::getAvatar() const { return avatar; }
void Character::setAvatar(UniquePtr<Avatar> avatar) {
    this->avatar = std::move(avatar);
}

float Character::getDamage() const { return avatar->getDamage(); }
void Character::setDamage(float damage) { avatar->setDamage(damage); }

float Character::getArmor() const { return avatar->getArmor(); }
void Character::setArmor(float armor) { avatar->setArmor(armor); }

float Character::getMovementSpeed() const { return avatar->getMovementSpeed(); }
void Character::setMovementSpeed(float speed) {
    avatar->setMovementSpeed(speed);
}

float Character::getAttackSpeed() const { return avatar->getAttackSpeed(); }
void Character::setAttackSpeed(float speed) {
    avatar->setAttackSpeed(speed);
}

bool Character::getIsUnlimitedAmmo() { return isUnlimitedAmmo; }
void Character::setIsUnlimitedAmmo(bool isUnlimitedAmmo) { this->isUnlimitedAmmo = isUnlimitedAmmo; }

float Character::getHp() const { return avatar->getHp(); }
void Character::setHp(float hp) { this->avatar->setHp(hp); }

float Character::getMaxHp() const { return avatar->getMaxHp(); }

Character::Inventory& Character::getInventory() {
    return inventory;
}

const Character::Inventory& Character::getInventory() const {
    return inventory;
}

std::vector<Key>& Character::getKeys() { return keys; }

bool Character::isDead() const {
    return avatar->getHp() <= 0.0f;
}

void Character::takeDamage(float rawDamage)
{
    if (isDead()) return;

    if (shield) rawDamage = shield->absorb(rawDamage);
    if (rawDamage <= 0.0f) return;

    const float mitigated = rawDamage * 100.0f / (100.0f + avatar->getArmor());

    avatar->setHp(std::max(0.0f, avatar->getHp() - mitigated));
}

void Character::heal(float amount)
{
    if (isDead()) return;
    avatar->setHp(std::min(avatar->getMaxHp(), avatar->getHp() + amount));
}

bool Character::getIsWeaponReady() const { return isWeaponReady; }
void Character::setIsWeaponReady(bool isWeaponReady) { this->isWeaponReady = isWeaponReady; }

void Character::equip(UniquePtr<Weapon> weapon)
{
    if (weapon) weapons.push_back(std::move(weapon));
}

size_t Character::getWeaponCount() const {
    return weapons.size();
}

Weapon* Character::getWeapon(size_t index)
{
    return index < weapons.size()
        ? weapons[index].get()
        : nullptr;
}

void Character::selectWeapon(int index)
{
    if (index >= 0 && index < static_cast<int>(weapons.size())) {
        current = index;
    }
}

void Character::selectNextWeapon()
{
    if (!weapons.empty()) {
        current = (current + 1) % static_cast<int>(weapons.size());
    }
}

void Character::selectPreviousWeapon()
{
    if (!weapons.empty()) {
        const int count = static_cast<int>(weapons.size());
        current = (current + count - 1) % count;
    }
}

const std::string& Character::getCurrentWeaponName() const
{
    static const std::string none = "None";

    return weapons.empty()
        ? none
        : weapons[static_cast<size_t>(current)]->getName();
}

void Character::accept(GameVisitor& visitor)
{
    if (weapons.empty() || !weapons[0]) {
        return;
    }

    weapons[0]->accept(visitor);
}

AmmoInfo Character::getCurrentAmmoInfo() const
{
    return weapons.empty()
        ? AmmoInfo{}
    : weapons[static_cast<size_t>(current)]->getAmmoInfo();
}

void Character::renderWeaponEffects(
    Engine::Graphics::Renderer& renderer
) const
{
    for (const UniquePtr<Weapon>& weapon : weapons) {
        weapon->renderEffects(renderer);
    }
}

void Character::renderHeldWeapon(
    Engine::Graphics::Renderer& renderer,
    const Vector2& playerPosition,
    const Vector2& direction
) const
{
    if (!weapons.empty()) {
        weapons[static_cast<size_t>(current)]->renderHeld(
            renderer,
            playerPosition,
            direction
        );
    }
}

void Character::update(float deltaTime)
{
    if (shield) shield->update(deltaTime);
    avatar->updateAbility(deltaTime);
}

void Character::equip(UniquePtr<Shield> newShield)
{
    shield = std::move(newShield);
}

Shield* Character::getShield() { return shield.get(); }

const Shield* Character::getShield() const {
    return shield.get();
}

HandPose Character::getHandPose(
    const Vector2& position,
    const Vector2& direction
) const
{
    return weapons.empty()
        ? HandPose{}
        : weapons[static_cast<size_t>(current)]->getHandPose(
            position,
            direction
        );
}

float Character::getMovementMultiplier() const
{
    const float weapon = weapons.empty()
        ? 1.0f
        : weapons[static_cast<size_t>(current)]->getMovementMultiplier();

    return weapon * avatar->getSpeedMultiplier();
}

bool Character::activateAbility()
{
    return avatar->activateAbility();
}

const AvatarVariant& Character::getAvatarVariant() {
    return avatarVariant;
}

void Character::setAvatarVariant(AvatarVariant avatarVariant) {
    this->avatarVariant = avatarVariant;
}
