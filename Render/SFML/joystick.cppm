module;

#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <optional>

export module Joystick;

import Globals;
import Utility;

export class VirtualJoystick
{
	public:
	VirtualJoystick(sf::Vector2f position, float radius)
		: center(position),
		  knob(position),
		  radius(radius)
	{
		base.setRadius(radius);
		base.setOrigin({radius, radius});
		base.setPosition(center);
		base.setFillColor(sf::Color(80, 80, 80, 130));
		
		knobShape.setRadius(radius * 0.4f);
		knobShape.setOrigin({
			radius * 0.4f,
			radius * 0.4f
		});
		knobShape.setPosition(knob);
		knobShape.setFillColor(
			sf::Color(200, 200, 200, 200)
		);
	}
	
	void handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
		if (const auto* e = event.getIf<sf::Event::TouchBegan>()) {
			if (finger) {
				return;
			}
			
			auto pos = window.mapPixelToCoords(e->position);
			
			const auto delta = pos - center;
			
			if (delta.lengthSquared() <= radius * radius) {
				finger = e->finger;
				updateKnob(pos);
			}
		} else if (const auto* e = event.getIf<sf::Event::TouchMoved>()) {
			if (finger && *finger == e->finger) {
				updateKnob(window.mapPixelToCoords(e->position));
			}
		} else if (const auto* e = event.getIf<sf::Event::TouchEnded>()) {
			if (finger && *finger == e->finger) {
				reset();
			}
		} else if (event.is<sf::Event::FocusLost>()) {
			reset();
		}
	}
	
	sf::Vector2f getDirection() const {
		auto delta = knob - center;
		float length = delta.length();
		
		constexpr float deadZone = 0.12f;
		
		if (length < radius * deadZone) {
			return {0.f, 0.f};
		}
		
		return delta / radius;
	}
	
	void draw(sf::RenderTarget& target) const {
		target.draw(base);
		target.draw(knobShape);
	}
	
	void reset() {
		finger.reset();
		knob = center;
		knobShape.setPosition(knob);
	}
	
	private:
	void updateKnob(sf::Vector2f position) {
		auto delta = position - center;
		float length = delta.length();
		
		if (length > radius)
			delta *= radius / length;
		
		knob = center + delta;
		knobShape.setPosition(knob);
	}
	
	sf::Vector2f center;
	sf::Vector2f knob;
	float radius;
	
	std::optional<unsigned int> finger;
	
	sf::CircleShape base;
	sf::CircleShape knobShape;
};