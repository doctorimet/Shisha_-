#include "pch.h"
#include "Person.h"
#include <cstdlib>
#include <algorithm>

Person::Person(int id, float x, float y, AgeGroup age)
    : m_id(id), m_x(x), m_y(y), m_status(InfectionStatus::Healthy), m_ageGroup(age), m_age(0),
      m_wearingMask(false), m_quarantined(false), m_socialActivity(0.7f),
      m_dayInfected(-1), m_daysSinceInfection(0), m_recoveryPeriod(14),
      m_vulnerability(1.0f), m_hasImmunity(false), m_immunityExpirationDay(-1),
      m_contactsToday(0)
{
    switch (age) {
    case AgeGroup::Infant: m_age = rand() % 6; break;
    case AgeGroup::Child: m_age = 6 + rand() % 13; break;
    case AgeGroup::YoungAdult: m_age = 19 + rand() % 22; break;
    case AgeGroup::Adult: m_age = 41 + rand() % 25; break;
    case AgeGroup::Elderly: m_age = 65 + rand() % 25; break;
    }
    m_vulnerability = calculateAgeVulnerability();
}

void Person::setPosition(float x, float y) { m_x = x; m_y = y; }
void Person::move(float deltaX, float deltaY) { m_x += deltaX; m_y += deltaY; }

void Person::expose(int currentDay)
{
    if (!isHealthy()) return;
    if (m_hasImmunity) return;
    m_status = InfectionStatus::Infected;
    m_dayInfected = currentDay;
    m_daysSinceInfection = 0;
}

void Person::infect(int currentDay)
{
    m_status = InfectionStatus::Infected;
    m_dayInfected = currentDay;
    m_daysSinceInfection = 0;
}

void Person::recover(int currentDay)
{
    m_status = InfectionStatus::Immune;
    int duration = 180;
    m_hasImmunity = true;
    m_immunityExpirationDay = currentDay + duration;
}

void Person::die(int currentDay)
{
    m_status = InfectionStatus::Dead;
}

void Person::gainImmunity(int durationDays, int currentDay)
{
    m_hasImmunity = true;
    m_immunityExpirationDay = currentDay + durationDays;
    m_status = InfectionStatus::Immune;
}

void Person::update(int currentDay)
{
    updateInfectionProgression(currentDay);
    updateImmunity(currentDay);
}

void Person::updateInfectionProgression(int currentDay)
{
    if (m_status != InfectionStatus::Infected) return;

    m_daysSinceInfection = currentDay - m_dayInfected;

    if (m_daysSinceInfection >= m_recoveryPeriod) {
        float deathChance = m_vulnerability * 0.01f; // базовый шанс
        int threshold = static_cast<int>(deathChance * 10000.0f);
        if ((rand() % 10000) < threshold) {
            die(currentDay);
        } else {
            recover(currentDay);
        }
    }
}

void Person::updateImmunity(int currentDay)
{
    if (m_hasImmunity && m_immunityExpirationDay > 0) {
        if (currentDay >= m_immunityExpirationDay) {
            m_hasImmunity = false;
            if (m_status == InfectionStatus::Immune) m_status = InfectionStatus::Healthy;
        }
    }
}

float Person::calculateAgeVulnerability() const
{
    switch (m_ageGroup) {
    case AgeGroup::Infant: return 1.2f;
    case AgeGroup::Child: return 0.7f;
    case AgeGroup::YoungAdult: return 1.0f;
    case AgeGroup::Adult: return 1.3f;
    case AgeGroup::Elderly: return 2.5f;
    default: return 1.0f;
    }
}

void Person::addConnection(std::shared_ptr<Person> person, float strength)
{
    for (const auto& pr : m_connections) if (pr.first->getId() == person->getId()) return;
    m_connections.push_back({ person, strength });
}

void Person::removeConnection(int personId)
{
    m_connections.erase(
        std::remove_if(m_connections.begin(), m_connections.end(),
            [personId](const auto& p) { return p.first->getId() == personId; }),
        m_connections.end());
}

float Person::getInfectionProbability(float baseTransmissionRate) const
{
    float probability = baseTransmissionRate;
    probability *= m_vulnerability;
    if (m_wearingMask) probability *= 0.4f;
    if (m_quarantined) probability *= 0.2f;
    probability *= m_socialActivity;
    return std::min(probability, 1.0f);
}