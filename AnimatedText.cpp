#include "AnimatedText.h"
#include <glm/glm.hpp>

AnimatedText::AnimatedText() {
    millisecsPerChar = 50.f;
    timeAccumMs = 0.f;
    visibleCount = 0;
    running = false;
}

AnimatedText::~AnimatedText() = default;

void AnimatedText::setSpeed(float charsPerSecond) {
    millisecsPerChar = 1000.f / charsPerSecond;
}

void AnimatedText::reset() { timeAccumMs = 0.f; visibleCount = 0; running = false; }

void AnimatedText::start() { running = true; }

bool AnimatedText::isFinished() const { return running == false; }

void AnimatedText::update(int deltaTime)
{
    if (!running) return;
    timeAccumMs += (float)(deltaTime);
    while (timeAccumMs >= millisecsPerChar && visibleCount < getText().size()) {
        timeAccumMs -= millisecsPerChar;
        ++visibleCount;
    }
    if (visibleCount >= getText().size()) {
        visibleCount = getText().size();
        running = false;
    }
}

void AnimatedText::render(const glm::vec2& pixel, int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection)
{
    renderPrefix(visibleCount, pixel, size, color, modelview, projection);
}

void AnimatedText::render(int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection)
{
    renderPrefix(visibleCount, size, color, modelview, projection);
}
