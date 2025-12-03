#include "pch.h"
#include "Simulation.h"
#include <sstream>

Simulation::Simulation()
    : m_running(false)
    , m_paused(false)
    , m_speed(1)
    , m_currentDay(0)
{
    m_rng.seed(static_cast<unsigned int>(std::time(nullptr)));
}

Simulation::~Simulation() { stop(); }

bool Simulation::initialize(const WorldParameters& worldParams, const Virus& virus) {
    m_worldParams = worldParams;
    m_startDate = worldParams.startDate;
    m_currentDay = 0;

    m_population.initialize(
        worldParams.population,
        worldParams.width,
        worldParams.height
    );

    m_population.setVirus(virus);
    m_population.setTemperature(worldParams.avgTemperature);
    m_population.setHumidity(worldParams.humidity);

    generateWorld();
    generatePopulation();
    createSocialNetwork();

    m_population.infectRandomPeople(1);

    return true;
}

void Simulation::reset() {
    m_running = false;
    m_paused = false;
    m_currentDay = 0;
    m_population.clear();
}

void Simulation::start() { m_running = true; m_paused = false; }
void Simulation::pause() { m_paused = !m_paused; }
void Simulation::stop() { m_running = false; m_paused = false; }

void Simulation::setSpeed(int speed) { m_speed = (std::max)(1, (std::min)(3, speed)); }

void Simulation::step() {
    if (!m_running || m_paused) return;
    m_population.simulateDay();
    m_currentDay++;
    updateEnvironment();
}

void Simulation::stepN(int days) {
    for (int i = 0; i < days; ++i) step();
}

int Simulation::getCurrentDay() const { return m_currentDay; }

std::string Simulation::getCurrentDate() const {
    std::time_t currentTime = m_startDate + (static_cast<long long>(m_currentDay) * 24 * 60 * 60);
    std::tm timeInfo;
    localtime_s(&timeInfo, &currentTime);

    const char* months[] = {
        "€нвар€","феврал€","марта","апрел€","ма€","июн€",
        "июл€","августа","сент€бр€","окт€бр€","но€бр€","декабр€"
    };

    std::ostringstream oss;
    oss << timeInfo.tm_mday << " " << months[timeInfo.tm_mon] << " " << (1900 + timeInfo.tm_year);
    return oss.str();
}

const SimulationStats& Simulation::getCurrentStats() const { return m_population.getStats(); }

std::vector<SimulationStats> Simulation::getStatsHistory() const { return m_population.getStatsHistory(); }

void Simulation::updateEnvironment() {
    if (m_worldParams.seasonality) updateSeason();
    updateTemperature();
}

void Simulation::updateTemperature() {
    float dayOfYear = static_cast<float>(m_currentDay % 365);
    float seasonalVariation = 15.0f * std::sin(2.0f * 3.14159f * dayOfYear / 365.0f);
    float newTemp = m_worldParams.avgTemperature + seasonalVariation;
    m_population.setTemperature(newTemp);
}

void Simulation::updateSeason() {
    int dayOfYear = m_currentDay % 365;
    if (dayOfYear >= 335 || dayOfYear < 60) m_population.setHumidity(70.0f);
    else if (dayOfYear < 152) m_population.setHumidity(65.0f);
    else if (dayOfYear < 244) m_population.setHumidity(55.0f);
    else m_population.setHumidity(60.0f);
}

void Simulation::generateWorld() {}
void Simulation::generatePopulation() {}
void Simulation::createSocialNetwork() {
    m_population.createHouseholdConnections(m_worldParams.avgFamilySize);
    m_population.createWorkplaceConnections(30);
    m_population.createSchoolConnections(25);
    m_population.createRandomConnections(10);
    m_population.createSpatialConnections(5.0f);
}

std::string Simulation::exportToCSV() const {
    std::ostringstream oss;
    oss << "Day,Healthy,Infected,Immune,Dead\n";
    const auto& stats = m_population.getStats();
    oss << m_currentDay << ","
        << stats.healthyCount << ","
        << stats.infectedCount << ","
        << stats.immuneCount << ","
        << stats.deadCount << "\n";
    return oss.str();
}