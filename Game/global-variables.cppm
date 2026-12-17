module;

#include <entt/entt.hpp>
#include <glm/glm.hpp>

#include <unordered_map>
#include <mutex>
#include <atomic>
#include <utility>
#include <random>
#include <cstdint>
#include <functional>

export module Globals;

import Components;

export namespace Globals {

inline constexpr int pyMod(const int dividend, const int divisor) {
	const int result = dividend % divisor;
	return result < 0 ? result + divisor : result;
}

inline constexpr int floorDiv(const int value, const int divisor) {
	return value / divisor - (value % divisor < 0);
}

struct RenderObject {
	enum class Shape {
		Circle, Rectangle
	};
	
	Position pos;
	uint32_t color;
	Shape shape;
	float sizeX, sizeY; 
};

struct RenderCommand {
	enum class Type {
		Update, Destroy
	};
	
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


std::atomic<bool> keepApplicationAlive{true};
std::atomic<float> inputState{0};
std::atomic<float> FPS{0}, TPS{0};
std::atomic<glm::fvec2> windowSize;

std::random_device rd;
std::mt19937 gen(rd());

RenderQueue renderQueue;

}