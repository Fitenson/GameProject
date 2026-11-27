#include <algorithm>
#include <utility>
#include "Gun.h"
#include "./Attachment/Receiver.h"
#include "./Attachment/Scope.h"
#include "./Attachment/Compensator.h"
#include "./Attachment/Suppressor.h"
#include "./Attachment/Barrel.h"
#include "../../../Game/Visitor/GameVisitor.h"

namespace
{
    Bullet* makeBullet()
    {
        return new Bullet(
            Vector2{ 0.0f, 0.0f },
            Vector2{ 1.0f, 0.0f },
            0.0f,
            0.0f,
            0.0f
        );
    }
}

Gun::Gun() : Weapon("Gun", 0.15f, 1.0f, true) {}

void Gun::accept(GameVisitor& visitor) {
    visitor.visit(*this);
}

// Subclasses such as HeavyGun pass modular = false and build their own parts.
Gun::Gun(
    const std::string& name,
    float cooldown,
    float damageMultiplier
): Weapon(name, cooldown, damageMultiplier, true) {}

Gun::~Gun()
{
    parts.clear();

    for (Bullet* bullet : flyingBullets) {
        delete bullet;
    }
}

bool Gun::isMuzzleDevice(GunAttachment attachment) {
    return attachment == GunAttachment::Compensator || attachment == GunAttachment::Suppressor;
}

Gun::SinglyLinkedList& Gun::getParts() { return parts; }

int Gun::getAttachmentCost(GunAttachment attachment) const
{
    switch (attachment) {
    case GunAttachment::Scope:       return 40;
    case GunAttachment::Compensator: return 60;
    case GunAttachment::Suppressor:  return 80;
    default:                         return 0;
    }
}

Gun::ListIterator Gun::begin() const
{
    return parts.getIterator();
}

Gun::ListIterator Gun::end() const
{
    return parts.getIterator().end();
}

Magazine* Gun::getMagazine() const
{
    ListIterator iterator = begin();

    if (iterator == end()) {
        return nullptr;
    }

    return dynamic_cast<Magazine*>(iterator.getCurrent()->getValue());
}

float Gun::getFlashTimer() const { return flashTimer; }
void Gun::setFlashTimer(float flashTimer) { this->flashTimer = flashTimer; }

float Gun::getRecoil() const { return recoil; }
void Gun::setRecoil(float recoil) { this->recoil = recoil; }

bool Gun::getIsReloading() const { return isReloading; }
void Gun::setIsReloading(bool isReloading) { this->isReloading = isReloading; }

float Gun::getReloadTime() const { return reloadTime; }
void Gun::setReloadTime(float reloadTime) { this->reloadTime = reloadTime; }

float Gun::getReloadLeft() const { return reloadLeft; }
void Gun::setReloadLeft(float reloadLeft) { this->reloadLeft = reloadLeft; }

float Gun::getTipOffset() { return tipOffset; }
void Gun::setTipOffset(float tipOffset) { this->tipOffset = tipOffset; }

bool Gun::setAttachment(GunAttachment attachment, bool value)
{
    switch (attachment) {
    case GunAttachment::Scope:
        return false;

    case GunAttachment::Compensator:
        return false;

    case GunAttachment::Suppressor:
        return false;

    default:
        return false;
    }
}

void Gun::addPart(GunPart* part)
{
    if (part == nullptr) {
        return;
    }

    if (!parts.pushBack(part)) {
        return;
    }

    rebuild();
}

void Gun::rebuild()
{
    stats = GunStats{};
    tipOffset = HolderGap;

    Gun::ListIterator iterator = begin();

    while (iterator != end()) {
        GunPart* part = iterator.getCurrent()->getValue();

        if (part != nullptr) {
            part->modify(stats);
            tipOffset += part->length();
        }

        ++iterator;
    }

    isReloading = false;
    reloadLeft = 0.0f;
    reloadTime = BaseReloadTime / std::max(0.1f, stats.reloadSpeed);

    reserve.clear();

    if (Magazine* magazine = getMagazine()) {
        reserve.setMax(magazine->getCapacity());

        while (!reserve.isFull()) {
            reserve.enqueue(makeBullet());
        }
    }
    else {
        reserve.setMax(0);
    }
}

