#pragma once
#include <string>
#include <vector>
#include <random>

enum class VirusType { RNA, DNA, Retrovirus };
enum class VirusFamily { Coronaviridae, Orthomyxoviridae, Filoviridae, Flaviviridae, Other };
enum class TransmissionMode { Airborne, Contact, Surface, Water, Food, Vector };

struct MutationParams {
    bool enabled = true;
    int frequencyDays = 30;
    float majorMutationChance = 0.1f;
    bool canChangeTransmission = true;
    bool canChangeMortality = true;
    bool canBypassImmunity = true;
};

class Virus {
public:
    Virus(const std::string& name = "Unknown");

    void setR0(float r0) { m_R0 = r0; }
    float getR0() const { return m_R0; }

    void setBeta(float beta) { m_beta = beta; }
    float getBeta() const { return m_beta; }

    void setMortalityRate(float rate) { m_mortalityRate = rate; }
    float getMortalityRate() const { return m_mortalityRate; }

    void setTreatmentEffectiveness(float t) { m_treatmentEffectiveness = t; }
    float getTreatmentEffectiveness() const { return m_treatmentEffectiveness; }

    void setCrossImmunity(float v) { m_crossImmunity = v; }
    float getCrossImmunity() const { return m_crossImmunity; }

    void setMaternalImmunity(int months) { m_maternalImmunity = months; }
    int getMaternalImmunity() const { return m_maternalImmunity; }

    void setIncubationPeriod(int d) { m_incubationPeriod = d; }
    int getIncubationPeriod() const { return m_incubationPeriod; }

    void setRecoveryPeriod(int d) { m_recoveryPeriod = d; }
    int getRecoveryPeriod() const { return m_recoveryPeriod; }

    void setAgeVulnerability(int ageGroup, float vulnerability);
    float getAgeVulnerability(int ageGroup) const;

    void enableTransmissionMode(TransmissionMode mode, float effectiveness);
    void disableTransmissionMode(TransmissionMode mode);
    bool isTransmissionModeEnabled(TransmissionMode mode) const;
    float getTransmissionEffectiveness(TransmissionMode mode) const;

    float getEffectiveTransmissionRate(float temperature, float humidity) const;

    void mutate(int currentDay);
    bool shouldMutate(int currentDay) const;

    static Virus createCOVID19();
    static Virus createH1N1();
    static Virus createEbola();
    static Virus createSARS();
    static Virus createZika();

    std::string serialize() const;

private:
    std::string m_name;
    float m_R0;
    float m_beta;
    float m_mortalityRate;
    float m_treatmentEffectiveness;
    int m_incubationPeriod;
    int m_recoveryPeriod;
    float m_crossImmunity;
    int m_maternalImmunity;

    std::vector<std::pair<TransmissionMode, float>> m_transmissionModes;

    float m_optimalTemperature;
    float m_optimalHumidity;

    std::vector<float> m_ageVulnerability;

    MutationParams m_mutationParams;
    mutable std::mt19937 m_rng;
    int m_strainNumber;
    int m_lastMutationDay;

    void applyMutation();
};