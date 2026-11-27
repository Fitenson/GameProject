#include <raylib.h>
#include <raymath.h>
#include <algorithm>
#include <cmath>
#include "AttackVisitor.h"
#include "../Player/Player.h"
#include "../World/Room/Room.h"
#include "../Character/Weapon/Gun/Gun.h"
#include "../Character/Weapon/Sword/Sword.h"
#include "../Character/Weapon/Gun/HeavyGun.h"
#include "../Character/Weapon/WeaponFactory.h"
#include "../Character/Avatar/Soldier.h"
#include "../Character/Avatar/Assasin.h"
#include "../Character/Avatar/Tanker.h"
#include "../Monster/ZombieKing.h"

AttackVisitor::AttackVisitor() : deltaTime(0.0f), player(nullptr) {}

float AttackVisitor::getDeltaTime() { return deltaTime; }
void AttackVisitor::setDeltaTime(float deltaTime) { this->deltaTime = deltaTime; }

Player* AttackVisitor::getPlayer() { return player; }
void AttackVisitor::setPlayer(Player* player) { this->player = player; }

void AttackVisitor::visit(Player& player)
{
    player.setInvulnerableTimer(std::max(0.0f, player.getInvulnerableTimer() - deltaTime));
}

void AttackVisitor::visit(Soldier& soldier)
{
    if (!player) return;

    constexpr float Overdrive = 1.5f;
    const bool active = soldier.isAbilityActive();

    // Ability just started: boost the stats once.
    if (active && !soldier.getAbilityApplied()) {
        float damage = soldier.getDamage() * Overdrive;
        float speed = soldier.getMovementSpeed() * Overdrive;

        //  Heal by 50, but don't exceed maxHp
        soldier.setHp(std::min(soldier.getHp() + 50, soldier.getMaxHp()));
        soldier.setDamage(damage);
        soldier.setMovementSpeed(speed);
        soldier.setAbilityApplied(true);
    }
    // Ability ended: undo exactly what was added.
    else if (!active && soldier.getAbilityApplied()) {
        float damage = soldier.getDamage() / Overdrive;
        float speed = soldier.getMovementSpeed() / Overdrive;
        soldier.setDamage(damage);
        soldier.setMovementSpeed(speed);
        soldier.setAbilityApplied(false);
    }
}

void AttackVisitor::visit(Tanker& tanker)
{
    if (!player) return;

    Character& character = player->getCharacter();
    const bool active = tanker.isAbilityActive();

    constexpr float Fortify = 1.3f;

    if (active && !tanker.getAbilityApplied()) {
        character.equip(makeUnique<Shield>(tanker.getMaxHp() * tanker.getShieldRatio()));
        float damage = tanker.getDamage() * Fortify;
        float speed = tanker.getMovementSpeed() * Fortify;

        //  Heal by 50, but don't exceed maxHp
        tanker.setHp(std::min(tanker.getHp() + 50, tanker.getMaxHp()));
        tanker.setDamage(damage);
        tanker.setMovementSpeed(speed);
        tanker.setAbilityApplied(true);
    }
    else if (!active && tanker.getAbilityApplied()) {
        character.equip(UniquePtr<Shield>{});
        tanker.setAbilityApplied(false);
    }
}

void AttackVisitor::visit(Assasin& assasin)
{
    if (!player) return;

    const bool active = assasin.isAbilityActive();

    if (!active) {
        assasin.setAbilityApplied(false);
        return;
    }
    if (assasin.getAbilityApplied() || !assasin.summonsClone()) return;
    assasin.setAbilityApplied(true);   // once per activation

    constexpr float CloneRatio = 0.7f;

    Character cloneCharacter("Shadow Clone", 1, makeUnique<Assasin>());
    Avatar* cloneAvatar = cloneCharacter.getAvatar().get();

    float maxHp = assasin.getMaxHp() * CloneRatio;
    float damage = assasin.getDamage() * CloneRatio;
    float armor = assasin.getArmor() * CloneRatio;
    float speed = assasin.getMovementSpeed() * CloneRatio;
    float attackSpeed = assasin.getAttackSpeed() * CloneRatio;

    cloneAvatar->setMaxHp(maxHp);
    cloneAvatar->setHp(maxHp);
    cloneAvatar->setDamage(damage);
    cloneAvatar->setArmor(armor);
    cloneAvatar->setMovementSpeed(speed);
    cloneAvatar->setAttackSpeed(attackSpeed);

    UniquePtr<Weapon> cloneWeapon = WeaponFactory::create(WeaponType::Sword);
    if (Weapon* ownerWeapon = player->getCharacter().getWeapon(0)) {
        cloneWeapon->setLevel(ownerWeapon->getLevel());
    }
    cloneCharacter.equip(std::move(cloneWeapon));

    UniquePtr<Ally> clone = makeUnique<Ally>(
        std::move(cloneCharacter),
        Vector2{ player->getPosition().x - 24.0f, player->getPosition().y }
    );
    clone->setIsClone(true);
    clone->setLifetimeLeft(assasin.getAbilityDuration());

    player->getAllies().push_back(std::move(clone));
}

