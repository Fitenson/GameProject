#pragma once
#include <array>
#include <string>
#include "Engine/Utils.h"
#include "Engine/DataStructure.h"
#include "../Weapon.h"
#include "./Attachment/SwordPart.h"
#include "SwordStats.h"
#include "SwordAttachment.h"

struct Hand {
	float side;                      // +1 = right hand, -1 = left hand
	float swingTime = 0.0f;
	float centerAngle = 0.0f;        // aim angle when this hand's swing started
	Vector2 origin{ 0.0f, 0.0f };    // hand position in the world
	std::vector<const void*> hit;
};

class GameVisitor;

class Sword : public Weapon {
public:
	typedef Iterator<
		Engine::DataStructure::ListNode<
		SwordPart*,
		Engine::DataStructure::ListType::Singly
		>
	> ListIterator;

	typedef Engine::DataStructure::List<SwordPart*, Engine::DataStructure::ListType::Singly> SinglyLinkedList;

	Sword();
	~Sword();

	static constexpr float HolderGap = 8.0f;
	static constexpr float HandOffset = 7.0f;
	static constexpr float RestSpread = 0.45f;
	static constexpr float GripDistance = HolderGap + 9.0f;

	ListIterator begin() const;
	ListIterator end() const;

	SwordStats& getStats();

	float getTipOffset() const;
	void setTipOffset(float tipOffset);

	float getBladeStart() const { return bladeStart; }
	float getBladeEnd() const { return bladeEnd; }

	SinglyLinkedList& getParts();
	void addPart(SwordPart* part);

	size_t getNextHand();
	void setNextHand(size_t nextHand);

	std::array<Hand, 2>& getHands();

	// Attachments
	int getAttachmentCost(SwordAttachment attachment) const;

	HandPose getHandPose(const Vector2& playerPosition, const Vector2& direction) const override;

	float swingAngle(const Hand& hand) const;

	void renderHeld(Engine::Graphics::Renderer& renderer, const Vector2& playerPosition, const Vector2& direction) const override;
	void renderEffects(Engine::Graphics::Renderer& renderer) const override;
	void accept(GameVisitor& visitor) override;

	static Vector2 playerHand(const Vector2& playerPosition, const Vector2& direction, float side);

private:
	SinglyLinkedList parts;
	SwordStats stats;
	float tipOffset = HolderGap;
	float bladeStart = HolderGap;
	float bladeEnd = HolderGap;

	std::array<Hand, 2> hands{ Hand{ -1.0f }, Hand{ 1.0f } };
	size_t nextHand = 1;

	float handAngle(const Hand& hand, const Vector2& direction) const;
};