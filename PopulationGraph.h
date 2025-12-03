#pragma once
#include "Person.h"
#include "Virus.h"
#include <vector>
#include <memory>
#include <unordered_map>
#include <random>
#include <queue>

// Упрощённая статистика: только основные счётчики
struct SimulationStats {
    int totalPopulation = 0;
    int healthyCount = 0;
    int infectedCount = 0;
    int immuneCount = 0;
    int deadCount = 0;

    int newInfectionsToday = 0;
    int newDeathsToday = 0;
    int newRecoveriesToday = 0;

    int day = 0;
};

// Граф населения
class PopulationGraph {
public:
    PopulationGraph();
    ~PopulationGraph();

    std::vector<SimulationStats> getStatsHistory() const { return m_statsHistory; }

    void initialize(int populationSize, float worldWidth, float worldHeight);
    void clear();

    void addPerson(std::shared_ptr<Person> person);
    void removePerson(int personId);
    std::shared_ptr<Person> getPerson(int personId);
    const std::vector<std::shared_ptr<Person>>& getAllPeople() const { return m_people; }

    void createRandomConnections(int avgConnectionsPerPerson);
    void createSpatialConnections(float connectionRadius);
    void createHouseholdConnections(int avgHouseholdSize);
    void createWorkplaceConnections(int avgWorkplaceSize);
    void createSchoolConnections(int avgClassSize);

    void reduceConnections(float reductionFactor);
    void removeConnectionsForQuarantined();

    void setVirus(const Virus& virus) { m_virus = virus; }
    const Virus& getVirus() const { return m_virus; }

    void infectRandomPeople(int count);
    void infectPeopleAt(float x, float y, float radius, int count);

    void simulateDay();
    void simulateTransmission();
    void updateAllPeople();

    void spreadInfectionThroughGraph();
    void spreadInfectionSpatially(float infectionRadius);

    void vaccinatePeople(int count, float effectiveness);
    void vaccinateHighRisk(int count, float effectiveness);

    const SimulationStats& getStats() const { return m_stats; }
    void updateStats();

    void setTemperature(float temp) { m_temperature = temp; }
    float getTemperature() const { return m_temperature; }
    void setHumidity(float humidity) { m_humidity = humidity; }
    float getHumidity() const { return m_humidity; }

    std::vector<std::shared_ptr<Person>> findPeopleInRadius(float x, float y, float radius);
    std::vector<std::shared_ptr<Person>> findInfectedPeople();
    std::vector<std::shared_ptr<Person>> getContactsOfPerson(int personId);

    // Spatial grid helper
    struct VisualizationData {
        std::vector<std::pair<float, float>> positions;
        std::vector<InfectionStatus> statuses;
        std::vector<std::pair<int, int>> connections;
    };
    VisualizationData getVisualizationData() const;

private:
    std::vector<std::shared_ptr<Person>> m_people;
    std::unordered_map<int, std::shared_ptr<Person>> m_peopleMap;

    Virus m_virus;

    float m_worldWidth;
    float m_worldHeight;

    int m_currentDay;
    float m_temperature;
    float m_humidity;

    SimulationStats m_stats;
    std::vector<SimulationStats> m_statsHistory;

    std::unordered_map<int, std::vector<int>> m_infectionChains;

    std::mt19937 m_rng;
    std::uniform_real_distribution<float> m_dist;

    bool attemptInfection(std::shared_ptr<Person> infector, std::shared_ptr<Person> susceptible);
    float calculateInfectionProbability(std::shared_ptr<Person> infector, std::shared_ptr<Person> susceptible, float distance) const;
    void recordInfection(int infectorId, int newInfectedId);
    void updateInfectionChains();       

    struct SpatialGrid {
        int gridWidth, gridHeight;
        float cellSize;
        std::vector<std::vector<std::vector<int>>> cells;
        void initialize(float worldWidth, float worldHeight, float cellSize);
        void clear();
        void addPerson(int id, float x, float y);
        std::vector<int> getNeighbors(float x, float y, float radius);
    };

    SpatialGrid m_spatialGrid;
    void updateSpatialGrid();
};