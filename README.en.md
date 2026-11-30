# OpenGL Digital Twin Lab

[한국어](README.md) | [English](README.en.md)

This project is designed to run a robot workcell built with OpenUSD in Isaac Sim,
with an Omniverse Kit extension and an external C++ tool providing control and diagnostics through a standalone management server.
The planned system uses the simulator's actual state for automated tests, joint and RGB data recording, read-only playback, and ROS 2 integration.

> This project is currently in the design stage. The features, architecture, and images below describe the intended system, not actual execution results.
> Joint values, graphs, and PASS indicators in the mockup are sample data.

## UI Preview

![Planned Isaac Sim robot view, custom Omniverse Kit extension, and external C++ diagnostics tool — not yet implemented](docs/images/app-preview.png)

The proposed interface supports a single robot arm in a simple workcell: moving through joint waypoints, opening and closing the gripper,
stopping, resetting, and running repeated tests.

| UI Area | Role |
|---|---|
| Isaac Sim 3D View | Inspect the USD scene, robot motion, workbench, and camera |
| Custom Omniverse Kit Extension | Select a robot, query its actual state, and issue commands from within Isaac Sim |
| External C++ Tool | Control and diagnostics window showing joint states, command progress, test results, and recordings |
| Recording and Sensor View | Correlate RGB images with joint states by timestamp, inspect run history, and play back recordings in read-only mode |

Typical workflow:
Open a USD scene → Reset → Move through joint waypoints → Determine arrival from actual state → Save sensor data and results → Play back the recording

Isaac Sim renders the 3D scene. The C++ tool provides state and command diagnostics without duplicating robot physics or implementing a separate high-fidelity 3D renderer.
RGB images are retrieved from image files associated with a recorded run. Remote clients need access to the corresponding recording bundle to view these images.

## Planned System Architecture

![Planned architecture with the official ROS 2 Bridge inside Isaac Sim, a standalone management server, and Kit and C++ clients sharing the same server API — target design v0.4](docs/images/architecture.png)

[Full-size Diagram (PNG)](docs/images/architecture.png) · [Vector Source (SVG)](docs/images/architecture.svg) · [Communication and Data Conventions (Korean)](docs/ARCHITECTURE.md)

- **Isaac Sim** runs robot physics and sensors. The official ROS 2 Bridge, Simulation Control, and custom Kit panel reside inside Isaac Sim.
- **The standalone management server** runs outside Isaac Sim and handles command arbitration, completion checks, automated tests, and recording. It runs as a separate process even on the same PC.
- **The Kit panel and external C++ tool** use the same server's TCP NDJSON API. The server's ROS 2 integration module communicates with the official extensions inside Isaac Sim.

| Component | Role |
|---|---|
| OpenUSD Assets | Define robot, workbench, and sensor scenes, with settings organized into layers |
| Isaac Sim | Simulate robot physics and provide joint, link, and contact states, plus RGB sensor output |
| Control Adapter inside Isaac Sim | Apply commands through the Isaac API and collect actual state and command application results |
| Official ROS 2 Bridge | Publish joint and sensor data from inside Isaac Sim and receive external commands |
| ROS 2 Simulation Control | Official extension for timeline playback, pause, resume, and reset |
| Standalone Management Server | Accept commands from both clients, integrate with ROS 2, determine completion, run automated tests, and record and retrieve data |
| Custom Omniverse Kit Extension | In-simulator control and status panel connected to the server |
| C++ Control and Diagnostics Tool | External OpenGL and Dear ImGui interface for commands, state, tests, and recordings |
| Run Records | Associate states, commands, results, and capture timestamps using SQLite and RGB image files |

The Kit panel and C++ tool connect to the same management server over TCP NDJSON.
The server runs separately from Isaac Sim and exchanges commands, actual state, and sensor data over ROS 2.
The official Bridge provides communication capabilities; command management, testing, and recording are custom project components.
Integration between the Bridge, server, and user interfaces has not yet been validated.

Displayed current values are based on state computed by the simulator.
Command acceptance is distinguished from actual completion, and a communication loss is distinguished from a stopped robot. Control is disabled during playback.
Test results apply to the simulated model and do not constitute performance or safety validation of a physical robot.
