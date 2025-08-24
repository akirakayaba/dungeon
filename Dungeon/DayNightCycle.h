#pragma once

#include <chrono>
#include <glm/glm.hpp>
#include <glm/vec4.hpp>
#include <glad/glad.h>
/*How to ambient light learned from my Sister*/
/*and https://www.ogldev.org/www/tutorial17/tutorial17.html */
class DayNightCycle {
public:
    DayNightCycle();

    // Control functions
    void startCycle();
    void stopCycle();
    void toggleCycle();
    bool isRunning() const { return m_isRunning; }

    // Update function to be called each frame
    void update();

    // Get current lighting values
    glm::vec4 getAmbientLight() const { return m_currentAmbientLight; }
    float getSpotlightIntensity() const { return m_currentSpotlightIntensity; }
    float getSpotlightInnerAngle() const { return m_currentSpotlightInnerAngle; }
    float getSpotlightOuterAngle() const { return m_currentSpotlightOuterAngle; }
    glm::vec3 getSpotlightDirectionOffset() const { return m_currentSpotlightDirection; }

    // Get current cycle phase (0.0 = midnight, 0.5 = noon, 1.0 = midnight again)
    float getCyclePhase() const { return m_cyclePhase; }

    // Configuration
    void setCycleDuration(float seconds) { m_cycleDurationSeconds = seconds; }
    void setAmbientLightRange(const glm::vec4& night, const glm::vec4& day);
    void setSpotlightIntensityRange(float night, float day);
    void setSpotlightAngleRange(float innerNight, float innerDay, float outerNight, float outerDay);
    void setSpotlightDirectionRange(const glm::vec3& nightOffset, const glm::vec3& dayOffset);

private:
    // State
    bool m_isRunning;
    std::chrono::steady_clock::time_point m_startTime;
    std::chrono::steady_clock::time_point m_lastUpdateTime;
    float m_cycleDurationSeconds; // Total cycle duration (day->night->day)
    float m_cyclePhase; // 0.0 to 1.0 representing position in cycle

    // Day/Night lighting configuration
    glm::vec4 m_nightAmbientLight;
    glm::vec4 m_dayAmbientLight;
    float m_nightSpotlightIntensity;
    float m_daySpotlightIntensity;
    float m_nightSpotlightInnerAngle;
    float m_daySpotlightInnerAngle;
    float m_nightSpotlightOuterAngle;
    float m_daySpotlightOuterAngle;
    glm::vec3 m_nightSpotlightDirection;
    glm::vec3 m_daySpotlightDirection;

    // Current interpolated values
    glm::vec4 m_currentAmbientLight;
    float m_currentSpotlightIntensity;
    float m_currentSpotlightInnerAngle;
    float m_currentSpotlightOuterAngle;
    glm::vec3 m_currentSpotlightDirection;

    // Helper functions
    void updateLightingValues();
    float smoothStep(float t); // Smooth interpolation function
    glm::vec4 lerp(const glm::vec4& a, const glm::vec4& b, float t);
    float lerp(float a, float b, float t);
    glm::vec3 lerp(const glm::vec3& a, const glm::vec3& b, float t);
};