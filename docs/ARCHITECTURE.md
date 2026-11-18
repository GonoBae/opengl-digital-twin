# 구조와 데이터 규약 — Isaac Sim 설계 v0.4

독립 관리 서버와 Isaac 내부 공식 ROS 2 연결을 채택한 목표 설계다. 서버·Bridge 연동·사용자 UI는 미구현이다.
공개 설명은 [README](../README.md), 실행 증거와 진행 순서는 [상태](planning/STATUS.md)·[로드맵](planning/ROADMAP.md)을 따른다.

## 프로세스와 역할

![독립 서버와 Isaac 내부 ROS 2 연결](images/architecture.png)

| 실행 위치 | 구성 | 책임 |
|---|---|---|
| Isaac Sim | 물리·로봇·RGB 센서 | 실제 관절·링크·접촉·센서 상태 생성, USD 장면 실행 |
| Isaac Sim | 자체 제어 연결부 | 명령 검증·적용, 적용 경계와 실제 상태 수집, session/seq 관리 |
| Isaac Sim | 공식 ROS 2 Bridge | ROS 2 발행·구독과 Isaac 기능 연결 |
| Isaac Sim | 공식 ROS 2 Simulation Control | 타임라인 재생·일시정지·재개·초기화 |
| Isaac Sim | Kit 사용자 패널 | 공통 서버 API로 명령·상태 처리, 선택 Prim 등 로컬 UI 관리 |
| 별도 서버 프로세스 | 관리 서버 | 두 UI의 명령 접수·중재, ROS 2 클라이언트, 완료 판정·시험·기록·조회 |
| 별도 클라이언트 프로세스 | C++ OpenGL / ImGui | 조작·상태·명령 진행·시험·RGB 기록·재생 표시 |
| 서버 저장 경로 | SQLite + RGB 파일 | 실행·명령·상태·촬영 시각·결과 보존 |

서버는 Isaac 외부에서 별도로 시작·종료하는 프로세스다. 처음에는 같은 PC에서 실행할 수 있다.
서버 언어와 OS는 ROS 2·Python·Windows/WSL 연결 시험 후 결정한다. Python/rclpy는 후보이며 확정 의존성이 아니다.
기존 외부 TCP→ROS 2 변환 전용 어댑터는 주 경로에서 제외한다. 서버 내부 ROS 연결 모듈과 공식 Bridge는 서로 다른 역할이다.

## 통신과 데이터

| 구간 | 방식 | 요청 방향 | 반환 방향 |
|---|---|---|---|
| C++ UI ↔ 서버 | TCP NDJSON | 관절·그리퍼·STOP·RESET·시험·조회 | 접수/거절·적용/완료/실패, 실제 상태, 시험·기록 메타데이터 |
| Kit 패널 ↔ 서버 | 같은 TCP API | C++와 같은 명령 | 같은 결과·실제 상태·연결 상태 |
| 서버 ↔ Isaac Bridge | ROS 2 | 관절·그리퍼 목표와 명령 식별 정보 | 실제 관절·시각·적용 결과·RGB·카메라 정보 |
| 서버 ↔ Simulation Control | ROS 2 서비스 | PAUSE·RESUME·초기화 | 서비스 결과, 실제 타임라인/초기 상태 확인 |
| 서버 ↔ 기록 저장소 | SQLite·이미지 파일 | 상태·이벤트·RGB 기록 | 실행 조회·읽기 전용 재생 |

토픽명·타입·QoS·주기·timeout·포트는 초기 시험과 계약 검토에서 고정한다.
관절 관찰은 sensor_msgs/JointState, 시각은 /clock, RGB는 이미지·카메라 정보 메시지를 우선 검토한다.
표준 JointState만으로 command_id·session·적용 완료를 표현할 수 없다. 자체 메시지 또는 명확히 연계되는 결과/메타데이터 메시지가 필요하다.
공식 Bridge 활성화만으로 완료 판정·시험·중복 명령 방지가 구현되지는 않는다.

