#pragma once
#include <vector>
#include <memory>
#include <string>
#include <ctime>

// Упрощённые статусы инфекции
enum class InfectionStatus {
    Healthy,
    Infected,
    Immune,
    Dead
};

enum class AgeGroup {
    Infant,
    Child,
    YoungAdult,
    Adult,
    Elderly
};

class Person {
public:
    Person(int id, float x, float y, AgeGroup age);

    int getId() const { return m_id; }
    float getX() const { return m_x; }
    float getY() const { return m_y; }
    InfectionStatus getStatus() const { return m_status; }
    AgeGroup getAgeGroup() const { return m_ageGroup; }

    void setPosition(float x, float y);
    void move(float deltaX, float deltaY);

    // Инфекция
    void expose(int currentDay);
    void infect(int currentDay);
    void recover(int currentDay);
    void die(int currentDay);
    void gainImmunity(int durationDays, int currentDay);

    bool isHealthy() const { return m_status == InfectionStatus::Healthy; }
    bool isInfected() const { return m_status == InfectionStatus::Infected; }
    bool isContagious() const { return m_status == InfectionStatus::Infected; }
    bool canBeInfected() const { return m_status == InfectionStatus::Healthy && !m_hasImmunity; }

    void update(int currentDay);

    // Связи
    void addConnection(std::shared_ptr<Person> person, float strength);
    void removeConnection(int personId);
    const std::vector<std::pair<std::shared_ptr<Person>, float>>& getConnections() const { return m_connections; }

    // Контакты
    int getContactsToday() const { return m_contactsToday; }
    void resetDailyContacts() { m_contactsToday = 0; }
    void incrementContacts() { ++m_contactsToday; }

    float getInfectionProbability(float baseTransmissionRate) const;

    float getVulnerability() const { return m_vulnerability; }
    void setVulnerability(float vulnerability) { m_vulnerability = vulnerability; }

    int getDaysSinceInfection() const { return m_daysSinceInfection; }

private:
    int m_id;
    float m_x, m_y;
    InfectionStatus m_status;
    AgeGroup m_ageGroup;
    int m_age;

    // Поведение
    bool m_wearingMask;
    bool m_quarantined;
    float m_socialActivity; // 0..1

    // Инфекция
    int m_dayInfected;
    int m_daysSinceInfection;
    int m_recoveryPeriod;

    float m_vulnerability;

    // Иммунитет
    bool m_hasImmunity;
    int m_immunityExpirationDay;

    // Связи
    std::vector<std::pair<std::shared_ptr<Person>, float>> m_connections;

    int m_contactsToday;

    // Вспомогательные
    void updateInfectionProgression(int currentDay);
    void updateImmunity(int currentDay);
    float calculateAgeVulnerability() const;
};