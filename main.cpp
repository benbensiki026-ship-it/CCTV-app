#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <thread>
#include <chrono>

struct Camera {
    std::string name;
    std::string rtsp_url;
    std::string username;
    std::string password;
    std::string ip_address;
    int port;
    
    Camera(const std::string& n, const std::string& ip, int p, 
           const std::string& user, const std::string& pass)
        : name(n), ip_address(ip), port(p), username(user), password(pass) {
        // Construct RTSP URL
        rtsp_url = "rtsp://" + username + ":" + password + "@" + ip_address + ":" + std::to_string(port) + "/stream";
    }
    
    void displayInfo() const {
        std::cout << "Camera: " << name << "\n"
                  << "  IP: " << ip_address << ":" << port << "\n"
                  << "  RTSP URL: rtsp://" << username << ":****@" << ip_address << ":" << port << "/stream\n";
    }
};

class CCTVManager {
private:
    std::vector<Camera> cameras;
    
public:
    void addCamera(const Camera& cam) {
        cameras.push_back(cam);
        std::cout << "Camera '" << cam.name << "' added successfully!\n";
    }
    
    void listCameras() const {
        if (cameras.empty()) {
            std::cout << "No cameras configured.\n";
            return;
        }
        
        std::cout << "\n=== Configured Cameras ===\n";
        for (size_t i = 0; i < cameras.size(); ++i) {
            std::cout << "[" << i + 1 << "] ";
            cameras[i].displayInfo();
            std::cout << "\n";
        }
    }
    
    void connectToCamera(int index) {
        if (index < 0 || index >= static_cast<int>(cameras.size())) {
            std::cout << "Invalid camera index!\n";
            return;
        }
        
        const Camera& cam = cameras[index];
        std::cout << "\nConnecting to " << cam.name << "...\n";
        std::cout << "RTSP Stream URL: " << cam.rtsp_url << "\n";
        std::cout << "\nTo view this stream, use a media player like VLC or FFmpeg:\n";
        std::cout << "  VLC: vlc " << cam.rtsp_url << "\n";
        std::cout << "  FFmpeg: ffplay " << cam.rtsp_url << "\n";
        std::cout << "  FFmpeg (save): ffmpeg -i " << cam.rtsp_url << " -c copy output.mp4\n";
    }
    
    void saveConfiguration(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cout << "Error: Could not open file for writing!\n";
            return;
        }
        
        file << cameras.size() << "\n";
        for (const auto& cam : cameras) {
            file << cam.name << "\n"
                 << cam.ip_address << "\n"
                 << cam.port << "\n"
                 << cam.username << "\n"
                 << cam.password << "\n";
        }
        
        file.close();
        std::cout << "Configuration saved to " << filename << "\n";
    }
    
    void loadConfiguration(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cout << "No configuration file found. Starting fresh.\n";
            return;
        }
        
        int count;
        file >> count;
        file.ignore(); // consume newline
        
        cameras.clear();
        for (int i = 0; i < count; ++i) {
            std::string name, ip, user, pass;
            int port;
            
            std::getline(file, name);
            std::getline(file, ip);
            file >> port;
            file.ignore();
            std::getline(file, user);
            std::getline(file, pass);
            
            cameras.emplace_back(name, ip, port, user, pass);
        }
        
        file.close();
        std::cout << "Loaded " << cameras.size() << " camera(s) from configuration.\n";
    }
    
    void viewAllStreams() {
        std::cout << "\n=== All Camera Streams ===\n";
        for (size_t i = 0; i < cameras.size(); ++i) {
            std::cout << "[" << i + 1 << "] " << cameras[i].name << ": " << cameras[i].rtsp_url << "\n";
        }
        std::cout << "\nUse VLC or FFmpeg to view multiple streams simultaneously.\n";
    }
};

void displayMenu() {
    std::cout << "\n========== CCTV Viewer App ==========\n";
    std::cout << "1. Add Camera\n";
    std::cout << "2. List Cameras\n";
    std::cout << "3. Connect to Camera\n";
    std::cout << "4. View All Streams\n";
    std::cout << "5. Save Configuration\n";
    std::cout << "6. Load Configuration\n";
    std::cout << "7. Exit\n";
    std::cout << "====================================\n";
    std::cout << "Enter choice: ";
}

int main() {
    CCTVManager manager;
    
    // Try to load existing configuration
    manager.loadConfiguration("cctv_config.txt");
    
    std::cout << "Welcome to CCTV Viewer App!\n";
    std::cout << "This app helps you connect to YOUR OWN CCTV cameras.\n";
    
    int choice;
    while (true) {
        displayMenu();
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {
                std::string name, ip, username, password;
                int port;
                
                std::cout << "Enter camera name: ";
                std::getline(std::cin, name);
                
                std::cout << "Enter IP address: ";
                std::getline(std::cin, ip);
                
                std::cout << "Enter port (default 554): ";
                std::cin >> port;
                std::cin.ignore();
                
                std::cout << "Enter username: ";
                std::getline(std::cin, username);
                
                std::cout << "Enter password: ";
                std::getline(std::cin, password);
                
                Camera cam(name, ip, port, username, password);
                manager.addCamera(cam);
                break;
            }
            case 2:
                manager.listCameras();
                break;
            case 3: {
                int index;
                std::cout << "Enter camera number: ";
                std::cin >> index;
                manager.connectToCamera(index - 1);
                break;
            }
            case 4:
                manager.viewAllStreams();
                break;
            case 5:
                manager.saveConfiguration("cctv_config.txt");
                break;
            case 6:
                manager.loadConfiguration("cctv_config.txt");
                break;
            case 7:
                std::cout << "Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice!\n";
        }
    }
    
    return 0;
}
