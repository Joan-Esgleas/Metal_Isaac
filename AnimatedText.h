#ifndef _ANIMATED_TEXT_INCLUDE
#define _ANIMATED_TEXT_INCLUDE

#include "Text.h"

class AnimatedText : public Text {
public:
    AnimatedText();
    ~AnimatedText() override;

    void setSpeed(float charsPerSecond);
    void reset();

    void update(int deltaTime) override;

    void render(const glm::vec2& pixel, int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection) override;
    void render(int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection) override;

    void start();
    bool isFinished() const;

private:
    float millisecsPerChar;
    float timeAccumMs;
    size_t visibleCount;
    bool running;
};

#endif
