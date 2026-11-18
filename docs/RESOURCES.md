# 공식 자료와 버전 기록

확인일: 2026-11-19. OpenGL 항목은 이번 사용자 실행 로그와 로컬 소스로 보완했다. Isaac Sim 5.1.0의 Windows 실행과 GUI 로봇 동작은 사용자 로그·화면으로 확인했다. 공식 ROS 2 연결·독립 서버·RGB는 미검증이다.
제품 설계는 [구조와 규약](ARCHITECTURE.md), 개인 장비·일정·실행 상태는 [상태](planning/STATUS.md)와 [검증 계획](planning/ISAAC_SIM_VALIDATION.md)에 둔다.

## 공식 자료

| 분야 | 자료 | 확인할 내용 |
|---|---|---|
| Isaac 실행 | [요구사항](https://docs.isaacsim.omniverse.nvidia.com/latest/installation/requirements.html), [워크스테이션·검사 도구](https://docs.isaacsim.omniverse.nvidia.com/latest/installation/install_workstation.html) | 버전별 OS·GPU·RAM·드라이버, Compatibility Checker와 Test Kit의 검증 범위 |
| Isaac 배포 | [다운로드](https://docs.isaacsim.omniverse.nvidia.com/latest/installation/download.html), [6.2.0 릴리스](https://docs.isaacsim.omniverse.nvidia.com/6.2.0/overview/release_notes.html) | 공식 배포 가능 여부·릴리스·변경 API. 6.2.0은 열람한 버전이며 강제 채택 아님 |
| 작은 장면·센서 | [성능 최적화](https://docs.isaacsim.omniverse.nvidia.com/latest/reference_material/sim_performance_optimization_handbook.html), [Isaac 소개·공식 튜토리얼](https://docs.isaacsim.omniverse.nvidia.com/latest/) | 텍스처 예산·뷰포트·카메라 해상도, 실제 물리·센서 출력 |
| OpenUSD | [소개](https://openusd.org/release/intro.html), [OpenUSD 소스](https://github.com/PixarAnimationStudios/OpenUSD) | Stage·Prim·Xform·레이어·reference·override, Python 읽기·편집·저장 |
| Omniverse Kit | [구조](https://docs.omniverse.nvidia.com/kit/docs/kit-manual/latest/guide/kit_architecture.html), [확장 시작](https://docs.omniverse.nvidia.com/kit/docs/kit-manual/latest/guide/extensions_basic.html) | 확장 수명·UI·이벤트 구독·해제. 채택 Isaac의 동봉 Kit API에 맞춤 |
| MuJoCo 기초 | [4.0.1 릴리스](https://github.com/google-deepmind/mujoco/releases/tag/4.0.1), [Python API](https://mujoco.readthedocs.io/en/stable/python.html), [모델링](https://mujoco.readthedocs.io/en/stable/modeling.html) | 공식 예제·관절·구동기·상태·시간. Mac passive viewer의 mjpython 조건 |
| 기초 모델 | [Menagerie Panda](https://github.com/google-deepmind/mujoco_menagerie/tree/main/franka_emika_panda), [라이선스](https://github.com/google-deepmind/mujoco_menagerie/blob/main/franka_emika_panda/LICENSE) | 원본 커밋·변경·이름 매핑·재배포 고지. 제품 USD와 구분 |
| C++ 도구 | [CMake](https://cmake.org/cmake/help/latest/guide/tutorial/index.html), [GLFW](https://www.glfw.org/docs/latest/quick.html), [ImGui GLFW/OpenGL3 예제](https://github.com/ocornut/imgui/tree/master/examples/example_glfw_opengl3) | 공통 빌드·UI·컨텍스트·워커 종료, 구현 전 tag/commit 확인 |
| ROS 2 | [Jazzy Ubuntu 설치 원문](https://github.com/ros2/ros2_documentation/blob/jazzy/source/Installation/Ubuntu-Install-Debs.rst), [JointState 정의](https://github.com/ros2/common_interfaces/blob/jazzy/sensor_msgs/msg/JointState.msg) | Ubuntu 24.04 후보·환경·이름·단위·같은 표본 시각·선택 effort |
| Isaac ROS 2 연결 | [5.1 ROS 2 설치](https://docs.isaacsim.omniverse.nvidia.com/5.1.0/installation/install_ros.html), [참조 구조](https://docs.isaacsim.omniverse.nvidia.com/5.1.0/ros2_tutorials/ros2_reference_architecture.html) | 공식 Bridge는 Isaac 내부, 관리 서버는 외부 ROS 2 클라이언트. Windows/WSL·Python·배포판 조합 검증 |
| 관절·센서 통신 | [5.1 관절 제어](https://docs.isaacsim.omniverse.nvidia.com/5.1.0/ros2_tutorials/tutorial_ros2_manipulation.html), [카메라](https://docs.isaacsim.omniverse.nvidia.com/5.1.0/ros2_tutorials/tutorial_ros2_camera.html) | 실제 관절 상태·명령·카메라 발행. 명령 ID·session 연결은 별도 설계 |
| 타임라인 서비스 | [5.1 Simulation Control](https://docs.isaacsim.omniverse.nvidia.com/5.1.0/ros2_tutorials/tutorial_ros2_simulation_control.html) | isaacsim.ros2.sim_control, set_simulation_state/reset_simulation. Action Graph와 독립적인 서비스 처리와 PAUSE 중 재개를 대상 PC에서 검증 |
| 모델 변환 참고 | [MJCF importer](https://docs.isaacsim.omniverse.nvidia.com/latest/importer_exporter/ext_isaacsim_asset_importer_mjcf.html) | 변환과 물리 일치 검증의 차이. 이번 필수 구현 범위 아님 |

현재 열람한 Isaac 요구사항은 RTX 4080·VRAM 16GB·RAM 32GB를 최소 사양으로 제시하며, 미달 GPU에서 일부 튜토리얼·센서 작업이 실행되지 않을 수 있다고 명시한다.
이는 대상 장비의 실제 실행 결과가 아니다. 공식 사양 충족 여부와 최소 장면의 실측 결과를 함께 기록한다.
Test Kit 기동은 로봇·카메라 실행 검증을 대신하지 않는다.
headless 또는 작은 해상도가 엔진의 GPU 요구를 없애는 것으로 설명하지 않는다.

## 버전 선택과 고정 상태

| 구성 | 현재 상태 |
|---|---|
| Isaac Sim | Windows pip 패키지 5.1.0.0 설치, Full 5.1.0 기동·GUI 로봇/그리퍼 확인. B:\IsaacLab\env |
| Kit·OpenUSD·Python | Python 3.11.9 사용. 동봉 Kit·OpenUSD의 정확한 버전 기록은 보완 예정. 독립 최신 Kit를 임의로 섞지 않음 |
| 독립 OpenUSD | 데이터 편집 학습 환경의 버전·OS 배포 확인 예정. Isaac 동봉 USD와 별도 기록 |
| MuJoCo | 4.0.1 열람·검증 후보. 미설치·미실행. 기초 학습 환경 분리 |
| 로봇 USD/MJCF | Franka/Panda GUI 동작·저장 확인. 원본 버전·해시·LICENSE/NOTICE는 보완 예정. MuJoCo 모델 미검증 |
| C++ 도구·통신 라이브러리 | VS Code·VS 2022/MSVC·CMake Windows x64 Debug 빌드. OpenGL 창·종료 로그와 격자/축 사용자 보고 확인. ImGui·통신·Mac은 미검증 |
| GLFW | 3.4 태그 ZIP을 FetchContent로 고정, 사용자 로그 3.4.0. [공식 3.4 문서](https://www.glfw.org/docs/3.4/quick.html) |
| GLAD | 2.0.8 생성 헤더, Core 3.3·확장 0개·내부 loader 비활성. [공식 생성기](https://gen.glad.sh/), [공식 소스](https://github.com/Dav1dde/glad). third_party/glad에 gl.c·gl.h·KHR 헤더 보존 |
| OpenGL·드라이버 | 사용자 실행 화면: OpenGL 3.3.0 NVIDIA 560.94, RTX 2060/PCIe/SSE2. 원근 최종 화면은 미확인 |
| Linux·ROS 2 | WSL2/Ubuntu 24.04·Jazzy 후보. 미검증 |

latest 문서와 실제 채택 버전의 API는 다를 수 있다. 설치·구현 전 해당 버전 문서와 릴리스 조건을 다시 확인한다.
5.1 공식 문서에는 지원 종료 표시가 있다. 이 기록은 현재 설치 환경의 API 확인용이며 자동 업그레이드 결정이 아니다.
기존 관리 스크립트의 Python 실행 버전은 앱 런타임 채택 근거가 아니다.
모델·패키지의 원본 라이선스와 배포 고지를 보존한다.

## 참고 실행 보고의 한계

[NVIDIA 포럼의 6GB 사용자 보고](https://forums.developer.nvidia.com/t/2025-feedback-request-from-isaac-sim-users/322175)에는 RTX 4050 Laptop 6GB에서 Isaac 4.2 실행, 4.5 실행 실패가 기록되어 있다.
이는 버전별 차이를 검토할 참고이며 RTX 2060 또는 현재 버전의 실행 보증이 아니다. 포럼 사례의 수치를 이 프로젝트 측정값으로 복사하지 않는다.

실제 버전 기록 양식: 확인일 / 실행 환경과 확인 주체 / 엔진·동봉 Kit·USD·Python·드라이버 /
모델 원본·해시·라이선스 / 의존성 tag·commit / 실행 명령·설정 / 실제 결과·미검증 항목.
