module;
#include <glm/glm.hpp>
#include <cstdint>

export module Components;

export {
struct Position { glm::fvec2 v; };
struct Velocity { glm::fvec2 v; };
struct Rectangle { glm::fvec2 v; };
struct Circle { float radius; };
struct Renderable { uint32_t color; };
struct Player {};
struct IsRenderUpdated {};
}
