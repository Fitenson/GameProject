#include <algorithm>
#include <cmath>
#include <utility>
#include "Sword.h"
#include "./Attachment/Pommel.h"
#include "./Attachment/Blade.h"
#include "./Attachment/Guard.h"
#include "./Attachment/Grip.h"
#include "./Attachment/Serrations.h"
#include "./Attachment/Crescent.h"
#include "./Attachment/Fuller.h"
#include "../../../Game/Visitor/GameVisitor.h"

Sword::Sword() : Weapon("Sword", 0.28f, 1.2f, true) {}

Sword::~Sword()
{
	parts.clear();
}

Sword::SinglyLinkedList& Sword::getParts() { return parts; }

int Sword::getAttachmentCost(SwordAttachment attachment) const
{
	switch (attachment) {
	case SwordAttachment::Serrations: return 60;
	case SwordAttachment::Fuller:     return 50;
	case SwordAttachment::Crescent:   return 70;
	default:                          return 0;
	}
}

Sword::ListIterator Sword::begin() const { return parts.getIterator(); }
Sword::ListIterator Sword::end() const { return parts.getIterator().end(); }

void Sword::addPart(SwordPart* part)
{
	if (!part) return;
	if (!parts.pushBack(part)) return;

	if (dynamic_cast<Blade*>(part)) {
		bladeStart = tipOffset;
		bladeEnd = tipOffset + part->length();
	}

	tipOffset += part->length();
	part->modify(stats);
}

void Sword::accept(GameVisitor& visitor) {
	visitor.visit(*this);
}

SwordStats& Sword::getStats() { return stats; }

std::array<Hand, 2>& Sword::getHands() { return hands; }

size_t Sword::getNextHand() { return nextHand; };
void Sword::setNextHand(size_t nextHand) { this->nextHand = nextHand; };

float Sword::getTipOffset() const { return tipOffset; }
void Sword::setTipOffset(float tipOffset) { this->tipOffset = tipOffset; }

// The hand sits to the side of the player, perpendicular to the aim.
Vector2 Sword::playerHand(const Vector2& playerPosition, const Vector2& direction, float side)
{
	return Vector2{
		playerPosition.x - direction.y * side * HandOffset,
		playerPosition.y + direction.x * side * HandOffset
	};
}

// Sweeps from the outer side, across the front of the body, to the inner side.
float Sword::swingAngle(const Hand& hand) const
{
	const float progress = 1.0f - hand.swingTime / stats.swingDuration;
	const float endAngle = hand.centerAngle - hand.side * stats.halfArc;

	// Quick slash across the body, fast at the start and slow at the end.
	if (progress < 0.7f) {
		float t = progress / 0.7f;
		t = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
		return hand.centerAngle + hand.side * stats.halfArc * (1.0f - 2.0f * t);
	}

	// Pull the blade back to the rest pose.
	const float t = (progress - 0.7f) / 0.3f;
	const float restAngle = hand.centerAngle + hand.side * RestSpread;
	return endAngle + (restAngle - endAngle) * t;
}

float Sword::handAngle(const Hand& hand, const Vector2& direction) const
{
	if (hand.swingTime > 0.0f) return swingAngle(hand);
	return std::atan2(direction.y, direction.x) + hand.side * RestSpread;
}

HandPose Sword::getHandPose(const Vector2& playerPosition, const Vector2& direction) const
{
	HandPose pose;

	for (const Hand& hand : hands) {
		const Vector2 origin = playerHand(playerPosition, direction, hand.side);
		const float angle = handAngle(hand, direction);
		const Vector2 grip{ origin.x + std::cos(angle) * GripDistance, origin.y + std::sin(angle) * GripDistance };

		if (hand.side > 0.0f) { pose.hasRight = true; pose.right = grip; }
		else { pose.hasLeft = true; pose.left = grip; }
	}
	return pose;
}

void Sword::renderHeld(Engine::Graphics::Renderer& renderer, const Vector2& playerPosition, const Vector2& direction) const
{
	for (const Hand& hand : hands) {
		const Vector2 origin = playerHand(playerPosition, direction, hand.side);
		const float angle = handAngle(hand, direction);
		float offset = HolderGap;

		ListIterator iterator = begin();

		while (iterator != end()) {
			SwordPart* part = iterator.getCurrent()->getValue();

			if (part != nullptr) {
				part->render(renderer, SwordMount{ origin, angle, offset });
				offset += part->length();
			}
			++iterator;
		}
	}
}

void Sword::renderEffects(Engine::Graphics::Renderer& renderer) const
{
	constexpr int steps = 8;

	constexpr float SlashLengthScale = 0.75f;
	constexpr float SlashWidth = 2.0f;
	constexpr float SlashArcScale = 0.70f;

	for (const Hand& hand : hands) {
		if (hand.swingTime <= 0.0f) continue;

		const float startAngle =
			hand.centerAngle +
			hand.side * stats.halfArc * SlashArcScale;

		const float nowAngle = swingAngle(hand);

		const float slashStart = bladeStart * SlashLengthScale;
		const float slashEnd = bladeEnd * SlashLengthScale;

		for (int i = 0; i < steps; ++i) {
			const float t0 = static_cast<float>(i) / steps;
			const float t1 = static_cast<float>(i + 1) / steps;

			const float a0 =
				startAngle + (nowAngle - startAngle) * t0;

			const float a1 =
				startAngle + (nowAngle - startAngle) * t1;

			const unsigned char alpha =
				static_cast<unsigned char>(25 + 105 * t1);

			const Vector2 p0{
				hand.origin.x + std::cos(a0) * slashEnd,
				hand.origin.y + std::sin(a0) * slashEnd
			};

			const Vector2 p1{
				hand.origin.x + std::cos(a1) * slashEnd,
				hand.origin.y + std::sin(a1) * slashEnd
			};

			renderer.drawLine(
				p0,
				p1,
				SlashWidth,
				Color{ 200, 230, 255, alpha }
			);
		}
	}
}