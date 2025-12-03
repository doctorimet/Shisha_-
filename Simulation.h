#pragma once
#include "PopulationGraph.h"
#include "Virus.h"
#include "Person.h"
#include <string>
#include <chrono>

// ѕараметры мира
struct WorldParameters {
    float width = 1000.0f;
    float height = 800.0f;
    int population = 1000;
    int numCities = 5;

    float avgTemperature = 15.0f;
    float humidity = 60.0f;
    bool seasonality = true;

    int healthcareLevel = 2;
    bool publicTransport = true;
    bool internationalConnections = true;

    float socialActivity = 65.0f;
    int avgFamilySize = 3;

    std::time_t startDate = std::time(nullptr);
};

// ”прощЄнные событи€
enum class SimulationEvent {
    HospitalsOverwhelmed,
    EconomicDownturn,
    VaccineBreakthrough
};

class Simulation {
public:
    Simulation();
    ~Simulation();

    bool initialize(const WorldParameters& worldParams, const Virus& virus);
    void reset();

    void start();
    void pause();
    void stop();
    bool isRunning() const { return m_running; }
    bool isPaused() const { return m_paused; }

    void setSpeed(int speed);
    int getSpeed() const { return m_speed; }

    void step();
    void stepN(int days);

    PopulationGraph& getPopulationGraph() { return m_population; }
    const PopulationGraph& getPopulationGraph() const { return m_population; }
    const WorldParameters& getWorldParams() const { return m_worldParams; }

    const SimulationStats& getCurrentStats() const;
    std::vector<SimulationStats> getStatsHistory() const;

    int getCurrentDay() const;
    std::string getCurrentDate() const;

    std::string exportToCSV() const;

private:
    PopulationGraph m_population;
    WorldParameters m_worldParams;

    bool m_running;
    bool m_paused;
    int m_speed;
    int m_currentDay;
    std::time_t m_startDate;

    void updateEnvironment();
    void updateTemperature();
    void updateSeason();

    void generateWorld();
    void generatePopulation();
    void createSocialNetwork();

    std::mt19937 m_rng;
};