Kit 버튼도 서버를 거쳐 같은 명령 중재를 받는다. 서버 단절 시 제어 불가로 표시한다.
Isaac 기본 타임라인·에디터에서 직접 변경한 상태는 외부 변경으로 감지해 시험을 중단하거나 재동기화한다.
실제 상태는 Isaac이 소유한다. 서버·UI는 수신한 상태를 보관·표시하며 목표를 현재 값으로 덮어쓰지 않는다.

## 명령 수명과 실행 경계

1. 서버가 형식·모드·대상 session을 검사해 접수하거나 거절한다.
2. Isaac 제어 연결부가 재검증하고 지정된 시뮬레이터 업데이트 경로에서 명령을 적용한다.
3. Isaac이 command_id, session, 적용 경계와 결과를 반환한다.
4. 서버가 해당 명령 적용 이후의 새 실제 상태로 완료·실패를 판정해 UI와 기록에 전달한다.

서버 접수·ROS 전송 성공·Isaac 적용·목표 완료를 구분한다. 시험 중 수동 명령은 중재하고 STOP·취소 경로를 정의한다.
같은 session의 중복 command_id는 재실행하지 않는다. 재시작을 넘는 exactly-once 보장은 주장하지 않는다.
Isaac 재시작·RESET·장면 재로드 시 새 session을 발급한다. 서버 재시작은 별도 연결 세대로 식별하고 Isaac 상태를 조회한 뒤 제어를 허용한다.
미결 명령은 결과 미확인으로 처리하며 재접속 후 자동 재전송하지 않는다.

핵심 필드 후보: schema_version, robot_id, model_version, session_id, seq, sim_time_s, applied_command_id, applied_seq,
simulation_state, motion_state, joint_names, joint_positions, joint_velocities.
seq는 새 물리 표본에서 증가한다. heartbeat·중복·역순·이전 session 표본을 새 상태로 세지 않는다.
적용 경계는 Isaac에서 생성하며 서버 수신 순서만으로 추정하지 않는다.

TCP 패킷 경계와 JSON 한 줄의 경계는 다르다. 메시지·큐·연결 수 상한, 유한 수·이름·범위 검증을 계약에 포함한다.
Isaac 물리/렌더 루프는 네트워크·디스크를 기다리지 않는다. ROS 수신은 제한된 큐로 전달하고 USD·물리 API는 해당 API의 소유 경로에서 호출한다.
서버의 ROS 수신·명령 처리·기록 writer를 분리한다. C++는 수신 snapshot을 UI에 전달하고 OpenGL은 컨텍스트 소유 스레드에서 호출한다.

## 일시정지·정지·초기화

STOP은 모델에 맞는 입력 유지/감속 제어와 실제 속도 확인으로 정의한다.
PAUSE는 물리 시간을 멈추며 RESET은 초기 상태와 session을 바꾼다. 기본 Stop 버튼의 자세 복귀를 자체 STOP 성공으로 세지 않는다.
Play tick에 연결된 ROS 그래프만으로는 PAUSE 중 RESUME을 받지 못할 수 있다.
공식 Simulation Control의 서비스 경로를 먼저 시험하고 물리 tick과 독립적인 요청 처리·heartbeat·재개를 확인한다.
환경에서 지원이 부족하면 Kit 앱 업데이트 경로를 사용하는 보완안을 별도 코드 검토한다.
서비스 응답 성공만으로 제품 RESET 완료를 판정하지 않고 초기 관절 상태·새 session을 확인한다.

도착의 관절 오차·속도·유지 시간·timeout은 실측한다. 물리 판정은 sim 시간, 연결 감시는 수신 측 monotonic 시간과 heartbeat를 쓴다.
PAUSE 중 시험은 PAUSED이며 실제 시간 watchdog·취소로 무기한 대기를 막는다. 서로 다른 프로세스의 monotonic 값을 빼 단방향 지연으로 표시하지 않는다.
결과는 완료·조건 실패·거절·timeout·통신 실패·시뮬레이터 오류·취소·결과 미확인을 구분한다. 단절은 정지 성공이 아니다.

## USD·모델·단위

