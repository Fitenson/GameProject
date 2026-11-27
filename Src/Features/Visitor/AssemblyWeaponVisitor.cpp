#include "AssemblyWeaponVisitor.h"
#include "../Player/Player.h"
#include "../Character/Weapon/Weapon.h"
#include "../Character/Weapon/Gun/Attachment/Magazine.h"
#include "../Character/Weapon/Gun/Attachment/Receiver.h"
#include "../Character/Weapon/Gun/Attachment/Scope.h"
#include "../Character/Weapon/Gun/Attachment/Barrel.h"
#include "../Character/Weapon/Gun/Attachment/Compensator.h"
#include "../Character/Weapon/Gun/Attachment/Suppressor.h"

#include "../Character/Weapon/Sword/Sword.h"
#include "../Character/Weapon/Sword/Attachment/Crescent.h"
#include "../Character/Weapon/Sword/Attachment/Fuller.h"
#include "../Character/Weapon/Sword/Attachment/Blade.h"
#include "../Character/Weapon/Sword/Attachment/Grip.h"
#include "../Character/Weapon/Sword/Attachment/Guard.h"
#include "../Character/Weapon/Sword/Attachment/Pommel.h"
#include "../Character/Weapon/Sword/Attachment/Serrations.h"

#include "../Character/Weapon/Gun/HeavyGun.h"
#include "../Character/Weapon/Gun/Attachment/HeavyBarrel.h"
#include "../Character/Weapon/Gun/Attachment/HeavyReceiver.h"
#include "../Character/Weapon/Gun/Attachment/HeavyBipod.h"
#include "../Character/Weapon/Gun/Attachment/HeavySpeedLoader.h"
#include "../Character/Weapon/Gun/Attachment/HeavyMuzzleBrake.h"

void AssemblyWeaponVisitor::setPlayer(Player* player) { this->player = player; }

void AssemblyWeaponVisitor::visit(Weapon& weapon) {}

void AssemblyWeaponVisitor::visit(Gun& gun)
{
    Character* character = allyCharacter ? allyCharacter : (player ? &player->getCharacter() : nullptr);
    if (!character || character->getIsWeaponReady()) return;

    const bool hasScope = gun.getParts().searchIf(
        [](GunPart* part) { return part != nullptr && part->getName() == "Scope"; }
    ) != nullptr;

    gun.setMovementMultiplier(0.75f);

    const bool hasCompensator = gun.getParts().searchIf(
        [](GunPart* part) { return part != nullptr && part->getName() == "Compensator"; }
    ) != nullptr;

    const bool hasSuppressor = gun.getParts().searchIf(
        [](GunPart* part) { return part != nullptr && part->getName() == "Suppressor"; }
    ) != nullptr;

    gun.getParts().clear();

    gun.addPart(new Magazine("Magazine"));
    gun.addPart(new Receiver("Receiver"));
    if (hasScope) gun.addPart(new Scope("Scope"));
    gun.addPart(new Barrel("Barrel"));
    if (hasCompensator) gun.addPart(new Compensator("Compensator"));
    if (hasSuppressor) gun.addPart(new Suppressor("Suppressor"));

    character->setIsWeaponReady(true);
}

void AssemblyWeaponVisitor::visit(Sword& sword)
{
    Character* character = allyCharacter ? allyCharacter : (player ? &player->getCharacter() : nullptr);
    if (!character || character->getIsWeaponReady()) return;

    const bool hasSerrations = sword.getParts().searchIf(
        [](SwordPart* part) { return part != nullptr && part->getName() == "Serrations"; }
    ) != nullptr;
    const bool hasFuller = sword.getParts().searchIf(
        [](SwordPart* part) { return part != nullptr && part->getName() == "Fuller"; }
    ) != nullptr;
    const bool hasCrescent = sword.getParts().searchIf(
        [](SwordPart* part) { return part != nullptr && part->getName() == "Crescent"; }
    ) != nullptr;

    sword.getParts().clear();

    sword.addPart(new Pommel("Pommel"));
    sword.addPart(new Grip("Grip"));
    sword.addPart(new Guard("Guard"));
    sword.addPart(new Blade("Blade", 52.0f, 1.0f));
    if (hasSerrations) sword.addPart(new Serrations("Serrations"));
    if (hasFuller) sword.addPart(new Fuller("Fuller"));
    if (hasCrescent) sword.addPart(new Crescent("Crescent"));

    character->setIsWeaponReady(true);
}

void AssemblyWeaponVisitor::visit(HeavyGun& heavyGun)
{
    Character* character = allyCharacter ? allyCharacter : (player ? &player->getCharacter() : nullptr);
    if (!character || character->getIsWeaponReady()) return;

    const auto has = [&](const char* name) {
        return heavyGun.getParts().searchIf(
            [name](GunPart* part) { return part != nullptr && part->getName() == name; }
        ) != nullptr;
        };

    const bool hasBipod = has("HeavyBipod");
    const bool hasLoader = has("HeavySpeedLoader");
    const bool hasBrake = has("HeavyMuzzleBrake");

    heavyGun.getParts().clear();
    heavyGun.setMovementMultiplier(0.5f);

    heavyGun.addPart(new Magazine("Magazine"));
    heavyGun.addPart(new HeavyReceiver());
    if (hasBipod) heavyGun.addPart(new HeavyBipod());
    if (hasLoader) heavyGun.addPart(new HeavySpeedLoader());
    heavyGun.addPart(new HeavyBarrel());
    if (hasBrake) heavyGun.addPart(new HeavyMuzzleBrake());

    character->setIsWeaponReady(true);
}

void AssemblyWeaponVisitor::visit(Ally& ally) {
    allyCharacter = &ally.getCharacter();
    ally.getCharacter().accept(*this);
    allyCharacter = nullptr;
}