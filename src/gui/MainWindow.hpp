#pragma once
/**
 * @file MainWindow.hpp
 * @brief Main window for MCCOutlet GUI application
 */

#include <mccoutlet/Device.hpp>
#include <mccoutlet/Config.hpp>

#include <QMainWindow>
#include <memory>
#include <optional>

namespace Ui {
class MainWindow;
}

namespace mccoutlet {
class StreamThread;
}

struct GuiLaunchOptions {
    QString config_file;
    std::optional<mccoutlet::AppConfig> overrides;
    std::optional<std::string> device_name;
    bool autostart = false;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(const GuiLaunchOptions& options = GuiLaunchOptions{}, QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onLinkButtonClicked();
    void onRefreshDevices();
    void onDeviceChanged(int index);
    void onLoadConfig();
    void onSaveConfig();
    void onAbout();

private:
    void loadConfig(const QString& filename);
    void saveConfig(const QString& filename);
    void refreshDeviceList();
    QString findDefaultConfigFile();
    void updateStatus(const QString& message, bool is_error);
    void setStreaming(bool streaming);
    void applyOverrides(const GuiLaunchOptions& options);

    std::unique_ptr<Ui::MainWindow> ui_;
    std::unique_ptr<mccoutlet::StreamThread> stream_;
    QString last_config_path_;
    mccoutlet::DeviceCapabilities current_caps_;
};