bool Gun::takeBullet(Bullet*& out, bool unlimited)
{
    Magazine* magazine = getMagazine();

    if (magazine == nullptr || unlimited) {
        if (unlimited) {
            isReloading = false;  // Overdrive cancels reload animation
        }
        out = makeBullet();
        return true;
    }

    if (isReloading) {
        return false;
    }

    out = magazine->fire();

    if (out == nullptr) {
        startReload();
        return false;
    }

    if (magazine->isEmpty()) {
        startReload();
    }

    return true;
}

void Gun::recycle(Bullet* bullet)
{
    if (bullet == nullptr) {
        return;
    }

    if (reserve.enqueue(bullet)) {
        return;
    }

    delete bullet;
}

void Gun::startReload()
{
    isReloading = true;
    reloadLeft = reloadTime;
}

void Gun::finishReload()
{
    if (Magazine* magazine = getMagazine()) {
        magazine->swapQueue(reserve);
        magazine->refill();
    }

    isReloading = false;
    reloadLeft = 0.0f;
}

GunStats& Gun::getStats() { return stats; }
std::vector<Bullet*>& Gun::getFlyingBullets() { return flyingBullets; }

AmmoInfo Gun::getAmmoInfo() const
{
    const Magazine* magazine = getMagazine();

    if (magazine == nullptr) {
        return AmmoInfo{};
    }

    const float progress = isReloading
        ? std::clamp(1.0f - reloadLeft / reloadTime, 0.0f, 1.0f)
        : 0.0f;

    return AmmoInfo{
        true,
        magazine->getLoaded(),
        magazine->getCapacity(),
        reserve.size(),
        isReloading,
        progress
    };
}

HandPose Gun::getHandPose(const Vector2& origin, const Vector2& direction) const
{
    const GunMount mount{ origin, direction, HolderGap, recoil };   // pointAt() subtracts the recoil

    HandPose pose;
    pose.hasRight = pose.hasLeft = true;
    pose.right = mount.pointAt(HolderGap + 5.0f, 1.0f);    // trigger hand
    pose.left = mount.pointAt(HolderGap + 12.0f, -1.0f);   // support hand

    if (isReloading) {
        // The support hand swings to the magazine and back over the reload time.
        const float t = std::clamp(1.0f - reloadLeft / reloadTime, 0.0f, 1.0f);
        const float reach = std::sin(t * 3.14159265f);
        const Vector2 magazine = mount.pointAt(HolderGap + 3.0f, -8.0f);
        pose.left.x += (magazine.x - pose.left.x) * reach;
        pose.left.y += (magazine.y - pose.left.y) * reach;
    }
    return pose;
}

void Gun::renderHeld(
    Engine::Graphics::Renderer& renderer,
    const Vector2& playerPosition,
    const Vector2& direction
) const
{
    float offset = HolderGap;

    Gun::ListIterator iterator = begin();

    while (iterator != end()) {
        GunPart* part = iterator.getCurrent()->getValue();

        if (part != nullptr) {
            part->render(
                renderer,
                GunMount{ playerPosition, direction, offset, recoil }
            );

            offset += part->length();
        }

        ++iterator;
    }

    if (flashTimer > 0.0f && stats.flashScale > 0.0f) {
        const GunMount tipMount{
            playerPosition,
            direction,
            tipOffset,
            recoil
        };

        const Vector2 flash = tipMount.pointAt(tipOffset + 4.0f);

        renderer.drawCircle(
            flash,
            9.0f * stats.flashScale,
            Color{ 255, 170, 40, 255 }
        );

        renderer.drawCircle(
            flash,
            5.0f * stats.flashScale,
            Color{ 255, 245, 180, 255 }
        );
    }

    if (isReloading) {
        const float progress = std::clamp(
            1.0f - reloadLeft / reloadTime,
            0.0f,
            1.0f
        );

        const Rectangle back{
            playerPosition.x - 14.0f,
            playerPosition.y + 20.0f,
            28.0f,
            4.0f
        };

        renderer.drawRectangle(back, Color{ 20, 20, 20, 200 });

        renderer.drawRectangle(
            Rectangle{
                back.x,
                back.y,
                back.width * progress,
                back.height
            },
            Color{ 245, 200, 60, 255 }
        );

        renderer.drawRectangleOutline(back, 1.0f, BLACK);
    }
}

void Gun::renderEffects(Engine::Graphics::Renderer& renderer) const
{
    for (const Bullet* bullet : flyingBullets) {
        bullet->render(renderer);
    }
}