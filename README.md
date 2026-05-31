# My Singing Robots

An interactive ESP32-based musical robot system where a handheld controller wirelessly coordinates four robot nodes to play synchronized rhythmic patterns.

## Overview

My Singing Robots is a tangible multi-agent music system composed of one ESP32 handheld controller and four ESP32 robot nodes. Users can compose live 4-step beat patterns, select individual robots, adjust tempo, and control pitch using physical buttons and rotary encoders.

The controller broadcasts beat and pitch information to the robots using ESP-NOW, allowing the robots to play tones and flash LEDs in synchronization without requiring a router or internet connection.

## Features

- Wireless ESP32-to-ESP32 communication using ESP-NOW
- Four synchronized robot nodes
- Handheld physical controller for live interaction
- 4-step beat sequencing
- Real-time BPM adjustment
- Per-robot pitch control
- LED and buzzer-based audio/visual feedback
- Custom 3D-printed and laser-cut enclosures

## Technologies Used

- ESP32
- ESP-NOW
- Arduino / PlatformIO
- C++
- Autodesk Fusion 360
- 3D printing
- Laser cutting

## Demo

- Project page: https://www.hackster.io/549065/my-singing-robots-b97ff3
- Demo video: https://youtu.be/2s0thynQ_xo

## License

This project was developed as an educational hardware/software systems project.