- USD로 로봇·작업대·센서를 구성한다. reference·레이어·override·edit target을 사용하고 원본 보존·저장·재열기를 확인한다.
- 로봇팔 한 대·그리퍼·고정 RGB 하나부터 시작한다. Franka/Panda의 GUI 동작과 최종 모델의 출처·버전·해시·라이선스 검증은 별개다.
- 질량·관성·충돌·관절 한계·구동기를 확인한다. 메시가 보이는 것만으로 물리 검증을 완료하지 않는다.
- 공통 규약은 m·rad·s, Z-up·오른손 좌표계다. USD 속성·Isaac API의 각도 단위와 카메라 광학 좌표 변환을 확인한다.
- quaternion 순서, frame ID, 관절 이름·배열 순서를 고정한다. Input0 같은 번호로 관절 이름을 추측하지 않는다.
- 정상 이동은 제어 입력으로 수행한다. MuJoCo 기초 MJCF는 제품 USD와 별도이며 자동 이식·동일 물리 결과는 목표가 아니다.

## RGB·기록·재생

RGB 전달은 Isaac 센서 → ROS 2 → 서버 수신/기록이다. 원격 서버에 Isaac PC의 파일 경로만 보내 이미지 전달을 대신하지 않는다.
서버가 받은 프레임과 상태를 run/session/seq, 실제 촬영 sim 시각, camera/frame ID로 연결한다. 렌더 콜백 수신 시각과 촬영 시각을 구분한다.
대응하지 못한 표본은 불일치·누락으로 남긴다. 카메라 내부 파라미터·자세·좌표계·해상도·모델 설정도 기록한다.
초기 320×240·1Hz는 조정 목표이며 필수 수량과 검증은 [실행 검증 기준](planning/ISAAC_SIM_VALIDATION.md)에 둔다.

SQLite의 runs는 실행·설정·결과, samples는 실제 상태, events는 명령·전이·오류, frames는 이미지 참조·촬영 시각을 보존한다.
서버의 단일 writer·제한된 큐로 기록한다. 실패·취소·불완전 run, 큐 초과·파일/DB 쓰기 실패도 남긴다.
RGB는 기록 묶음 내부 상대 경로로 참조하고 파일 저장과 메타데이터의 일치를 검사한다.

C++ 실시간 TCP에는 상태·이미지 메타데이터를 전달한다. 최초 RGB 조회·재생은 SQLite+RGB+설정 묶음을 클라이언트 로컬로 복사해 수행한다.
Windows 경로를 Mac에서 그대로 열 수 있다고 가정하지 않는다. 실시간 영상 스트리밍은 현재 필수 범위가 아니다.
재생은 기록된 간격에 따른 1배·일시정지 표시다. UI와 서버가 해당 제어 세션의 REPLAY 명령을 차단한다.
로컬 재생 진입 시 라이브 제어 세션을 해제하고 명령이 새지 않는지 검증한다. 기록 재생은 물리 재계산이 아니다.

## UI와 초기 검증

| C++ 화면 영역 | 표시와 조작 |
|---|---|
| 연결·모드 | 서버 연결, 서버↔Isaac 연결, LIVE/REPLAY, 오래된 상태 표시 |
| 조작 | 로봇·관절 선택, 목표 입력, 그리퍼·STOP·RESET·PAUSE/RESUME |
| 실제 상태·명령 | 관절 위치·속도·시각, 목표와 현재 값, 접수·적용·완료 |
| 시험·기록·센서 | 시험 진행/결과, 실행 목록, RGB와 대응 상태, 재생 |

OpenGL 바닥/격자와 최소 UI, Isaac Python 상태 읽기, 공식 Bridge 양방향 통신, PAUSE 중 재개, RGB 한 장을 먼저 각각 확인한다.
그다음 두 UI → 서버 → Isaac → 서버 → UI의 명령 한 건 왕복을 검증하고 기능을 확장한다.
Mac·Windows C++와 Linux ROS 2 결과는 별도로 기록한다. 언어·배포판·커스텀 메시지 빌드·QoS·DDS 설정은 [공식 자료](RESOURCES.md)와 실제 실행으로 고정한다.