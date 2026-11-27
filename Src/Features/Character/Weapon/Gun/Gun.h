#pragma once
#include <array>
#include <string>
#include <vector>
#include "Engine/Utils.h"
#include "Engine/DataStructure.h"
#include "../Weapon.h"
#include "./Attachment/GunPart.h"
#include "./Attachment/Magazine.h"
#include "../AmmoInfo.h"
#include "Bullet.h"
#include "GunStats.h"
#include "GunAttachment.h"

class GameVisitor;

class Gun : public Weapon
{
public:
    typedef Iterator<
        Engine::DataStructure::ListNode<
        GunPart*,
        Engine::DataStructure::ListType::Singly
        >
    > ListIterator;

    typedef Engine::DataStructure::List<
        GunPart*,
        Engine::DataStructure::ListType::Singly
    > SinglyLinkedList;

    Gun();
    Gun(const std::string& name, float cooldown, float damageMultiplier);
    ~Gun();

    Gun(const Gun&) = delete;
    Gun& operator=(const Gun&) = delete;

    // Attach a part at the end of the chain.
    // The magazine should be the first part.
    void addPart(GunPart* part);

    SinglyLinkedList& getParts();
    AmmoInfo getAmmoInfo() const override;

    ListIterator begin() const;
    ListIterator end() const;

    GunStats& getStats();
    std::vector<Bullet*>& getFlyingBullets();

    float getTipOffset();
    void setTipOffset(float tipOffset);

    float getFlashTimer() const;
    void setFlashTimer(float flashTimer);

    float getRecoil() const;
    void setRecoil(float recoil);

    bool getIsReloading() const;
    void setIsReloading(bool isReloading);

    float getReloadTime() const;
    void setReloadTime(float reloadTime);

    float getReloadLeft() const;
    void setReloadLeft(float reloadLeft);

    int getAttachmentCost(GunAttachment attachment) const;
    bool setAttachment(GunAttachment attachment, bool value);

    static bool isMuzzleDevice(GunAttachment attachment);

    HandPose getHandPose(const Vector2& origin, const Vector2& direction) const override;

    void renderHeld(
        Engine::Graphics::Renderer& renderer,
        const Vector2& playerPosition,
        const Vector2& direction
    ) const override;

    void renderEffects(
        Engine::Graphics::Renderer& renderer
    ) const override;

    Magazine* getMagazine() const;

    void accept(GameVisitor& visitor) override;

    bool takeBullet(Bullet*& out, bool unlimited);
    void recycle(Bullet* bullet);

    void startReload();
    void finishReload();
    void rebuild();

private:
    static constexpr float HolderGap = 8.0f;
    static constexpr float BaseReloadTime = 1.6f;

    SinglyLinkedList parts;

    Engine::DataStructure::Queue<Bullet*> reserve;
    GunStats stats;
    float tipOffset = HolderGap;

    std::vector<Bullet*> flyingBullets;

    float flashTimer = 0.0f;
    float recoil = 0.0f;
    bool isReloading = false;
    float reloadTime = BaseReloadTime;
    float reloadLeft = 0.0f;
};