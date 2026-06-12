/**
 * @file main.cpp
 * @brief GUI entry point for MCCOutlet
 */

#include "MainWindow.hpp"

#include <QApplication>
#include <QFileInfo>
#include <QString>

#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>

namespace {

void printUsage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [options]\n"
              << "Options:\n"
              << "  -h, --help              Show help\n"
              << "  -c, --config FILE       Load configuration from FILE\n"
              << "  -n, --name NAME         Stream name\n"
              << "  -t, --type TYPE         Stream type\n"
              << "  -d, --device INDEX      Device index\n"
              << "  --device-name NAME      Select device by product name substring\n"
              << "  --low-chan N            Low channel\n"
              << "  --high-chan N           High channel\n"
              << "  -r, --rate RATE         Sample rate\n"
              << "  --range VALUE           Voltage range enum\n"
              << "  --raw                   Output raw integer ADC\n"
              << "  --autostart             Start streaming at launch\n";
}

std::optional<std::string> getEnv(const char* name) {
    const char* value = std::getenv(name);
    if (!value || !*value) return std::nullopt;
    return std::string(value);
}

} // namespace

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("MCCOutlet");
    app.setApplicationVersion("2.0.0");
    app.setOrganizationName("LabStreamingLayer");
    app.setOrganizationDomain("labstreaminglayer.org");

    GuiLaunchOptions options;
    mccoutlet::AppConfig env_cfg;
    bool any_override = false;

    if (auto v = getEnv("MCCOUTLET_CONFIG")) options.config_file = QString::fromStdString(*v);
    if (auto v = getEnv("MCCOUTLET_NAME")) { env_cfg.stream_name = *v; any_override = true; }
    if (auto v = getEnv("MCCOUTLET_TYPE")) { env_cfg.stream_type = *v; any_override = true; }
    if (auto v = getEnv("MCCOUTLET_DEVICE")) { env_cfg.device_index = std::stoi(*v); any_override = true; }
    if (auto v = getEnv("MCCOUTLET_DEVICE_NAME")) options.device_name = *v;
    if (auto v = getEnv("MCCOUTLET_LOW_CHAN")) { env_cfg.low_channel = std::stoi(*v); any_override = true; }
    if (auto v = getEnv("MCCOUTLET_HIGH_CHAN")) { env_cfg.high_channel = std::stoi(*v); any_override = true; }
    if (auto v = getEnv("MCCOUTLET_RATE")) { env_cfg.sample_rate = std::stod(*v); any_override = true; }
    if (auto v = getEnv("MCCOUTLET_RANGE")) { env_cfg.range = std::stoi(*v); any_override = true; }
    if (auto v = getEnv("MCCOUTLET_RAW")) { env_cfg.scaled = !(*v == "1" || *v == "true"); any_override = true; }
    if (auto v = getEnv("MCCOUTLET_AUTOSTART")) options.autostart = (*v == "1" || *v == "true");

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if ((arg == "-c" || arg == "--config") && i + 1 < argc) {
            options.config_file = QString::fromLocal8Bit(argv[++i]);
        } else if ((arg == "-n" || arg == "--name") && i + 1 < argc) {
            env_cfg.stream_name = argv[++i]; any_override = true;
        } else if ((arg == "-t" || arg == "--type") && i + 1 < argc) {
            env_cfg.stream_type = argv[++i]; any_override = true;
        } else if ((arg == "-d" || arg == "--device") && i + 1 < argc) {
            env_cfg.device_index = std::stoi(argv[++i]); any_override = true;
        } else if (arg == "--device-name" && i + 1 < argc) {
            options.device_name = argv[++i];
        } else if (arg == "--low-chan" && i + 1 < argc) {
            env_cfg.low_channel = std::stoi(argv[++i]); any_override = true;
        } else if (arg == "--high-chan" && i + 1 < argc) {
            env_cfg.high_channel = std::stoi(argv[++i]); any_override = true;
        } else if ((arg == "-r" || arg == "--rate") && i + 1 < argc) {
            env_cfg.sample_rate = std::stod(argv[++i]); any_override = true;
        } else if (arg == "--range" && i + 1 < argc) {
            env_cfg.range = std::stoi(argv[++i]); any_override = true;
        } else if (arg == "--raw") {
            env_cfg.scaled = false; any_override = true;
        } else if (arg == "--autostart") {
            options.autostart = true;
        } else if (arg.rfind("-", 0) == 0) {
            std::cerr << "Unknown option: " << arg << std::endl;
            printUsage(argv[0]);
            return 1;
        } else {
            options.config_file = QString::fromLocal8Bit(arg.c_str());
        }
    }

    if (any_override) options.overrides = env_cfg;

    MainWindow window(options);
    window.show();

    return app.exec();
}