void AttackVisitor::visit(Gun& gun)
{
    if (!player) return;

    Room* room = player->getCurrentRoom();
    if (!room) return;

    const Avatar* avatar = isAllyAttack ? nullptr : player->getCharacter().getAvatar().get();
    const bool unlimitedAmmo = !isAllyAttack && (player->getCharacter().getIsUnlimitedAmmo() || (avatar && avatar->hasUnlimitedAmmo()));
    const float fireRate = avatar ? avatar->getFireRateMultiplier() : 1.0f;

    // The attacker is either the player or the ally currently being visited.
    const Vector2 origin = isAllyAttack ? attackOrigin : player->getPosition();
    const Vector2 direction = isAllyAttack ? attackDirection : player->getAimDirection();
    const bool trigger = isAllyAttack ? attackTrigger : IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const bool reloadPressed = !isAllyAttack && IsKeyPressed(KEY_R);
    const float baseDamage = isAllyAttack ? attackBaseDamage : player->getCharacter().getDamage();

    std::vector<UniquePtr<Zombie>>& enemies = room->getEnemies();
    auto& bullets = gun.getFlyingBullets();

    // Count down the delay between shots and the "still firing" time.
    gun.setCooldownLeft(std::max(0.0f, gun.getCooldownLeft() - deltaTime));
    gun.setFiringTimer(std::max(0.0f, gun.getFiringTimer() - deltaTime));

    // Fire when the trigger is pulled AND the cooldown is over.
    Bullet* bullet = nullptr;
    if (trigger && gun.getCooldownLeft() <= 0.0f && gun.takeBullet(bullet, unlimitedAmmo)) {
        gun.setCooldownLeft(gun.getCooldown() / fireRate);
        gun.setFiringTimer(0.2f);
        gun.setFlashTimer(0.05f);
        gun.setRecoil(gun.getStats().recoil);

        const float muzzle = gun.getTipOffset() - gun.getRecoil();
        const Vector2 tip{
            origin.x + direction.x * muzzle,
            origin.y + direction.y * muzzle
        };

        const float damage = baseDamage * gun.getDamageMultiplier() * (1.0f + 0.2f * static_cast<float>(gun.getLevel() - 1));

        bullet->fire(tip, direction, gun.getStats().bulletSpeed, damage, gun.getStats().bulletRange);
        bullets.push_back(bullet);
    }

    // Update reload state.
    if (Magazine* magazine = gun.getMagazine()) {
        if (gun.getIsReloading()) {
            gun.setReloadLeft(gun.getReloadLeft() - deltaTime);

            if (gun.getReloadLeft() <= 0.0f) {
                gun.finishReload();
            }
        }
        else if (reloadPressed && !magazine->isFull() && !unlimitedAmmo) {
            gun.startReload();
        }
    }

    // Update weapon effects.
    gun.setFlashTimer(std::max(0.0f, gun.getFlashTimer() - deltaTime));
    gun.setRecoil(std::max(0.0f, gun.getRecoil() - 80.0f * deltaTime));

    // Update bullets and detect collisions.
    for (Bullet* flying : bullets) {
        flying->update(deltaTime);

        if (!flying->isAlive()) {
            continue;
        }

        const Vector2 position = flying->getPosition();

        for (UniquePtr<Zombie>& target : enemies) {
            if (!target || target->isDead())
                continue;

            const Vector2 targetPosition = target->getHitPosition();
            const float reach = target->getHitRadius() + Bullet::radius;

            const float dx = targetPosition.x - position.x;
            const float dy = targetPosition.y - position.y;

            if (dx * dx + dy * dy <= reach * reach) {
                target->takeDamage(flying->getDamage());
                flying->kill();
                break;
            }
        }
    }

    // Remove dead bullets after iteration.
    std::erase_if(bullets, [&gun](Bullet* firedBullet) {
        if (firedBullet->isAlive())
            return false;

        gun.recycle(firedBullet);
        return true;
        });
}

