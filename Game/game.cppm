module;

#include <entt/entt.hpp>
#include <glm/glm.hpp>

#include <atomic>
#include <mutex>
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

export module Game;
import Components;

export namespace Game {

std::atomic<bool> running{true};
std::atomic<float> inputState{0};
std::atomic<float> FPS{0}, TPS{0};
std::atomic<glm::fvec2> windowSize;

std::random_device rd;
std::mt19937 gen(rd());

inline constexpr int pyMod(const int dividend, const int divisor) {
    const int result = dividend % divisor;
    return result < 0 ? result + divisor : result;
}

inline constexpr int floorDiv(const int value, const int divisor) {
    return value / divisor - (value % divisor < 0);
}

struct RenderObject {
    enum class Shape { Circle, Rectangle };
    Position pos;
    uint32_t color;
    Shape shape;
    float sizeX, sizeY;
};

struct RenderCommand {
    enum class Type { Update, Destroy };
    Type type;
    RenderObject object;
};

struct RenderQueue {
private:
    std::unordered_map<entt::entity, RenderCommand> renderCommandsBuffer;
    std::mutex mutex;
    bool updated = false;

public:
    inline void update(std::invocable<std::unordered_map<entt::entity, RenderCommand>&> auto&& callback) {
        std::lock_guard<std::mutex> lock(mutex);
        std::forward<decltype(callback)>(callback)(renderCommandsBuffer);
        updated = true;
    }

    inline bool consume(std::unordered_map<entt::entity, RenderCommand>& consumerRenderCommands) {
        std::lock_guard<std::mutex> lock(mutex);
        if (updated) {
            consumerRenderCommands.clear();
            std::swap(renderCommandsBuffer, consumerRenderCommands);
            updated = false;
            return true;
        }
        return false;
    }
};

RenderQueue renderQueue;

void logicThread(entt::registry& registry) {
    const auto groupForRenderCommands = registry.group<IsRenderUpdated>(entt::get<const Position, const Renderable>);
    using Clock = std::chrono::steady_clock;
    Clock::time_point previousTime = Clock::now(), currentTime;
    double deltaTime = 0.0, tpsTimer = 0.0, tps = 0.0;
    float dt = 0.0f;
    uint32_t tickCount = 0;
    const entt::entity playerEntity = registry.view<Player>().front();

    while (running.load(std::memory_order_relaxed)) {
        currentTime = Clock::now();
        deltaTime = std::chrono::duration<double>(currentTime - previousTime).count();
        dt = static_cast<float>(deltaTime);
        previousTime = currentTime;

        // The gameplay/input update stage will go here.

        if (!groupForRenderCommands.empty()) {
            renderQueue.update([&](std::unordered_map<entt::entity, RenderCommand>& renderCommandsBuffer) {
                groupForRenderCommands.each([&](const entt::entity entity, const Position& pos, const Renderable& ren) {
                    RenderObject object{pos, ren.color};
                    if (const auto* circle = registry.try_get<Circle>(entity)) {
                        object.shape = RenderObject::Shape::Circle;
                        object.sizeX = object.sizeY = circle->radius;
                    } else if (const auto* rect = registry.try_get<Rectangle>(entity)) {
                        object.shape = RenderObject::Shape::Rectangle;
                        object.sizeX = rect->v.x;
                        object.sizeY = rect->v.y;
                    } else {
                        throw std::runtime_error("Entity has no shape.");
                    }
                    renderCommandsBuffer.insert_or_assign(entity, RenderCommand{
                        RenderCommand::Type::Update, std::move(object)
                    });
                });
            });
            registry.clear<IsRenderUpdated>();
        }

        ++tickCount;
        tpsTimer += deltaTime;
        if (tpsTimer >= 1.0) {
            tps = tickCount / tpsTimer;
            TPS.store(tps, std::memory_order_relaxed);
            --tpsTimer;
            tickCount = 0;
        }
    }
}

entt::entity createPlayer(entt::registry& registry, const glm::fvec2 pos,
                          const uint32_t color, const glm::fvec2 size,
                          const glm::fvec2 v) {
    const entt::entity playerEntity = registry.create();
    registry.emplace<Player>(playerEntity);
    registry.emplace<Position>(playerEntity, pos);
    registry.emplace<Velocity>(playerEntity, v);
    registry.emplace<Renderable>(playerEntity, color);
    registry.emplace<Rectangle>(playerEntity, size);
    registry.emplace<IsRenderUpdated>(playerEntity);
    return playerEntity;
}

}
