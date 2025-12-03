#pragma once
#include "WorldCreator.g.h"
#include "Simulation.h"
#include "Virus.h"

namespace winrt::VirusSimulator::implementation
{
    struct WorldCreator : WorldCreatorT<WorldCreator>
    {
        WorldCreator();

        void StartSimulation_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);
        void BackToMenu_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        WorldParameters m_worldParams;

        void InitializeDefaultValues();
        void CollectParamsFromUI();
        Virus GetSelectedVirus();
    };
}

namespace winrt::VirusSimulator::factory_implementation
{
    struct WorldCreator : WorldCreatorT<WorldCreator, implementation::WorldCreator>
    {
    };
}