void AttackVisitor::visit(Sword& sword)
{
    if (!player) return;

    Room* room = player->getCurrentRoom();
    if (!room) return;

    const Vector2 origin = isAllyAttack ? attackOrigin : player->getPosition();
    const Vector2 direction = Vector2Normalize(isAllyAttack ? attackDirection : player->getAimDirection());
    const bool trigger = isAllyAttack ? attackTrigger : IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const float baseDamage = isAllyAttack ? attackBaseDamage : player->getCharacter().getDamage();

    const float damage = baseDamage * sword.getDamageMultiplier() * (1.0f + 0.2f * static_cast<float>(sword.getLevel() - 1));

    const float duration = sword.getStats().swingDuration;
    const float bladeStart = Sword::HolderGap;
    const float bladeEnd = sword.getBladeEnd();

    constexpr float bladeWidth = 3.0f;
    constexpr float swingSpeed = 0.7f;

    for (Hand& hand : sword.getHands())
    {
        hand.swingTime = std::max(0.0f, hand.swingTime - deltaTime * swingSpeed);
        hand.origin = Sword::playerHand(
            origin,
            direction,
            hand.side
        );

        if (hand.swingTime <= 0.0f)
            continue;

        const float progress = 1.0f - hand.swingTime / duration;

        // Only the active slash phase causes damage.
        if (progress >= 0.7f)
            continue;

        const float angle = sword.swingAngle(hand);

        const Vector2 bladeDirection{
            std::cos(angle),
            std::sin(angle)
        };

        const Vector2 bladeBase{
            hand.origin.x + bladeDirection.x * bladeStart,
            hand.origin.y + bladeDirection.y * bladeStart
        };

        const Vector2 bladeTip{
            hand.origin.x + bladeDirection.x * bladeEnd,
            hand.origin.y + bladeDirection.y * bladeEnd
        };

        const Vector2 blade{
            bladeTip.x - bladeBase.x,
            bladeTip.y - bladeBase.y
        };

        const float bladeLengthSquared = blade.x * blade.x + blade.y * blade.y;

        if (bladeLengthSquared <= 0.0f) {
            continue;
        }

        for (UniquePtr<Zombie>& target : room->getEnemies())
        {
            if (!target || target->isDead())
                continue;

            if (std::find(
                hand.hit.begin(),
                hand.hit.end(),
                target.get()
            ) != hand.hit.end())
                continue;

            const Vector2 targetPosition = target->getHitPosition();

            const Vector2 offset{
                targetPosition.x - bladeBase.x,
                targetPosition.y - bladeBase.y
            };

            // Project the enemy onto the blade segment.
            float t =
                (offset.x * blade.x + offset.y * blade.y) /
                bladeLengthSquared;

            t = std::clamp(t, 0.0f, 1.0f);

            const Vector2 closestPoint{
                bladeBase.x + blade.x * t,
                bladeBase.y + blade.y * t
            };

            const float dx = targetPosition.x - closestPoint.x;
            const float dy = targetPosition.y - closestPoint.y;

            const float reach = target->getHitRadius() + bladeWidth;

            if (dx * dx + dy * dy <= reach * reach)
            {
                target->takeDamage(damage);
                hand.hit.push_back(target.get());
            }
        }
    }

    Hand& next = sword.getHands()[sword.getNextHand()];

    if (trigger && next.swingTime <= 0.0f)
    {
        sword.setNextHand(
            (sword.getNextHand() + 1) % sword.getHands().size()
        );

        next.centerAngle = std::atan2(direction.y, direction.x);
        next.swingTime = duration;
        next.hit.clear();
    }
}

