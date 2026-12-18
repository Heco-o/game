module;

#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>

export module Utility;

export {

inline constexpr int pyMod(const int dividend, const int divisor) {
	const int result = dividend % divisor;
	return result < 0 ? result + divisor : result;
}

inline constexpr int floorDiv(const int value, const int divisor) {
	return value / divisor - (value % divisor < 0);
}

template<typename T>
inline constexpr glm::tvec2<T> toGlm(const sf::Vector2<T>& v){
	return {v.x, v.y};
}

template<typename T>
inline constexpr glm::tvec2<T> toGlm(sf::Vector2<T>&& v){
	return {v.x, v.y};
}

template<typename T>
inline constexpr sf::Vector2<T> toSfml(const glm::tvec2<T>& v){
	return {v.x, v.y};
}

template<typename T>
inline constexpr sf::Vector2<T> toSfml(glm::tvec2<T>&& v){
	return {v.x, v.y};
}

}