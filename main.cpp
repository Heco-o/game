#include <entt/entt.hpp>
#include <glm/glm.hpp>

#include <atomic>
#include <mutex>
#include <thread>
#include <random>
#include <cstdint>
#include <functional>
#include <unordered_set>
#include <unordered_map>

#include <iostream>
#include <stdexcept>

#include <chrono>
#include <ranges>
#include <cmath>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <concepts>

import Game;
import Render;

using namespace Game;

int main() {
    entt::registry registry;

    Render::initialize();

    createPlayer(registry, windowSize.load(std::memory_order_relaxed) / 2.f - 10.f,
                 65535, {20, 20}, {180, 180});

    std::jthread thread(logicThread, std::ref(registry));

    Render::render();
}
