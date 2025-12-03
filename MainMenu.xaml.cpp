#include "pch.h"
#include "MainMenu.xaml.h"
#if __has_include("MainMenu.g.cpp")
#include "MainMenu.g.cpp"
#endif

#include "WorldCreator.xaml.h"
#include "MainWindow.xaml.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Dispatching;

namespace winrt::VirusSimulator::implementation
{
    MainMenu::MainMenu()
    {
        InitializeComponent();
    }

    void MainMenu::StartSimulation_Click(IInspectable const&, RoutedEventArgs const&)
    {
        try
        {
            auto worldCreator = make<WorldCreator>();
            try
            {
                worldCreator.as<Window>().Activate();
            }
            catch (winrt::hresult_error const& e)
            {
                wchar_t buf[256];
                swprintf_s(buf, L"WorldCreator Activate failed: 0x%08X - %ls\n",
                    static_cast<unsigned>(e.code()), e.message().c_str());
                OutputDebugStringW(buf);
            }

            auto root = this->Content().try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
            if (root && root.DispatcherQueue())
            {
                auto dq = root.DispatcherQueue();
                dq.TryEnqueue([this]() {
                    try { this->Close(); }
                    catch (...) {}
                    });
            }
            else
            {
                try { this->Close(); }
                catch (...) {}
            }
        }
        catch (...) {
            OutputDebugStringW(L"StartSimulation_Click: unknown exception\n");
        }
    }

    void MainMenu::QuickStart_Click(IInspectable const&, RoutedEventArgs const&)
    {
        try
        {
            // Создаем параметры по умолчанию
            WorldParameters params;
            params.width = 1000.0f;
            params.height = 800.0f;
            params.population = 1000;
            params.numCities = 5;
            params.avgTemperature = 15.0f;
            params.humidity = 60.0f;
            params.seasonality = true;
            params.healthcareLevel = 2;
            params.avgFamilySize = 3;
            params.socialActivity = 65.0f;

            Virus virus = Virus::createCOVID19();

            auto mainWindow = make<MainWindow>();
            mainWindow.as<MainWindow>()->InitializeSimulation(params, virus);

            try
            {
                mainWindow.as<Window>().Activate();
            }
            catch (winrt::hresult_error const& e)
            {
                wchar_t buf[256];
                swprintf_s(buf, L"MainWindow Activate failed: 0x%08X - %ls\n",
                    static_cast<unsigned>(e.code()), e.message().c_str());
                OutputDebugStringW(buf);
            }

            auto root = this->Content().try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
            if (root && root.DispatcherQueue())
            {
                auto dq = root.DispatcherQueue();
                dq.TryEnqueue([this]() {
                    try { this->Close(); }
                    catch (...) {}
                    });
            }
            else
            {
                try { this->Close(); }
                catch (...) {}
            }
        }
        catch (...) {
            OutputDebugStringW(L"QuickStart_Click: unknown exception\n");
        }
    }
}