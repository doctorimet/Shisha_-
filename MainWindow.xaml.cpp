#include "pch.h"
#include "MainWindow.xaml.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif
#include "WorldCreator.xaml.h"
#include "MainMenu.xaml.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Shapes;
using namespace Microsoft::UI::Xaml::Media;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Dispatching;

namespace winrt::VirusSimulator::implementation
{
    MainWindow::MainWindow()
        : m_isRunning(false)
        , m_currentSpeed(1)
    {
        InitializeComponent();
    }

    void MainWindow::InitializeSimulation(const WorldParameters& worldParams, const Virus& virus)
    {
        m_simulation = std::make_unique<Simulation>();
        m_simulation->initialize(worldParams, virus);

        auto queue = DispatcherQueue();
        m_timer = queue.CreateTimer();
        m_timer.Interval(std::chrono::milliseconds(1000));
        m_timer.Tick([this](auto&&, auto&&) { OnTimerTick(); });

        m_currentSpeed = m_simulation ? m_simulation->getSpeed() : 1;
        UpdateUI();
    }

    void MainWindow::PlayPauseButton_Click(IInspectable const&, RoutedEventArgs const&)
    {
        if (m_isRunning) StopSimulationLoop(); else StartSimulationLoop();
    }

    void MainWindow::SpeedButton_Click(IInspectable const& sender, RoutedEventArgs const&)
    {
        try {
            auto button = sender.as<Button>();
            int tag = m_currentSpeed;
            bool parsed = false;
            try { tag = unbox_value<int>(button.Tag()); parsed = true; }
            catch (...) {
                try {
                    auto s = unbox_value<hstring>(button.Tag());
                    long v = std::wcstol(s.c_str(), nullptr, 10);
                    if (v != 0 || s == L"0") { tag = static_cast<int>(v); parsed = true; }
                } catch (...) {}
            }
            if (!parsed) {
                if (auto intRef = button.Tag().try_as<winrt::Windows::Foundation::IReference<int>>()) {
                    tag = intRef.Value(); parsed = true;
                }
            }
            tag = (std::max)(1, (std::min)(3, tag));
            m_currentSpeed = tag;
            if (m_simulation) { try { m_simulation->setSpeed(tag); } catch (...) {} }
            auto setBg = [](Button const& b, bool active) {
                b.Background(active ? SolidColorBrush(Microsoft::UI::Colors::LightBlue()) : SolidColorBrush(Microsoft::UI::Colors::Transparent()));
            };
            setBg(Speed1Button(), tag == 1);
            setBg(Speed2Button(), tag == 2);
            setBg(Speed3Button(), tag == 3);
        } catch (...) {}
    }

    void MainWindow::NewSimulation_Click(IInspectable const&, RoutedEventArgs const&)
    {
        try {
            auto worldCreator = make<WorldCreator>();
            worldCreator.as<Window>().Activate();
            auto root = this->Content().try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
            if (root && root.DispatcherQueue()) root.DispatcherQueue().TryEnqueue([self = this]() { try { self->Close(); } catch(...){} });
            else try { this->Close(); } catch(...) {}
        } catch (...) { OutputDebugStringW(L"NewSimulation_Click failed\n"); }
    }

    void MainWindow::ExportData_Click(IInspectable const&, RoutedEventArgs const&)
    {
        if (!m_simulation) return;
        try {
            auto csv = m_simulation->exportToCSV();
            OutputDebugStringW(L"Export completed\n");
        } catch (...) { OutputDebugStringW(L"Export failed\n"); }
    }

    void MainWindow::ExitToMainMenu_Click(IInspectable const&, RoutedEventArgs const&)
    {
        try {
            auto mainMenu = make<MainMenu>();
            mainMenu.as<Window>().Activate();
            auto root = this->Content().try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
            if (root && root.DispatcherQueue()) root.DispatcherQueue().TryEnqueue([self = this]() { try { self->Close(); } catch(...){} });
            else try { this->Close(); } catch(...) {}
        } catch (...) { OutputDebugStringW(L"ExitToMainMenu_Click failed\n"); }
    }

    void MainWindow::StartSimulationLoop()
    {
        if (!m_simulation) return;
        m_isRunning = true;
        m_simulation->start();
        m_timer.Start();
        PlayPauseButton().Content(box_value(L"⏸"));
    }

    void MainWindow::StopSimulationLoop()
    {
        if (!m_simulation) return;
        m_isRunning = false;
        m_simulation->pause();
        m_timer.Stop();
        PlayPauseButton().Content(box_value(L"▶"));
    }

