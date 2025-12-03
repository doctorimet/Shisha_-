#include "pch.h"
#include "Virus.h"
#include <algorithm>
#include <sstream>
#include <cmath>

Virus::Virus(const std::string& name)
    : m_name(name), m_R0(2.0f), m_beta(0.03f), m_mortalityRate(1.0f), m_treatmentEffectiveness(0.0f),
      m_incubationPeriod(5), m_recoveryPeriod(14), m_crossImmunity(0.0f), m_maternalImmunity(0),
      m_optimalTemperature(20.0f), m_optimalHumidity(50.0f), m_ageVulnerability(5, 1.0f),
      m_mutationParams(), m_rng(static_cast<unsigned int>(std::time(nullptr))), m_strainNumber(1), m_lastMutationDay(0)
{
}

void Virus::setAgeVulnerability(int ageGroup, float vulnerability) {
    if (ageGroup >= 0 && ageGroup < static_cast<int>(m_ageVulnerability.size())) m_ageVulnerability[ageGroup] = vulnerability;
}

float Virus::getAgeVulnerability(int ageGroup) const {
    if (ageGroup >= 0 && ageGroup < static_cast<int>(m_ageVulnerability.size())) return m_ageVulnerability[ageGroup];
    return 1.0f;
}

void Virus::enableTransmissionMode(TransmissionMode mode, float effectiveness) {
    for (auto &p : m_transmissionModes) if (p.first == mode) { p.second = effectiveness; return; }
    m_transmissionModes.emplace_back(mode, effectiveness);
}

void Virus::disableTransmissionMode(TransmissionMode mode) {
    m_transmissionModes.erase(std::remove_if(m_transmissionModes.begin(), m_transmissionModes.end(),
        [mode](const std::pair<TransmissionMode, float>& p){ return p.first == mode; }), m_transmissionModes.end());
}

bool Virus::isTransmissionModeEnabled(TransmissionMode mode) const {
    for (auto &p : m_transmissionModes) if (p.first == mode) return true;
    return false;
}

float Virus::getTransmissionEffectiveness(TransmissionMode mode) const {
    for (auto &p : m_transmissionModes) if (p.first == mode) return p.second;
    return 0.0f;
}

float Virus::getEffectiveTransmissionRate(float temperature, float humidity) const {
    // simple modifiers
    float tempFactor = 1.0f - std::min(1.0f, std::abs(temperature - m_optimalTemperature) / 40.0f);
    float humFactor = 1.0f - std::min(1.0f, std::abs(humidity - m_optimalHumidity) / 100.0f);
    return m_beta * tempFactor * humFactor;
}

bool Virus::shouldMutate(int currentDay) const {
    if (!m_mutationParams.enabled) return false;
    return (currentDay - m_lastMutationDay) >= m_mutationParams.frequencyDays;
}

void Virus::mutate(int currentDay) {
    if (!m_mutationParams.enabled) return;
    m_lastMutationDay = currentDay;
    ++m_strainNumber;
    // small random tweak
    std::uniform_real_distribution<float> d(-0.05f, 0.05f);
    if (m_mutationParams.canChangeTransmission) m_beta = std::max(0.0001f, m_beta * (1.0f + d(m_rng)));
    if (m_mutationParams.canChangeMortality) m_mortalityRate = std::max(0.0f, m_mortalityRate * (1.0f + d(m_rng)));
}

Virus Virus::createCOVID19() {
    Virus v("COVID-19 (SARS-CoV-2)");
    v.m_R0 = 2.5f;
    v.m_beta = 0.03f;
    v.m_mortalityRate = 1.0f;
    v.m_incubationPeriod = 5;
    v.m_recoveryPeriod = 14;
    v.m_optimalTemperature = 20.0f;
    v.m_optimalHumidity = 50.0f;
    v.enableTransmissionMode(TransmissionMode::Airborne, 80.0f);
    v.enableTransmissionMode(TransmissionMode::Contact, 60.0f);
    return v;
}

Virus Virus::createH1N1() {
    Virus v("H1N1 Influenza");
    v.m_R0 = 1.4f;
    v.m_beta = 0.025f;
    v.m_mortalityRate = 0.5f;
    v.m_incubationPeriod = 2;
    v.m_recoveryPeriod = 10;
    v.m_optimalTemperature = 5.0f;
    v.m_optimalHumidity = 30.0f;
    v.enableTransmissionMode(TransmissionMode::Airborne, 85.0f);
    return v;
}

Virus Virus::createEbola() {
    Virus v("Ebola");
    v.m_R0 = 2.0f;
    v.m_beta = 0.15f;
    v.m_mortalityRate = 50.0f;
    v.m_incubationPeriod = 10;
    v.m_recoveryPeriod = 21;
    v.enableTransmissionMode(TransmissionMode::Contact, 90.0f);
    return v;
}

Virus Virus::createSARS() {
    Virus v("SARS-CoV");
    v.m_R0 = 3.0f;
    v.m_beta = 0.04f;
    v.m_mortalityRate = 9.6f;
    return v;
}

Virus Virus::createZika() {
    Virus v("Zika Virus");
    v.m_R0 = 2.0f;
    v.m_beta = 0.02f;
    v.m_mortalityRate = 0.1f;
    v.enableTransmissionMode(TransmissionMode::Vector, 95.0f);
    return v;
}

std::string Virus::serialize() const {
    std::ostringstream oss;
    oss << m_name << ";" << m_R0 << ";" << m_beta << ";" << m_mortalityRate;
    return oss.str();
}

void Virus::applyMutation() {}