module;

#include <entt/entt.hpp>
#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>

#include <atomic>
#include <mutex>
#include <cstdint>
#include <unordered_map>

#include <stdexcept>
#include <chrono>
#include <ranges>
#include <cmath>
#include <optional>
#include <string>
#include <utility>

export module Render;
import Game;

template<typename T>
inline constexpr glm::tvec2<T> toGlm(const sf::Vector2<T>& v) {
    return {v.x, v.y};
}

template<typename T>
inline constexpr sf::Vector2<T> toSfml(const glm::tvec2<T>& v) {
    return {v.x, v.y};
}

namespace Render {

struct RenderContext {
    sf::RenderWindow window;
    sf::Font font;
    sf::Text fpsText;
    sf::Text tpsText;
    std::unordered_map<entt::entity, Game::RenderCommand> renderCommands;
    std::unordered_map<entt::entity, Game::RenderObject> renderObjects;

    RenderContext() : window(sf::VideoMode::getDesktopMode(), "", sf::State::Fullscreen),
                      font(fontInit()), fpsText(font), tpsText(font) {
        Game::windowSize.store(toGlm(window.getSize()), std::memory_order_relaxed);
        fpsText.setCharacterSize(30);
        tpsText.setCharacterSize(30);
        fpsText.setFillColor(sf::Color::Black);
        tpsText.setFillColor(sf::Color::Black);
        fpsText.setPosition({0.f, 0.f});
        tpsText.setPosition({0.f, 40.f});
    }

private:
    sf::Font fontInit() {
        sf::Font font;
        if (!font.openFromFile("ProggyClean.ttf")) {
            throw std::runtime_error("Error loading font");
        }
        return font;
    }
};

std::optional<RenderContext> oRenderCtx;

export void initialize() {
    oRenderCtx.emplace();
}

export void render() {
    RenderContext& ctx = *oRenderCtx;
    using Clock = std::chrono::steady_clock;
    Clock::time_point lastUpdate = Clock::now();
    std::uint32_t frameCount = 0;
    double fps = 0.0;
    sf::CircleShape circleShape;
    sf::RectangleShape rectangleShape;

    while (Game::running.load(std::memory_order_relaxed)) {
        while (const std::optional<sf::Event> event = ctx.window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                Game::running.store(false, std::memory_order_relaxed);
            }
        }

        if (Game::renderQueue.consume(ctx.renderCommands)) {
            for (const auto& [entity, command] : ctx.renderCommands) {
                if (command.type == Game::RenderCommand::Type::Update) {
                    ctx.renderObjects.insert_or_assign(entity, command.object);
                } else if (command.type == Game::RenderCommand::Type::Destroy) {
                    ctx.renderObjects.erase(entity);
                }
            }
        }

        ctx.window.clear(sf::Color::White);
        for (const Game::RenderObject& object : std::views::values(ctx.renderObjects)) {
            if (object.shape == Game::RenderObject::Shape::Circle) {
                circleShape.setRadius(object.sizeX);
                circleShape.setPosition({object.pos.v.x, object.pos.v.y});
                circleShape.setFillColor(sf::Color(object.color));
                ctx.window.draw(circleShape);
            } else if (object.shape == Game::RenderObject::Shape::Rectangle) {
                rectangleShape.setSize({object.sizeX, object.sizeY});
                rectangleShape.setPosition({object.pos.v.x, object.pos.v.y});
                rectangleShape.setFillColor(sf::Color(object.color));
                ctx.window.draw(rectangleShape);
            }
        }

        ++frameCount;
        const auto now = Clock::now();
        const std::chrono::duration<double> elapsed = now - lastUpdate;
        if (elapsed.count() >= 1.0) {
            fps = frameCount / elapsed.count();
            Game::FPS.store(fps, std::memory_order_relaxed);
            frameCount = 0;
            lastUpdate = now;
            ctx.fpsText.setString("FPS: " + std::to_string(std::lround(fps)));
            ctx.tpsText.setString("TPS: " + std::to_string(std::lround(Game::TPS.load(std::memory_order_relaxed))));
        }

        ctx.window.draw(ctx.fpsText);
        ctx.window.draw(ctx.tpsText);
        ctx.window.display();
    }
}

}
