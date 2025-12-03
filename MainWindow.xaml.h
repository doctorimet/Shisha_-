#pragma once

#include "MainWindow.g.h"
#include "Simulation.h"
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <memory>

namespace winrt::VirusSimulator::implementation
{
    struct MainWindow : MainWindowT<MainWindow>
    {
        MainWindow();

        // UI handlers
        void PlayPauseButton_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);
        void SpeedButton_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);
        void NewSimulation_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);
        void ExportData_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);
        void ExitToMainMenu_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void InitializeSimulation(const WorldParameters& worldParams, const Virus& virus);

    private:
        std::unique_ptr<Simulation> m_simulation;
        winrt::Microsoft::UI::Dispatching::DispatcherQueueTimer m_timer{ nullptr };
        bool m_isRunning;
        int m_currentSpeed;

        void StartSimulationLoop();
        void StopSimulationLoop();
        void OnTimerTick();

        void UpdateUI();
        void UpdateStats();
        void RenderMap();
        void RenderChart();
    };
}

namespace winrt::VirusSimulator::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}