void AttackVisitor::visit(HeavyGun& heavyGun)
{
    if (!player) return;

    Room* room = player->getCurrentRoom();
    if (!room) return;

    const Avatar* avatar = isAllyAttack ? nullptr : player->getCharacter().getAvatar().get();
    const bool unlimitedAmmo = !isAllyAttack && (player->getCharacter().getIsUnlimitedAmmo() || (avatar && avatar->hasUnlimitedAmmo()));
    const float fireRate = avatar ? avatar->getFireRateMultiplier() : 1.0f;
    const Vector2 origin = isAllyAttack ? attackOrigin : player->getPosition();
    const Vector2 direction = isAllyAttack ? attackDirection : player->getAimDirection();
    const bool trigger = isAllyAttack ? attackTrigger : IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const bool reloadPressed = !isAllyAttack && IsKeyPressed(KEY_R);
    const float baseDamage = isAllyAttack ? attackBaseDamage : player->getCharacter().getDamage();

    std::vector<UniquePtr<Zombie>>& enemies = room->getEnemies();
    auto& bullets = heavyGun.getFlyingBullets();

    // Count down the delay between shots and the "still firing" time.
    heavyGun.setCooldownLeft(std::max(0.0f, heavyGun.getCooldownLeft() - deltaTime));
    heavyGun.setFiringTimer(std::max(0.0f, heavyGun.getFiringTimer() - deltaTime));

    // Fire when the trigger is pulled AND the cooldown is over.
    Bullet* bullet = nullptr;
    if (trigger && heavyGun.getCooldownLeft() <= 0.0f && heavyGun.takeBullet(bullet, unlimitedAmmo)) {
        heavyGun.setCooldownLeft(heavyGun.getCooldown() / fireRate);
        heavyGun.setFiringTimer(0.2f);
        heavyGun.setFlashTimer(0.05f);
        heavyGun.setRecoil(heavyGun.getStats().recoil);

        const float muzzle = heavyGun.getTipOffset() - heavyGun.getRecoil();
        const Vector2 tip{
            origin.x + direction.x * muzzle,
            origin.y + direction.y * muzzle
        };

        const float damage = baseDamage * heavyGun.getDamageMultiplier() * (1.0f + 0.2f * static_cast<float>(heavyGun.getLevel() - 1));

        bullet->fire(tip, direction, heavyGun.getStats().bulletSpeed, damage, heavyGun.getStats().bulletRange);
        bullets.push_back(bullet);
    }

    // Update reload state.
    if (Magazine* magazine = heavyGun.getMagazine()) {
        if (heavyGun.getIsReloading()) {
            heavyGun.setReloadLeft(heavyGun.getReloadLeft() - deltaTime);

            if (heavyGun.getReloadLeft() <= 0.0f) {
                heavyGun.finishReload();
            }
        }
        else if (reloadPressed && !magazine->isFull() && !unlimitedAmmo) {
            heavyGun.startReload();
        }
    }

    // Update weapon effects.
    heavyGun.setFlashTimer(std::max(0.0f, heavyGun.getFlashTimer() - deltaTime));
    heavyGun.setRecoil(std::max(0.0f, heavyGun.getRecoil() - 80.0f * deltaTime));

    // Update bullets and detect collisions.
    for (Bullet* flying : bullets) {
        flying->update(deltaTime);

        if (!flying->isAlive()) {
            continue;
        }

        const Vector2 position = flying->getPosition();

        for (UniquePtr<Zombie>& target : enemies) {
            if (!target || target->isDead())
                continue;

            const Vector2 targetPosition = target->getHitPosition();
            const float reach = target->getHitRadius() + Bullet::radius;

            const float dx = targetPosition.x - position.x;
            const float dy = targetPosition.y - position.y;

            if (dx * dx + dy * dy <= reach * reach) {
                target->takeDamage(flying->getDamage());
                flying->kill();
                break;
            }
        }
    }

    // Remove dead bullets after iteration.
    std::erase_if(bullets, [&heavyGun](Bullet* b) {
        if (b->isAlive())
            return false;

        heavyGun.recycle(b);
        return true;
        });
}

