# CCTV Viewer App

A C++ application to connect to and manage YOUR OWN CCTV cameras.

## Features

- Add multiple cameras with RTSP connection details
- Store camera configurations
- Generate RTSP URLs for viewing streams
- Save/load camera settings
- Works with standard IP cameras that support RTSP protocol

## Requirements

- C++ compiler with C++17 support (g++, clang++)
- VLC Media Player or FFmpeg for viewing streams
- Your camera's IP address, port, username, and password

## Building the Application

### Option 1: Using Make
```bash
make
```

### Option 2: Using CMake
```bash
mkdir build
cd build
cmake ..
make
```

### Option 3: Direct Compilation
```bash
g++ -std=c++17 -pthread -o cctv_viewer main.cpp
```

## Running the Application

```bash
./cctv_viewer
```

## Usage

1. **Add Camera**: Enter your camera's details (name, IP, port, username, password)
2. **List Cameras**: View all configured cameras
3. **Connect to Camera**: Get the RTSP URL to view the stream
4. **Save Configuration**: Save your camera settings to a file
5. **Load Configuration**: Load previously saved settings

## Finding Your Camera Details

Most IP cameras use:
- **Port**: 554 (standard RTSP port) or 8554
- **Default credentials**: Check your camera's manual or label
- **IP Address**: Check your router's connected devices or use a network scanner

### Common Camera URLs
- Generic: `rtsp://username:password@IP:554/stream`
- Hikvision: `rtsp://username:password@IP:554/Streaming/Channels/101`
- Dahua: `rtsp://username:password@IP:554/cam/realmonitor?channel=1&subtype=0`
- Amcrest: `rtsp://username:password@IP:554/cam/realmonitor?channel=1&subtype=1`
- Reolink: `rtsp://username:password@IP:554/h264Preview_01_main`

## Viewing Streams

Once you get the RTSP URL from the app, use:

### VLC Media Player
```bash
vlc rtsp://username:password@192.168.1.100:554/stream
```

### FFmpeg/FFplay
```bash
ffplay rtsp://username:password@192.168.1.100:554/stream
```

### Record Stream
```bash
ffmpeg -i rtsp://username:password@192.168.1.100:554/stream -c copy output.mp4
```

## Security Notes

⚠️ **IMPORTANT**: 
- This app is for YOUR OWN cameras only
- Keep your camera credentials secure
- Don't share your configuration file
- Use strong passwords for your cameras
- Consider setting up a VPN if accessing remotely

## Troubleshooting

- **Can't connect**: Verify IP address, port, username, and password
- **Port issues**: Try port 8554 if 554 doesn't work
- **Firewall**: Ensure RTSP port is open on your network
- **Camera compatibility**: Make sure your camera supports RTSP protocol

## Configuration File

Settings are saved to `cctv_config.txt` in the same directory as the executable.

## License

Free to use for personal CCTV systems.