    void MainWindow::OnTimerTick()
    {
        if (!m_isRunning || !m_simulation) return;
        try {
            int steps = std::max(1, m_currentSpeed);
            m_simulation->stepN(steps);
            UpdateUI();
        } catch (...) { OutputDebugStringW(L"OnTimerTick exception\n"); }
    }

    void MainWindow::UpdateUI()
    {
        UpdateStats();
        RenderMap();
    }

    void MainWindow::UpdateStats()
    {
        if (!m_simulation) return;
        auto stats = m_simulation->getCurrentStats();
        DateText().Text(to_hstring(m_simulation->getCurrentDate()));
        HealthyText().Text(to_hstring(stats.healthyCount));
        InfectedText().Text(to_hstring(stats.infectedCount));
        ImmuneText().Text(to_hstring(stats.immuneCount));
        DeadText().Text(to_hstring(stats.deadCount));
    }

    void MainWindow::RenderMap()
    {
        auto canvas = MapCanvas();
        canvas.Children().Clear();
        if (!m_simulation) return;
        auto& graph = m_simulation->getPopulationGraph();
        const auto& people = graph.getAllPeople();
        float width = static_cast<float>(canvas.ActualWidth());
        float height = static_cast<float>(canvas.ActualHeight());
        if (width <= 0 || height <= 0) return;

        float scaleX = width / m_simulation->getWorldParams().width;
        float scaleY = height / m_simulation->getWorldParams().height;

        // Soft side fades
        try {
            auto makeFade = [&](bool left) {
                winrt::Microsoft::UI::Xaml::Shapes::Rectangle r;
                r.Width(60.0);
                r.Height(height);

                winrt::Microsoft::UI::Xaml::Media::LinearGradientBrush brush;
                brush.StartPoint(Windows::Foundation::Point{ left ? 0.0f : 1.0f, 0.0f });
                brush.EndPoint(Windows::Foundation::Point{ left ? 1.0f : 0.0f, 0.0f });

                winrt::Microsoft::UI::Xaml::Media::GradientStopCollection stops;
                winrt::Microsoft::UI::Xaml::Media::GradientStop gs1; Windows::UI::Color c1 = Microsoft::UI::Colors::Black(); c1.A = 200; gs1.Color(c1); gs1.Offset(0.0f);
                winrt::Microsoft::UI::Xaml::Media::GradientStop gs2; Windows::UI::Color c2 = Microsoft::UI::Colors::Black(); c2.A = 0; gs2.Color(c2); gs2.Offset(1.0f);
                stops.Append(gs1); stops.Append(gs2);
                brush.GradientStops(stops);
                r.Fill(brush);
                Canvas::SetLeft(r, left ? 0.0 : (width - r.Width()));
                Canvas::SetTop(r, 0.0);
                return r;
            };

            auto leftFade = makeFade(true);
            auto rightFade = makeFade(false);

            // subtle border
            winrt::Microsoft::UI::Xaml::Shapes::Rectangle border;
            border.Width(width);
            border.Height(height);
            border.RadiusX(8.0);
            border.RadiusY(8.0);
            border.Fill(SolidColorBrush(Microsoft::UI::Colors::Transparent()));
            auto strokeCol = Microsoft::UI::Colors::White(); strokeCol.A = 30; // faint
            border.Stroke(SolidColorBrush(strokeCol));
            border.StrokeThickness(2.0);
            Canvas::SetLeft(border, 0.0);
            Canvas::SetTop(border, 0.0);

            // append background elements first
            canvas.Children().Append(leftFade);
            canvas.Children().Append(rightFade);
            canvas.Children().Append(border);
        } catch (...) {}

        for (const auto& p : people) {
            if (!p) continue;
            auto status = p->getStatus();
            float x = p->getX() * scaleX;
            float y = p->getY() * scaleY;

            auto dot = winrt::Microsoft::UI::Xaml::Shapes::Ellipse();
            dot.Width(5.0);
            dot.Height(5.0);

            Windows::UI::Color color = Microsoft::UI::Colors::Gray();
            switch (status) {
            case InfectionStatus::Healthy: color = Microsoft::UI::Colors::Green(); break;
            case InfectionStatus::Infected: color = Microsoft::UI::Colors::Red(); dot.Width(6.0); dot.Height(6.0); break;
            case InfectionStatus::Immune: color = Microsoft::UI::Colors::Blue(); break;
            case InfectionStatus::Dead: color = Microsoft::UI::Colors::DarkGray(); break;
            default: color = Microsoft::UI::Colors::Gray(); break;
            }

            dot.Fill(SolidColorBrush(color));
            Canvas::SetLeft(dot, x);
            Canvas::SetTop(dot, y);
            canvas.Children().Append(dot);
        }
    }
}   