void AttackVisitor::visit(Zombie& zombie)
{
    if (!player) return;

    // Count down the delay between attacks.
    zombie.setAttackCooldownLeft(std::max(0.0f, zombie.getAttackCooldownLeft() - deltaTime));

    // Dead or stunned zombies can't attack, and a stun cancels a wind-up.
    if (zombie.isDead() || zombie.isStunned()) {
        zombie.setIsAttacking(false);
        return;
    }

    // Pick the nearest target
    const Vector2 zombiePosition = zombie.getPosition();
    const Vector2 hit = zombie.getHitPosition();

    Ally* targetAlly = nullptr;
    Vector2 targetPosition{};
    float targetRadius = 0.0f;
    float best = 1e18f;
    bool found = false;

    if (!player->isDead()) {
        const Vector2 p = player->getHitPosition();
        const float dx = p.x - hit.x;
        const float dy = p.y - hit.y;
        best = dx * dx + dy * dy;
        targetPosition = p;
        targetRadius = player->getHitRadius();
        found = true;
    }

    for (UniquePtr<Ally>& ally : player->getAllies()) {
        if (!ally || ally->isDead()) continue;

        const Vector2 p = ally->getHitPosition();
        const float dx = p.x - hit.x;
        const float dy = p.y - hit.y;
        const float d = dx * dx + dy * dy;

        if (d < best) {
            best = d;
            targetAlly = ally.get();
            targetPosition = p;
            targetRadius = ally->getHitRadius();
            found = true;
        }
    }

    // Nobody left to attack.
    if (!found) {
        zombie.setIsAttacking(false);
        return;
    }

    const float dx = targetPosition.x - zombiePosition.x;
    const float dy = targetPosition.y - zombiePosition.y;
    const float distance = std::sqrt(dx * dx + dy * dy);
    const float reach = zombie.getRadius() + targetRadius + zombie.getAttackReach();

    // Wind-up: the hit lands when it finishes.
    if (zombie.getIsAttacking()) {
        zombie.setWindupLeft(zombie.getWindupLeft() - deltaTime);

        if (zombie.getWindupLeft() <= 0.0f) {
            zombie.setIsAttacking(false);
            zombie.setAttackCooldownLeft(zombie.getAttackCooldown());

            // The zombie moved out of reach.
            if (distance > reach) return;

            // Ally hit
            if (targetAlly != nullptr) {
                targetAlly->takeDamage(zombie.getDamage());
                return;
            }

            // Player hit
            if (player->getInvulnerableTimer() <= 0.0f) {
                Character& character = player->getCharacter();

                if (character.isDead()) return;

                float rawDamage = zombie.getDamage();
                Shield* shield = character.getShield();

                if (shield != nullptr) {
                    rawDamage = shield->absorb(rawDamage);
                }

                if (rawDamage <= 0.0f) {
                    return;
                }

                const float mitigated = rawDamage * 100.0f / (100.0f + character.getArmor());
                character.setHp(std::max(0.0f, character.getHp() - mitigated));

                player->setInvulnerableTimer(0.6f);
            }
        }
        return;
    }

    // Start a wind-up when the target is in reach and the cooldown is over.
    if (zombie.getAttackCooldownLeft() <= 0.0f && distance <= reach) {
        zombie.setIsAttacking(true);
        zombie.setWindupLeft(zombie.getAttackWindup());
    }
}

void AttackVisitor::visit(Ally& ally)
{
    if (!player || ally.isDead()) return;

    Room* room = player->getCurrentRoom();
    if (!room) return;

    Character& character = ally.getCharacter();
    const Vector2 position = ally.getPosition();

    ally.setInvulnerableTimer(std::max(0.0f, ally.getInvulnerableTimer() - deltaTime));
    character.update(deltaTime);

    if (ally.getIsClone()) {
        ally.setLifetimeLeft(ally.getLifetimeLeft() - deltaTime);
    }

    if (!character.getIsWeaponReady()) return;

    // Automatically find the nearest living zombie in range.
    const Zombie* nearest = nullptr;
    float best = Ally::FireRange * Ally::FireRange;

    for (const UniquePtr<Zombie>& enemy : room->getEnemies()) {
        if (!enemy || enemy->isDead()) continue;

        const Vector2 p = enemy->getHitPosition();
        const float dx = p.x - position.x;
        const float dy = p.y - position.y;
        const float d = dx * dx + dy * dy;

        if (d < best) { best = d; nearest = enemy.get(); }
    }

    bool hasTarget = false;
    Vector2 direction = ally.getAimDirection();

    if (nearest) {
        const Vector2 p = nearest->getHitPosition();
        const float dx = p.x - position.x;
        const float dy = p.y - position.y;
        const float length = std::sqrt(dx * dx + dy * dy);

        if (length > 1.0f) {
            direction = Vector2{ dx / length, dy / length };
            ally.setAimDirection(direction);
            hasTarget = true;
        }
    }

    isAllyAttack = true;
    attackOrigin = position;
    attackDirection = direction;
    attackBaseDamage = character.getDamage();
    attackTrigger = hasTarget;

    character.accept(*this);

    isAllyAttack = false;
}

void AttackVisitor::visit(ZombieKing& zombieKing)
{
    visit(static_cast<Zombie&>(zombieKing));
}