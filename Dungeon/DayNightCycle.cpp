#include "DayNightCycle.h"
#include <cmath>
#include <algorithm>

const float M_PI = 3.14;

DayNightCycle::DayNightCycle() :
    m_isRunning(false),
    m_cycleDurationSeconds(20.0f), // 20 seconds for full cycle
    m_cyclePhase(0.5f), // Start at noon
    m_nightAmbientLight(0.2f, 0.2f, 0.2f, 1.0f),  // Dark blue tint
    m_dayAmbientLight(0.05f, 0.05f, 0.1f, 1.0f), // Bright white
    m_nightSpotlightIntensity(0.3f), // Dim at night
    m_daySpotlightIntensity(1.0f), // Bright during day
    m_nightSpotlightInnerAngle(3.0f), // Narrow beam at night
    m_daySpotlightInnerAngle(15.0f), // Wide beam during day
    m_nightSpotlightOuterAngle(8.0f), // Narrow outer cone at night
    m_daySpotlightOuterAngle(30.0f), // Wide outer cone during day
    m_nightSpotlightDirection(0.0f, 0.0f, -1.0f), // Point straight down at night
    m_daySpotlightDirection(0.3f, 0.3f, -0.8f) // Slight angle during day
{
    // Initialize current values to day settings
    updateLightingValues();
}

void DayNightCycle::startCycle() {
    if (!m_isRunning) {
        m_isRunning = true;
        m_startTime = std::chrono::steady_clock::now();
        m_lastUpdateTime = m_startTime;
    }
}

void DayNightCycle::stopCycle() {
    m_isRunning = false;
}

void DayNightCycle::toggleCycle() {
    if (m_isRunning) {
        stopCycle();
    }
    else {
        startCycle();
    }
}

void DayNightCycle::update() {
    if (!m_isRunning) {
        return;
    }

    std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
    std::chrono::milliseconds elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - m_startTime);
    float elapsedSeconds = elapsed.count() / 1000.0f;

    // Calculate cycle phase (0.0 to 1.0)
    m_cyclePhase = fmod(elapsedSeconds / m_cycleDurationSeconds, 1.0f);

    updateLightingValues();
    m_lastUpdateTime = currentTime;
}

void DayNightCycle::updateLightingValues() {
    // Convert cycle phase to time of day
    // 0.0 = midnight, 0.25 = dawn, 0.5 = noon, 0.75 = dusk, 1.0 = midnight

    float timeOfDay = m_cyclePhase;
    float lightIntensity;

    // Calculate light intensity using a sine wave for smooth day/night transition
    // Peak at 0.5 (noon), minimum at 0.0 and 1.0 (midnight)
    if (timeOfDay <= 0.5f) {
        // Morning to noon
        lightIntensity = sin(timeOfDay * M_PI);
    }
    else {
        // Noon to midnight
        lightIntensity = sin((1.0f - timeOfDay) * M_PI);
    }

    // Apply smooth step for more natural transitions
    lightIntensity = smoothStep(lightIntensity);

    // Interpolate ambient light
    m_currentAmbientLight = lerp(m_nightAmbientLight, m_dayAmbientLight, lightIntensity);

    // Interpolate spotlight intensity
    m_currentSpotlightIntensity = lerp(m_nightSpotlightIntensity, m_daySpotlightIntensity, lightIntensity);

    // Interpolate spotlight angles (wider during day, narrower at night)
    m_currentSpotlightInnerAngle = lerp(m_nightSpotlightInnerAngle, m_daySpotlightInnerAngle, lightIntensity);
    m_currentSpotlightOuterAngle = lerp(m_nightSpotlightOuterAngle, m_daySpotlightOuterAngle, lightIntensity);

    // Interpolate spotlight direction (more angled during day for elliptical shape)
    m_currentSpotlightDirection = lerp(m_nightSpotlightDirection, m_daySpotlightDirection, lightIntensity);
}

float DayNightCycle::smoothStep(float t) {
    // Smooth step function for natural transitions
    return t * t * (3.0f - 2.0f * t);
}

glm::vec4 DayNightCycle::lerp(const glm::vec4& a, const glm::vec4& b, float t) {
    return a + t * (b - a);
}

float DayNightCycle::lerp(float a, float b, float t) {
    return a + t * (b - a);
}

glm::vec3 DayNightCycle::lerp(const glm::vec3& a, const glm::vec3& b, float t) {
    return a + t * (b - a);
}

void DayNightCycle::setAmbientLightRange(const glm::vec4& night, const glm::vec4& day) {
    m_nightAmbientLight = night;
    m_dayAmbientLight = day;
}

void DayNightCycle::setSpotlightIntensityRange(float night, float day) {
    m_nightSpotlightIntensity = night;
    m_daySpotlightIntensity = day;
}

void DayNightCycle::setSpotlightAngleRange(float innerNight, float innerDay, float outerNight, float outerDay) {
    m_nightSpotlightInnerAngle = innerNight;
    m_daySpotlightInnerAngle = innerDay;
    m_nightSpotlightOuterAngle = outerNight;
    m_daySpotlightOuterAngle = outerDay;
}

void DayNightCycle::setSpotlightDirectionRange(const glm::vec3& nightOffset, const glm::vec3& dayOffset) {
    m_nightSpotlightDirection = nightOffset;
    m_daySpotlightDirection = dayOffset;
}