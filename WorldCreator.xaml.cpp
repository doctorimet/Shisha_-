#include "pch.h"
#include "WorldCreator.xaml.h"
#if __has_include("WorldCreator.g.cpp")
#include "WorldCreator.g.cpp"
#endif
#include "MainWindow.xaml.h"
#include "MainMenu.xaml.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;

namespace winrt::VirusSimulator::implementation
{
    WorldCreator::WorldCreator()
    {
        InitializeComponent();
        InitializeDefaultValues();
    }

    void WorldCreator::InitializeDefaultValues()
    {
        m_worldParams.width = 1000.0f;
        m_worldParams.height = 800.0f;
        m_worldParams.population = 1000;
        m_worldParams.numCities = 5;
        m_worldParams.avgTemperature = 15.0f;
        m_worldParams.humidity = 60.0f;
        m_worldParams.seasonality = true;
        m_worldParams.healthcareLevel = 2;
        m_worldParams.publicTransport = true;
        m_worldParams.internationalConnections = true;
        m_worldParams.avgFamilySize = 3;
        m_worldParams.socialActivity = 65.0f;
        m_worldParams.startDate = std::time(nullptr);
    }

    void WorldCreator::StartSimulation_Click(IInspectable const&, RoutedEventArgs const&)
    {
        CollectParamsFromUI();
        Virus selectedVirus = GetSelectedVirus();

        try {
            auto mainWindow = make<MainWindow>();
            mainWindow.as<MainWindow>()->InitializeSimulation(m_worldParams, selectedVirus);

            try {
                mainWindow.as<Window>().Activate();
            }
            catch (winrt::hresult_error const& e) {
                wchar_t buf[256];
                swprintf_s(buf, L"MainWindow Activate failed: 0x%08X - %ls\n",
                    static_cast<unsigned>(e.code()), e.message().c_str());
                OutputDebugStringW(buf);
            }

            auto root = this->Content().try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
            if (root && root.DispatcherQueue()) {
                root.DispatcherQueue().TryEnqueue([this]() {
                    try { this->Close(); }
                    catch (...) {}
                    });
            }
            else {
                try { this->Close(); }
                catch (...) {}
            }
        }
        catch (...) {
            OutputDebugStringW(L"StartSimulation_Click failed\n");
        }
    }

    void WorldCreator::BackToMenu_Click(IInspectable const&, RoutedEventArgs const&)
    {
        try {
            auto mainMenu = make<MainMenu>();
            mainMenu.as<Window>().Activate();

            auto root = this->Content().try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
            if (root && root.DispatcherQueue()) {
                root.DispatcherQueue().TryEnqueue([this]() {
                    try { this->Close(); }
                    catch (...) {}
                    });
            }
            else {
                try { this->Close(); }
                catch (...) {}
            }
        }
        catch (...) {
            OutputDebugStringW(L"BackToMenu_Click failed\n");
        }
    }

    void WorldCreator::CollectParamsFromUI()
    {
        m_worldParams.population = static_cast<int>(PopulationBox().Value());
        m_worldParams.numCities = static_cast<int>(CitiesBox().Value());
        m_worldParams.avgTemperature = static_cast<float>(TemperatureBox().Value());
        m_worldParams.humidity = static_cast<float>(HumidityBox().Value());
        m_worldParams.seasonality = SeasonalitySwitch().IsOn();
        m_worldParams.healthcareLevel = MedicineCombo().SelectedIndex();

        auto ptCheck = PublicTransportCheck().IsChecked();
        m_worldParams.publicTransport = ptCheck ? ptCheck.Value() : false;

        auto intCheck = InternationalCheck().IsChecked();
        m_worldParams.internationalConnections = intCheck ? intCheck.Value() : false;

        m_worldParams.avgFamilySize = static_cast<int>(FamilySizeBox().Value());
        m_worldParams.socialActivity = static_cast<float>(SocialActivitySlider().Value());
    }

    Virus WorldCreator::GetSelectedVirus()
    {
        auto covidChecked = CovidRadio().IsChecked();
        Virus virus;
        if (covidChecked && covidChecked.Value()) {
            virus = Virus::createCOVID19();
        }
        else {
            auto ebolaChecked = EbolaRadio().IsChecked();
            if (ebolaChecked && ebolaChecked.Value()) {
                virus = Virus::createEbola();
            }
            else {
                auto h1n1Checked = H1N1Radio().IsChecked();
                if (h1n1Checked && h1n1Checked.Value()) {
                    virus = Virus::createH1N1();
                }
                else {
                    virus = Virus::createCOVID19();
                }
            }
        }

        // Read sliders (displayed values)
        float displayedInfectivity = 0.0f;
        float displayedMortality = 0.0f;
        float displayedTreatment = 0.0f;
        try {
            displayedInfectivity = static_cast<float>(InfectivitySlider().Value());
            displayedMortality = static_cast<float>(MortalitySlider().Value());
            displayedTreatment = static_cast<float>(TreatmentSlider().Value());
        }
        catch (...) {}

        // Map displayed infectivity to internal multiplier (example mapping)
        // Two anchor points: displayed 30 -> internal 50, displayed 100 -> internal 140
        float internalInfectivityPercent = 11.428571f + 1.2857142f * displayedInfectivity; // linear mapping
        float infectivityMultiplier = internalInfectivityPercent / 100.0f;
        virus.setBeta(virus.getBeta() * infectivityMultiplier);

        // Map mortality: displayed value reduced and adjusted by healthcare
        float baseMort = virus.getMortalityRate(); // percent
        float internalMort = baseMort + displayedMortality * 0.05f; // displayed 20 -> +1
        float healthcareLevel = static_cast<float>(m_worldParams.healthcareLevel);
        float healthcareFactor = std::max(0.2f, 1.0f - 0.2f * healthcareLevel); // higher healthcare reduces mortality
        internalMort *= healthcareFactor;
        virus.setMortalityRate(internalMort);

        // Map treatment chance: scale down and boost with healthcare
        float treatmentBase = 0.5f + displayedTreatment * 0.125f; // displayed20 -> ~3%
        float treatmentBoost = 1.0f + 0.25f * healthcareLevel;
        float internalTreatment = treatmentBase * treatmentBoost;
        virus.setTreatmentEffectiveness(internalTreatment);

        return virus;
    }
}