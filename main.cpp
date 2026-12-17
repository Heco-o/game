#include <entt/entt.hpp>
#include <glm/glm.hpp>

#include <atomic>
#include <thread>


import Game;
import Render;
import Globals;

using namespace Game;
using namespace Globals;

int main() {
	entt::registry registry;
	
	Render::initialize();
	
	createPlayer(registry, windowSize.load(std::memory_order_relaxed) / 2.f - 10.f, 65535, {20, 20}, {180, 180});
	
	std::jthread thread(logicThread, std::ref(registry));
	
	Render::render();
}