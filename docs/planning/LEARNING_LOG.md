# 학습 기록

현재 상태는 STATUS.md와 문서 끝의 최신 기록을 따른다. 아래 초기 기록은 당시 상태이며 계획·검토 시간을 사용자 학습 시간으로 산정하지 않는다.

## 2026-11-18 — 프로젝트 검토 (이동 전 기록)

아래 검토·코드·경로·상태는 이전 셔틀 설계 시점의 원문 기록이다. 경로 이동 후의 실행 절차가 아니며 현재 계획은 [ROADMAP.md](ROADMAP.md), 상태는 [STATUS.md](STATUS.md)를 따른다. 이번 승인 반영과 검증은 문서 뒤의 별도 기록에 남긴다.

작업 범위: README·STATUS·tasks.json·WEEK01·로드맵·설계 문서·예시 JSON·보드 생성기 검토. 일별 구현 작업은 시작하지 않았다. 사용자 학습 시간은 측정하지 않아 기존 0분을 유지했다.

실행 호스트: macOS / Darwin arm64, Python 3.10.11. 대상 Windows + RTX 2060의 빌드·OpenGL 실행·네트워크 서비스·Isaac Sim·실제 장비는 검증하지 않았다. Python 3.12와 앱 의존성 설치 여부도 이번 검토로 확인한 것이 아니다.

실행한 확인:

- `python3 --version`, `uname -sm`: 위 호스트·Python 값 확인.
- Python 표준 라이브러리로 tasks.json과 예시 JSON 3개를 파싱했다. 작업은 50개, 계획 200시간, 기록 0분이며 ID와 week/day가 일치했다.
- `scripts/render_backlog.py`의 render 함수를 임시 디렉터리의 작업 데이터에 실행했다. 원본 데이터로 생성한 보드는 기존 BACKLOG.md와 일치했다.
- 중복 ID, 알 수 없는 status, done + 빈 evidence 배열은 ValueError로 거절됐다.
- 아래 변형 입력은 거절되지 않았다. 실제 planning/tasks.json의 작업 데이터에는 적용하지 않았다.
- 문서의 상대 Markdown 링크 대상이 모두 존재했다.
- `git log -5 --oneline`: 현재 main 브랜치에 커밋이 없다는 오류(exit 128)를 확인했다.

| 검토 ID | 종류 | 입력 또는 조건 | 확인 결과와 권장 조치 |
|---|---|---|---|
| R01 | 설계 위험 | 이전 이동의 목표 도착 표본이 새 MOVE_TO 접수 후 지연 수신됨 | 현재 계약에는 명령과 상태 표본의 연결 기준이 없다. 예를 들어 마지막 적용 seq=100 이후 이전 명령의 101/102/103이 늦게 오면 seq 증가·수신 신선도·3표본 조건만으로 배제할 수 없다. 명령 접수 응답의 장비 측 seq 경계 또는 상태의 last_applied_command_id 등으로 새 명령 이후 생성된 표본임을 확인해야 한다. 실제 앱에서 재현한 버그가 아니라 계약의 반례다. |
| R02 | 계획 위험 | W04 시험·W05 저장 이후 W06D02에 session·seq 검증 배치 | 앞선 주의 완료 조건만으로는 중복 표본을 3개 관측으로 세거나 이전 session 값을 기록하는 오류를 배제하기 어렵다. 기본 거절 규칙은 W02~W03 완료 조건에 포함하고 W06에서 장애 주입·재접속을 확장 검증하는 편이 일관된다. |
| R03 | 관리 도구 결함 | 첫 작업을 status=done, evidence=[""]로 변경한 임시 데이터 | 예외 없이 완료 1/50으로 출력됐다. evidence가 문자열 목록인지, 각 항목이 공백이 아닌지 검사해야 한다. 파일·실행 결과의 진실성 확인은 별도 검토가 필요하다. |
| R04 | 관리 도구 결함 | 첫 작업의 week=11 또는 actual_minutes=-60인 임시 데이터 | week=11이면 표에는 49개 작업만 표시하면서 총계는 50개로 출력했다. 음수 시간은 기록 시간 -60분으로 출력했다. 주차·일 범위, ID와의 일치, 시간의 수치형·범위를 출력 전에 검증해야 한다. |

R01~R04는 모두 미해결 검토 의견이다. 이번 변경은 검토 기록과 메타데이터에 한정하며 구현 코드·시나리오·일별 작업 순서를 수정하지 않았다. 장비 상태 소유권, 접수/완료 구분, GL 스레드 소유권, 재생 제어 차단, USD 생성과 실제 시뮬레이터 검증의 구분은 문서에 이미 명시되어 있다.

관리 도구 결함 재현 절차는 다음과 같다. 프로젝트 루트에서 `python3`를 실행해 아래 코드를 입력한다. Windows에서 Python이 준비되어 있다면 `python`을 사용할 수 있으나 이번 실행 근거는 macOS뿐이다. 임시 디렉터리에만 변형 입력과 보드를 쓴다.

```python
import copy
import importlib.util
import json
from pathlib import Path
from tempfile import TemporaryDirectory

root = Path.cwd()
spec = importlib.util.spec_from_file_location("backlog", root / "scripts/render_backlog.py")
backlog = importlib.util.module_from_spec(spec)
spec.loader.exec_module(backlog)
original = json.loads((root / "planning/tasks.json").read_text(encoding="utf-8"))

for change in (
    {"status": "done", "evidence": [""]},
    {"week": 11},
    {"actual_minutes": -60},
):
    data = copy.deepcopy(original)
    data["tasks"][0].update(change)
    with TemporaryDirectory() as directory:
        temporary = Path(directory)
        (temporary / "planning").mkdir()
        (temporary / "planning/tasks.json").write_text(json.dumps(data), encoding="utf-8")
        backlog.render(temporary)
        board = (temporary / "BACKLOG.md").read_text(encoding="utf-8")
        print(change)
        print(next(line for line in board.splitlines() if line.startswith("구현 작업 완료")))
        print("표의 작업 수:", sum(line.startswith("| W") for line in board.splitlines()))
```

정상 보드 동기화 명령: 프로젝트 루트에서 `python3 scripts/render_backlog.py`. Windows용 문서 명령은 `python scripts/render_backlog.py`다. 다음 구현 작업은 기존 W01D01이며 이번 검토를 앱 구현 완료로 산정하지 않는다.

## 세션 템플릿

```text
날짜 / 작업 ID:
실제 사용 시간: 학습 __분 / 구현 __분 / 검증 __분 / 기록 __분
오늘의 완료 조건:
실제로 구현한 기능:
실행한 명령과 결과:
Windows에서 확인한 내용 / 미확인 내용:
배운 개념과 내 설명 3가지:
발생한 오류 → 확인 과정 → 원인 → 수정:
AI가 제안했지만 수정·제외한 내용과 이유:
증거 파일 또는 Git 커밋:
남은 문제 / 다음 첫 작업:
```

## 주간 회고 템플릿

```text
주차 / 실제 사용 시간:
시연 가능한 결과:
예정 대비 차이와 원인:
다음 주에 줄일 범위:
직접 설명 가능한 핵심 설계:
실행하지 못한 검증:
다음 주 첫 작업:
```

## 2026-11-18 — 승인된 MuJoCo 계획·문서·공개 이미지 반영

이 기록은 문서·목업·관리 경로 작업의 검증이다. 사용자 학습 시간은 측정하지 않아 0분을 유지했고 W01D01~W10D05의 구현 완료 근거를 추가하지 않았다.

반영한 내용:

- README를 MuJoCo 로봇팔 제품 설명·예상 화면·구성도로 교체했다. 일정·개인 장비·학습 계획은 넣지 않았다.
- 계획·상태·보드·작업 목록·AI 작업 지침·기존 학습 기록을 docs/planning으로 이동했다. [로드맵](ROADMAP.md), [첫 주](WEEK01.md), Isaac 후속 계획(당시 문서명: ISAAC_SIM_EXTENSION.md, 현재 [실행 검증 문서](ISAAC_SIM_VALIDATION.md)로 대체)을 반영했다.
- 50개 작업의 제목·완료 조건을 재편했다. 기존 ready/planned 상태, start_date=null, 빈 task evidence, actual_minutes=0을 유지했다.
- 구조·설계 결정·공식 자료·AGENTS·이전 예제 설명을 동기화했다. 기존 셔틀 JSON 3개는 변경하지 않았다.
- scripts/render_backlog.py는 승인된 입력 경로·안내 문자열·출력 경로·완료 출력 문자열 네 군데만 수정했다. 기존 R03/R04 입력 검증 로직은 수정하지 않았다.
- [화면 목업](../images/app-preview.png)과 [당시 구성도](../images/archive/architecture-v0.3.png)를 내장 ImageGen으로 편집해 프로젝트 경로에 복사했다. 예상/미구현 표기를 유지했다.

실제로 실행한 검증:

- macOS의 Python 3.10.11에서 `python3 -B scripts/render_backlog.py` 실행 성공: 새 docs/planning/BACKLOG.md, 0/50 완료·200시간 계획·0분 기록.
- Python 표준 라이브러리로 JSON 구조, ID·week/day 대응, 각 주 5개 작업·20시간, 전체 50개·200시간과 보드의 50개 행·제목·완료 조건 일치 확인.
- 모든 문서의 로컬 Markdown 링크와 이미지 참조 대상 존재 확인. 이동 전 활성 파일 경로가 남아 있지 않은지 확인.
- README에 docs/planning 링크·200시간·RTX 2060·학습·주차·작업 ID가 없는지 확인.
- PNG 헤더·크기 확인: app-preview.png 1671×941, architecture.png 1672×941. 이미지 내용을 직접 확인하고 미확정 도착 수치와 ROS 2 화살표 방향을 수정했다.
- 경로 치환을 역으로 되돌린 생성기 소스의 SHA-256이 작업 전 소스와 일치함을 확인했다. 검증 로직 등 다른 코드 변경 없음.
- 변경 파일 해시 목록을 승인 범위와 비교했다. .gitignore, 이전 예제 JSON 3개와 기존 pycache는 그대로였다. 새 테스트·앱 소스·설치 파일을 만들지 않았다.

MuJoCo·로봇 모델·ROS 2 설치, C++ 앱 빌드·실행, Windows/Linux 런타임, Isaac Sim 연동은 모두 미수행이다.
R01/R02는 계획·규약에 대응했고 실제 구현 검증은 남아 있다. R03/R04는 미해결이다.
이번 정리는 Git 비공개 설정·원격 공개·제품 패키징을 수행한 것이 아니다.

### 이미지 생성 기록

도구: 내장 `image_gen.imagegen` (CLI/API 키 경로 사용 안 함). 기존 PNG를 편집 대상으로 사용했다.
최종 저장 위치는 docs/images/app-preview.png와 docs/images/architecture.png다.
첫 결과를 확인한 뒤 화면의 미확정 판정 수치·센서 문구와 구성도의 ROS 2 화살표·부제를 각각 보정했다.

#### 화면 목업 — 기본 프롬프트

```text
Use case: ui-mockup.
Asset type: public README app-preview.png. Edit the provided old shuttle desktop mockup into the approved MuJoCo robot-arm product design. Keep the professional dark native desktop application look, full-window 16:9 framing, crisp Korean typography, and the title "OpenGL Digital Twin Lab". Redesign the content completely to remove every shuttle, rail, metre-position slider and MOVE_TO label.
Main viewport: a modest low-poly seven-joint Franka Panda-like articulated robot arm with parallel gripper, on a simple worktable, neutral grid, XYZ axes with Z up. Render links as simple cylinders/boxes and joints, suitable for a small OpenGL diagnostic viewer, not a photoreal robot renderer. Robot ID "panda_01". No grasping success scene; gripper is empty.
Left narrow tree: "로봇 목록", "panda_01", "관절", "camera_01".
Central title: "3D 로봇 상태". Small label "m · Z-up".
Right panel: "관절 상태", columns "관절", "현재 rad", "목표 rad", seven clearly aligned rows J1 through J7; show illustrative home-like angles [0.000, -0.785, 0.000, -2.356, 0.000, 1.571, 0.785] in both value columns. Separate badges "연결 LIVE" and "동작 IDLE". Buttons "관절 이동", "그리퍼", "정지", "초기화". Small command progression "요청 → 접수 → 완료", never merge acknowledgement and completion.
Bottom panel: tabs "시험", "이벤트", "기록", "재생"; scenario label "joint_waypoints"; readable steps "초기화", "경유점 이동", "도착 판정"; one illustrative PASS result. A small sensor data panel shows "RGB camera_01", "320 × 240", "관절 상태와 시각 연결", "저장 프레임 120", without a high-end live camera screen. LIVE / REPLAY mode controls and text "REPLAY에서는 제어 차단".
Very important exact visible labels: top-right badge "예상 화면 · 미구현"; bottom footer "예시 데이터 · 실제 실행 결과 아님". These labels must be prominent and readable.
No personal developer details, schedules, learning plans, Mac/Windows hardware, Isaac Sim availability claims, FPS claims, company branding, code, or terminals. High-fidelity product mockup, restrained cyan accents, clean alignment, legible text, no cropped widgets.
```

#### 화면 목업 — 최종 보정 프롬프트

```text
Use case: precise-object-edit. Edit this robot-arm app mockup with ONLY these text corrections, preserving every panel, robot drawing, color, and the prominent "예상 화면 · 미구현" and "예시 데이터 · 실제 실행 결과 아님" labels.
1. In the bottom PASS row, completely remove the old string "6초 이내 · 오차 0.05 rad 이내 · 연속 3표본". Replace it with the exact phrase "관절 오차 · 속도 · 유지 시간 — 기준 측정 후 확정". It is important not to invent any fixed pass threshold or measured performance.
2. In the sensor-data table, replace the garbled third-row label with "시간 연결", and its value with "시뮬레이션 시각 기준".
3. Change the central viewport header from "3D 로봇 상태" to "3D 로봇 상태 · MuJoCo".
Everything else remains unchanged. Keep the clean Korean text readable at the existing wide resolution.
```

#### 구성도 — 기본 프롬프트

```text
Use case: infographic-diagram.
Asset type: public README architecture.png. Edit the supplied old architecture image into the approved MuJoCo robot-arm project architecture. Keep the wide 16:9 polished dark blueprint style, title "OpenGL Digital Twin Lab", legible Korean labels, and a prominent badge "설계 목업 · 미구현". Redraw the complete diagram for the following exact components and relationships. The old shuttle and protocol diagram is obsolete.
Layout: upper main row left to right: (1) "MuJoCo" with subtitle "로봇 · 물리 · 센서" and a small Panda-like robot arm icon; (2) "MuJoCo 어댑터" with subtitle "이름 · 단위 · 제어 입력"; (3) "Python 서비스" with subtitle "명령 · 자동 시험 · 기록"; (4) "C++ 조작·진단 도구" with subtitle "OpenGL · Dear ImGui" and a small simple robot-arm diagnostic window.
Between MuJoCo and adapter show two clearly separated opposite arrows: state to adapter and control toward MuJoCo. Between adapter and service show state to service and control toward adapter. Label this internal connection "공통 명령·상태 규약".
Between service and C++ tool show two arrows: "상태 · 응답" from service to tool, and "명령 · 시험 요청" from tool to service. Group their connection with the label "TCP NDJSON".
Bottom row below service: "실행 기록" with two inner storage labels "SQLite" and "RGB 이미지 파일", and text "명령 · 관절 상태 · 시험 결과 · 촬영 시각". Service sends records down to storage; read-only records go back up to service. Make the storage arrow captions "저장" and "읽기 전용 재생" clear.
Bottom right: "ROS 2 연결" with two lines "JointState 발행" and "초기화 서비스". Connect bidirectionally only to the Python service and label "상태 / 초기화". It is a logical adapter, not a separate simulator.
Small footer note: "현재 상태는 MuJoCo에서 읽음 · 요청/접수/완료 구분 · 재생 중 제어 차단". Tiny secondary note "논리 구성도".
Use cyan for state/response flow, amber for control flow, purple for storage/replay, restrained grey panels. All arrows should have accurate endpoints and should not cross text or run into unconnected decorative shapes. Generous spacing and at most six main cards. Keep Korean text concise and crisp.
Remove EVERY old mention of Python 모의 장비, shuttle, rail, UDP, HTTP, WebSocket, FastAPI, 20Hz guarantees, USD generator, scene.json, scene.usda, 2x replay. Do not include Isaac Sim as a working component, private learning plans, weeks, hours, developer hardware, operating-system environment boxes, or personal information. Do not imply the software has been implemented.
```

#### 구성도 — 최종 보정 프롬프트

```text
Use case: precise-object-edit. Correct only the ROS 2 connector arrows and one subtitle in this existing architecture diagram; preserve all six cards, text, robot artwork, colors, layout and the prominent "설계 목업 · 미구현" badge.
The cyan state-flow arrow must START at the bottom of "Python 서비스" and END with its only arrowhead pointing into the top of "ROS 2 연결". The amber reset-request arrow must START at the top of "ROS 2 연결" and END with its only arrowhead pointing into the bottom of "Python 서비스". Use two parallel, clearly separated right-angle paths. There must be NO cyan arrowhead pointing into Python 서비스 on this connection, and NO amber arrowhead pointing into ROS 2 연결. Keep the connection label "상태 / 초기화".
Change the subtitle to the exact Korean phrase "MuJoCo 로봇팔 프로젝트 구성도".
Do not change the other arrows, storage paths, captions, protocol name, footer, or any other content.
```

## 2026-11-18 — RTX 2060 6GB·Isaac Sim/OpenUSD/Kit 필수 계획 반영

- 승인 근거: 사용자가 최종 200시간 수정안과 README·이미지 동시 반영 범위를 확인한 뒤 “오케이”라고 승인했다.
- 수행 범위: 공개 README·PNG 2개, AGENTS, 계획·기술 문서, 50개 작업과 보드. 후속 확장 문서를 [실행 검증](ISAAC_SIM_VALIDATION.md)으로 이름·내용 변경.
- 첫 20시간은 대상 Windows에서 기본 물리 → 로봇 한 대 → 카메라 없는 반복 → RGB 추가 검증이다. 최신 버전 강제와 실행 성공 가정을 제거했다.
- MuJoCo는 8시간 기초용, OpenUSD 편집·Kit 확장은 필수다. RGB는 실제 프레임 10장 이상과 대응 상태·시각의 연결을 요구하고 초기 수집률과 구분했다.
- VRAM 6GB는 사용자의 작업 관리자 확인 정보다. 에이전트가 Windows를 실행·측정한 값이 아니다. OS·CPU·RAM·드라이버·여유 공간은 미확인이다.
- 원격 C++ 이미지 조회는 상대 경로의 기록 묶음을 복사해 수행하는 것으로 명시했다. Linux는 TCP 기반 자체 ROS 2 어댑터이며 NVIDIA 기본 Bridge 사용 실적으로 표시하지 않는다.
- 이전 기록과 결정은 보존했다. 이전 문서명으로 연결되던 역사 기록의 링크 1개는 현 문서로 연결하고 대체 사실을 표시했다.
- 보드 생성기 코드·기존 JSON 예제·기존 이모티콘 파일은 변경하지 않는다. 기존 R03/R04 검증 결함은 미해결로 유지한다.
- 설치·의존성 추가·로봇 모델 다운로드·앱 구현·앱 빌드·시뮬레이터 실행·새 테스트 파일·Git 커밋·원격 공개는 수행하지 않았다.
- 문서·이미지 정리를 구현 완료나 사용자 학습 시간으로 산정하지 않았다. tasks의 완료 0/50, 실제 학습 0분, 시작일 미정, evidence 빈 배열을 유지했다.
- 기존 생성기를 `python3 -B scripts/render_backlog.py`로 실행하여 0/50·200시간 보드를 갱신했다.

### 공개 이미지 제작

방식: 내장 image_gen 도구. CLI/API 대체·새 의존성 설치 없이 승인된 기존 PNG를 편집·교체했다.
이미지는 목표 설계이며 실제 실행 화면이 아니다. “미구현”·“예시 데이터” 표시를 시각적으로 확인했다.

- [예상 화면](../images/app-preview.png): Isaac 3D·USD Stage·Kit 사용자 확장과 별도의 C++ 조작·진단 창. C++의 명령 버튼을 보정했다.
- [당시 논리 구성도](../images/archive/architecture-v0.3.png): USD 자산 → Isaac 런타임 안의 물리/센서·Kit 공통 제어 → 외부 C++·ROS 2 및 SQLite/RGB. ROS 연결은 혼동되는 색상 경로를 한 개의 명확한 양방향 TCP 링크로 교체했다.
- 개인 장비·시간·학습 계획과 MuJoCo 기초 범위는 공개 이미지에서 제외했다.
- 최종 생성 원본 식별자: 화면 exec-1f178b4e-8b43-4010-b045-3de5713cd2d3.png, 구성도 exec-c01d055b-7936-412c-ad1a-dd6b08c2f52a.png. 최종 파일은 프로젝트 docs/images에 복사했다.

### 이미지 프롬프트

#### 예상 화면 — 기본

```text
Use case: ui-mockup.
Asset type: replacement README product preview, opaque high-quality PNG, wide 16:9.
Input image: the existing app-preview.png is an EDIT TARGET and style reference. Preserve the professional dark desktop-tool style, typography quality, project identity and general robot-workbench subject, but redesign the interface to match the new architecture below.
Primary request: show a realistic future application workspace for "OpenGL Digital Twin Lab", with TWO clearly separate desktop application windows side by side. Left window about 65% width is "Isaac Sim · Robot Workspace", right window about 35% width is "C++ 조작·진단 도구". Large readable Korean headings, restrained charcoal panels with cyan accents, crisp grids and controls, no marketing illustration, no photograph of a computer, no browser frame.
A full-width project title strip at top reads "OpenGL Digital Twin Lab"; a prominent badge reads exactly "예상 화면 · 미구현". Footer exactly "예시 데이터 · 실제 실행 결과 아님".
LEFT Isaac Sim window: narrow USD Stage tree /World, /Robot, /Workbench, /Camera. Main large viewport shows one white seven-joint robot arm with a two-finger gripper on a simple workbench and a plain floor grid. No industrial warehouse or second robot. A small viewport caption "OpenUSD Scene". A DOCKED panel inside this same Isaac window is headed exactly "Omniverse Kit · 사용자 확장". Show selected robot panda_01, compact current joint-state table with rad units, and four buttons "관절 이동", "그리퍼", "정지", "초기화". A minimal timeline strip below with play/pause/reset controls.
RIGHT C++ window: it has NO 3D robot viewport and no duplicate scene rendering. Show connection and actual joint status, command lifecycle "요청 → 접수 → 완료", a small joint-value line plot, test case "joint_waypoints" with "PASS · 예시", and a lower sensor/recording pane with one small actual-looking robot camera thumbnail labeled "RGB · camera_01" and text "상태·이미지 시각 연결". Bottom tabs "시험", "기록", "재생", and a label "재생 중 제어 차단". Keep numeric mock data sparse and legible.
Constraints: The main 3D scene belongs only to Isaac Sim. The Kit panel is inside Isaac Sim. The C++ tool is a separate outside application for control and diagnosis. No MuJoCo labels anywhere. No GPU model, OS hardware requirements, hours, learning schedule, personal plan, budget, performance claims, version numbers or deployment controls. Do not depict a finished/validated product: retain the prominent unimplemented/design and example-data labels. Make all visible text clean and correctly spelled.
```

#### 예상 화면 — 조작 버튼 보정

```text
Use case: precise-object-edit. Edit only the right-hand "C++ 조작·진단 도구" window in this existing mockup. Preserve the left Isaac Sim viewport, USD tree and Kit panel exactly; preserve the project title, "예상 화면 · 미구현" badge and bottom "예시 데이터 · 실제 실행 결과 아님".
The separate C++ application must visibly allow actual control as well as diagnostics. Insert a compact row of four clickable controls inside the RIGHT C++ window between the joint-state table and command-lifecycle area. Exact labels: "관절 이동", "그리퍼", "정지", "초기화". Style like the left Kit buttons but smaller; amber for 정지. Slightly reduce the height of the RIGHT line plot if necessary to make room; keep its curve, axis values and readable text. Keep the right RGB thumbnail, test selector, example PASS, replay-control-block label and all other panels. Do not add a 3D viewport to C++. Do not change the robot, alter the left window, add hardware/schedule/performance claims, or remove any unimplemented/example labels. Maintain clean Korean typography.
```

#### 구성도 — 기본

```text
Use case: infographic-diagram.
Asset type: replacement README architecture PNG, opaque, wide 16:9, matching dark professional blueprint visual style of the supplied architecture image.
Input image: existing architecture.png is an EDIT TARGET/style reference. Preserve project identity, dark navy/charcoal panels, clear typography and restrained cyan/amber/purple flow colors. Completely replace the old MuJoCo architecture with the following exact proposed product structure.
Top title "OpenGL Digital Twin Lab"; subtitle "Isaac Sim · OpenUSD · Omniverse Kit"; prominent badge "설계 목업 · 미구현".
Layout: clean logical diagram with generous whitespace and non-overlapping orthogonal connectors.
LEFT small card "OpenUSD 자산", subtitle "로봇 · 작업대 · 레이어"; ONE white arrow labeled "장면 로드" from this card to physics card described next.
CENTER large outlined container labeled "Isaac Sim 런타임". Inside, TOP card "로봇 물리 · RGB 센서" with small white robot arm/workbench icon; BOTTOM card "Omniverse Kit · 사용자 확장" with short lines "조작 패널" and "Python 제어 · 시험 · 기록". Cyan state arrow DOWN from physics to extension, amber command arrow UP from extension to physics. This shows the custom extension lives inside Isaac Sim.
RIGHT upper card "C++ 조작·진단 도구", subtitle "OpenGL · Dear ImGui"; icon of a dashboard with joint table and tiny line plot ONLY, no 3D robot viewport. Cyan right-pointing arrow from extension to C++ labeled "상태 · 응답"; amber left-pointing arrow from C++ to extension labeled "명령 · 시험". Between them place "TCP NDJSON".
BOTTOM CENTER card "실행 기록", containing "SQLite" and "RGB 이미지 파일". Purple arrow from extension down to storage labeled "저장"; separate purple arrow from storage up to extension labeled "읽기 전용 재생". Clearly readable arrowheads at destinations.
BOTTOM RIGHT card "외부 ROS 2 어댑터" containing "JointState 발행" and "RESET 서비스". Connect this card to the custom extension directly: cyan arrow extension to ROS labeled "상태", amber arrow ROS to extension labeled "초기화 요청", with small "TCP" label. Do not connect ROS through C++ and do not imply built-in NVIDIA ROS 2 Bridge.
A compact legend says "상태·응답", "제어", "기록·재생" matching colors.
Footer "현재 값은 시뮬레이터 상태 기준 · 요청/접수/완료 구분 · 재생 중 제어 차단" and small "논리 구성도".
Constraints: NO MuJoCo, MJCF conversion, independent renderer, USD generator, separate extra server, HTTP/WebSocket/UDP, native ROS 2 Bridge label, RL, real robot. No hardware, RTX2060, Mac, Windows, Linux, 200h, weekly timeline, personal learning or development plan. This is PUBLIC product architecture only. Do not invent extra nodes. Keep all arrows semantically correct, all labels legible, all text inside boxes.
```

#### 구성도 — 연결 방향 보정 시도

```text
Use case: precise-object-edit. Correct ONLY the two connectors between the center "Omniverse Kit · 사용자 확장" card and the bottom-right "외부 ROS 2 어댑터" card. Preserve every other card, label, icon, arrow, color, footer, title and "설계 목업 · 미구현" badge.
Erase the current two ROS connectors completely: they currently mix cyan and amber at their shared vertical leg and have an ambiguous wrong arrow. Redraw TWO COMPLETELY SEPARATE parallel right-angle paths without touching each other:
1) Entirely CYAN state path: start at bottom-right edge of Kit extension, travel down slightly, then right, then down to the TOP LEFT portion of the ROS adapter. Exactly one cyan arrowhead, at ROS, pointing DOWN INTO ROS. Label "상태".
2) Entirely AMBER reset path: start at TOP RIGHT portion of ROS adapter, travel UP slightly, then LEFT along a separate horizontal level, then UP to bottom edge of Kit extension. Exactly one amber arrowhead, at Kit, pointing UP INTO KIT. Label "초기화 요청".
No color changes along either path. No shared vertical legs. Keep sufficient spacing and the "TCP" tag between the paths. Cyan must never have an arrowhead entering Kit on this ROS connection; amber must never have an arrowhead entering ROS. Do not alter the separate internal physics/Kit arrows or the purple storage arrows. Maintain crisp readable text and the existing wide composition.
```

#### 구성도 — 최종 양방향 링크 보정

```text
Use case: precise-object-edit. Preserve this architecture diagram exactly except the confusing ROS connection. Replace the entire cyan/amber connector group in the gap between the bottom of the center Kit extension and the top of the bottom-right ROS adapter with ONE SIMPLE WHITE BIDIRECTIONAL CONNECTOR.
Completely remove the cyan line, amber line, all their arrowheads, the words "초기화 요청" and "상태" in that gap, and the small existing TCP tag. Do not retain any colored fragments in that gap.
Draw a SINGLE clean WHITE right-angle line connecting the bottom-right of "Omniverse Kit · 사용자 확장" to the top of "외부 ROS 2 어댑터". Put a white arrowhead at BOTH ends (one pointing into Kit, one pointing into ROS), to indicate bidirectional request/response. Center one unobtrusive label on the horizontal section: "TCP · 상태 / 초기화". This is one bidirectional link, no parallel lines and no loops.
Leave all other contents unchanged: the purple storage arrows, internal cyan/amber physics arrows, C++ arrows, OpenUSD load arrow, legend, cards, icons, Korean text, footer and unimplemented badge. Ensure no orphan arrow or color-switched connector remains near the ROS link.
```

### 문서·이미지 검증 결과

- 기존 보드 생성기 실행 성공: 0/50 done, 200 planned hours.
- 읽기 전용 검사: 작업 ID 50개 유일, 주당 5일·20시간, 하루 4시간, 합계 200시간, 실제 시간 0분, 시작일 null, 작업 evidence 빈 배열 확인.
- 보드 50행의 ID·제목·완료 조건이 tasks.json과 일치함을 확인.
- Markdown 로컬 링크·이미지 참조 40개 확인, 끊어진 링크 0개. 처음 발견한 역사 기록의 옛 문서 링크는 대체 사실과 새 경로를 명시해 수정.
- README의 공개 설명·설계 단계 표시와 두 이미지 경로 확인. 개인 장비·200시간·학습 일정·계획 링크가 없음을 확인.
- 활성 지침에서 이전 후속 확장 경로가 제거되고 새 실행 검증 문서가 존재함을 확인. 역사 기록의 이전 명칭은 보존.
- PNG 헤더·실제 크기 확인: app-preview.png 1672×941, architecture.png 1671×941. 시각 검사에서 Kit의 Isaac 내부 위치·C++ 외부 창·조작 버튼·ROS 양방향 연결·미구현 표시 확인.
- 작업 전후 SHA-256 비교에서 승인 범위 밖 변경 0개. .gitignore, examples의 4개 파일, scripts/render_backlog.py와 기존 pycache는 동일.
- 위 결과는 문서·이미지·보드 검증이며 앱 빌드·Isaac/Kit/RGB/Windows 실행 성공 근거가 아니다. 기존 관리 도구 R03/R04 결함도 미해결이다.

## 2026-11-18-runtime-evidence

사용자 수행 로그·화면·대화 확인: Python 3.11과 Isaac Sim 5.1.0을 B:에 설치했다. packaging 누락 오류 이후 Compatibility Checker와 최소 Kit 기동(app ready, 종료 0), Full GUI 격자 표시가 확인됐다.
Windows 로그는 10 Home 22H2, i5-10400 6코어/12스레드, RAM 49,090MB, RTX 2060 약 6GB, 드라이버 560.94다. B:를 설치·캐시·실행 데이터에 사용한다.

사용자는 바닥/상자 물리, Franka/Panda 움직임·그리퍼 개폐, Stop 후 초기 자세 복귀와 USD 저장 성공을 보고했다. Input0=finger_joint1이라는 실제 배열 순서를 확인했다.
기존 읽기 확인에서 B:\IsaacLab\franka_test.usd 파일은 9,191바이트였다. 장면 내용 전체와 자산 출처·해시·라이선스를 검증한 것은 아니다.
Full GUI의 26.41 FPS는 화면 한 시점의 수치이며 지속 성능 결과가 아니다. 10분 2회·재시작 3회, RGB, 자체 Python 제어·서버·공식 ROS 2 연동·자체 Kit 확장·C++ 실행은 남아 있다.
실제 학습 시간은 미측정이다. 기존 0분을 미기록 값으로 유지하며 문서 수정 시간을 학습 시간으로 더하지 않는다.
W01D01 환경 점검·최소 기동을 완료로, W01D02·D03을 기본 동작 확인/상세 기록 보완 중으로 반영했다.

## 2026-11-18 — 독립 서버 구조 v0.4와 예전 examples 정리

사용자 승인: “수정하자”, 이어서 “examples 필요없으면 삭제하고, 전체 구성도 수정해서 readme 에서 이미지 교체”.

- 관리 서버를 Isaac 외부 프로세스로 옮기고 시험·명령 관리·기록·조회 책임을 부여했다.
- Isaac 내부 공식 ROS 2 Bridge/Simulation Control과 자체 제어 연결부를 구분했다. Kit 패널과 C++ UI는 같은 서버 TCP API를 사용한다.
- README 구성도를 정확한 노드·연결로 작성한 SVG와 PNG로 교체했다. 이전 PNG는 docs/images/archive/architecture-v0.3.png에 보존하고 과거 기록 링크를 연결했다.
- 사용되지 않는 예전 셔틀 examples의 README·JSON 3개와 빈 폴더를 삭제했다. 당시 결정·검토 기록은 이력으로 보존했다.
- ARCHITECTURE·DECISIONS·RESOURCES·AGENTS·계획/상태/작업 목록을 같은 구조에 맞췄다. OpenGL/UI·Python·ROS 2·RGB·서버 왕복 기본 시험을 앞당겼다.
- 200시간과 기존 작업 ID는 이전 추정/추적 기준이다. 새 전체 일정은 기본 시험 후 재산정한다. 생성기의 고정 4시간 문구와 R03/R04 결함은 코드 변경 없이 남겼다.
- render_backlog.py는 tasks.json에서 BACKLOG.md를 생성하는 문서 관리용이다. 현재 앱 실행 파일이 아니며 유지했다.
- 그림 변환 시 일반 node 모듈 경로의 realpath 접근 오류가 발생했다. 동일 읽기 경로에 --preserve-symlinks를 사용해 PNG 변환 성공. 폰트 캐시 경고가 있었으나 결과 이미지의 한글·연결선·배치를 직접 열어 확인했다.
- 설치·앱 실행 코드·생성기 소스·새 테스트 파일·Git 커밋·원격 공개는 이번 작업 범위에 포함하지 않았다.

검증 결과:

- 구성도 SVG의 XML 파싱 성공, PNG 1700×1100 생성 및 한글·노드·프로세스 경계·연결선 육안 확인.
- 로컬 Markdown 상대 링크 검사 통과, examples 폴더 부재 확인.
- 기존 생성기 실행 성공: 작업 50개·고유 ID 50개·완료 1개·이전 추정 합계 200시간. 부분 진행·미기록 시간은 STATUS에 설명했다.
- render_backlog.py SHA-256은 변경 전후 B1FE0E330BA476BB29DA57F8E47F1F35E30B64C1F65ED3E7AC6636C5BDB87D9A로 동일하다.
- git diff --check 통과. 줄바꿈 정규화 안내 외 공백 오류 없음. 앱 코드·의존성 변경과 Git 커밋/푸시 없음.
- 이 결과는 문서·이미지·보드 확인이며 ROS 2·서버·UI의 실제 연동 성공을 뜻하지 않는다.

## 2026-11-18-plan-r2

사용자 요청: "그럼 일단 계획부터 수정해보자. 오늘 하루만에 꽤 많이 진행했잖아".

첫날 확인된 설치·최소 Kit/Full GUI·기본 물리·로봇/그리퍼·초기 자세 복귀·USD 저장을 현재 출발점으로 삼았다.
기존 1~3일차의 핵심 GUI 실습에 다시 하루씩 배정하지 않고, 남은 계측·모델 출처·단위·버전 기록은 다음 실습에 묶었다.
GUI 조작과 자체 Python 제어, 공식 ROS 2·서버·Kit 패널·C++·RGB 실행은 구분했다.

- 남은 임시 작업 예산: P1 8~12, P2 8~12, P3 12~16, P4 12~16, P5 12~16, P6 4~8, MuJoCo 8, 예비 8~12시간. 합계 72~100시간.
- 기존 하루 4시간·주 5일 가정에서 18~25작업일, 약 4~5주다. 첫 통합 시연 P1+P2는 16~24시간, 앞으로 4~6작업일을 임시 목표로 한다.
- 오늘 쓴 실제 시간은 미측정이며 기존 actual_minutes=0을 유지했다. 새 숫자는 관측된 속도가 아니라 준비·이해·검토·빌드·검증·기록을 포함한 작업 예산이다.
- 다음 작업일은 OpenGL/ImGui 최소 창·격자와 Isaac Python 관절 읽기·작은 제어다. 이후 ROS 2·PAUSE 중 재개·RGB 한 장을 확인하고 최소 서버 왕복으로 연결한다.
- P1 종료와 P2 종료에서 실제 소요와 실패 원인을 바탕으로 재산정한다. 예비 시간·MuJoCo 학습은 합계에 포함하고 동일 시간을 중복 계산하지 않는다.
- tasks.json에 execution_plan과 progress_snapshot을 추가했다. 50개 기존 ID·status·acceptance·evidence·actual_minutes는 유지하고 W01D02·D03에는 이미 확인한 범위와 남은 근거를 메모했다.
- ROADMAP·STATUS·WEEK01·AI_WORKFLOW와 BACKLOG를 같은 계획으로 맞췄다. 보드 생성기는 새 단계별 예산·첫날 진척·다음 작업을 먼저 표시하고 전체 50개 인수 항목을 출력한다.
- 기존 planned_weeks·week/day·planned_hours는 이전 10주·200시간 이력이다. 새 일정은 execution_plan을 기준으로 하며 기존 작업별 4시간을 합산하지 않는다.
- 이 작업은 계획·관리 도구 변경이다. 새 앱 구현·설치·의존성 추가나 실행하지 않은 기능의 완료 처리는 하지 않았다.

### 앞선 GitHub 반영과 구분

README·docs/ARCHITECTURE.md·구상도 PNG/SVG 4개는 사용자 푸시 요청과 GitHub 저장소 접근 허용 이후 main의 563e5985f6007fd5baa36a4b1ac5f21975f76d75 커밋에 반영했다.
원격 파일 SHA와 로컬 파일의 일치, 로컬 main/origin/main 일치를 확인했다. 기존 다른 미커밋 변경은 보존했다.
현재 저장소는 비공개다. 이번 계획 수정은 로컬 변경이며, 앞선 문서 4개 반영을 계획 전체의 원격 동기화나 공개 배포로 표현하지 않는다.

관리 도구 R03의 빈 문자열 evidence 검증과 기존 형식의 R04 입력 범위 문제는 별도 미해결이다.
현재 보드는 주차 필터 없이 모든 ID를 표시하므로 새 일정의 단계 변경으로 인수 항목이 누락되지 않도록 했다.

### 이번 계획 변경의 검증 결과

- 보드 생성 성공: 전체 인수 항목 50개, 상세 행 50개가 원래 ID 순서대로 한 번씩 표시됐다.
- 이전 tasks와 비교해 50개 ID·status·acceptance·evidence·actual_minutes가 모두 동일했다. 실제 시간은 미기록 0분으로 유지했다.
- 단계별 남은 시간 합계 72~100시간, 첫 통합 P1+P2 합계 16~24시간을 확인했다.
- 임시 데이터의 알 수 없는 ID·미배치 인수 항목·합계 불일치·역전된 시간 범위 4개를 새 계획 출력 경로가 모두 거절했다.
- 새 execution_plan이 없는 기존 데이터는 이전 BACKLOG 출력과 일치했다. 새 테스트 파일은 저장소에 추가하지 않았다.
- 수정한 계획 문서·보드의 로컬 링크 14개와 git diff --check가 통과했다.
- 이 검증은 계획 데이터와 문서 생성에 대한 결과이며, 시뮬레이터·서버·UI 기능 실행의 증거가 아니다.

## 2026-11-19-opengl-runtime

사용자가 VS Code에서 단계별로 코드를 적용하고 빌드·실행했다. 프로젝트는 B:\Portfolio\opengl-digital-twin이다.

- 사용자 터미널 화면: GLFW 3.4.0, OpenGL 3.3.0 NVIDIA 560.94, Renderer NVIDIA GeForce RTX 2060/PCIe/SSE2, Closed normally.
- 생성 GLAD 헤더: 2.0.8, gl:core=3.3, 확장 0개·내부 loader 비활성. gl.c·gl.h·KHR 헤더를 확인했다.
- 셰이더 소스·컴파일/링크, VBO·VAO, XY 1m 격자·XYZ 축을 단계별로 추가했고 사용자가 해당 단계까지 진행했으며 원근감이 없다고 보고했다.
- 최초 격자는 고정 등각 시점의 직교 투영이었다. 원근 교체안 이후 현재 GridRenderer.cpp에서 FOV 50도·원근 행렬 반영을 확인했다. 최종 원근 화면·resize는 미확인이다.
- clangd가 빌드 정보를 찾지 못한 로그 확인 후 작업 영역 비활성화를 안내했고 사용자가 편집기 오류 해결을 보고했다. 빌드 실패와 편집기 진단을 구분했다.
- 위 근거는 사용자 로그/보고와 읽기 전용 소스 확인이다. 이번 계획 정리에서 앱을 대신 실행하지 않았다.
- 최소 ImGui·Mac·코드 이해·자기주도 작은 변경 검증은 남아 있어 W07D01을 진행 중으로 기록한다. 실제 학습 시간은 미측정이다.

## 2026-11-19-plan-r3

사용자 요청: "내일은 코드에 대한 이해부터 시작해서 작업하면 될 거 같아. 계획 수정해줘".

- N1 4시간: CMake/main·GLFW/GLAD 45분, 정점/VBO/VAO 45분, 셰이더 45분, 뷰·투영 45분, 작은 변경 검증 45분, 기록 15분.
- 왜 필요한지·빠지면 어떤 일이 생기는지·데이터가 어디로 이동하는지를 작은 단위로 설명한다. 변경 결과를 예측한 뒤 사용자가 직접 수정·실행한다.
- 이해가 부족하면 설명·재현을 우선한다. ImGui·Isaac Python은 이해 확인 이후 N2, ROS 2·RGB는 N3 및 필요한 후속 작업에 배치한다.
- P1 통과 후 첫 통합 시연을 시작한다. 날짜만으로 서버 구현을 시작하지 않는다.
- 기존 72~100시간·P1+P2 16~24시간은 임시 기준을 유지하고 N1/P1/P2 종료 시 재산정한다. 예산을 실제 소요로 바꾸거나 임의 차감하지 않는다.
- 50개 기존 ID·인수 조건을 보존하며 W07D01의 부분 진행 상태·근거만 갱신한다. 나머지 상태·실제 시간은 유지한다.
- 계획·상태·학습/의존성 기록·보드 변경안이다. 앱 소스·빌드 설정·생성기 소스·Git 커밋/푸시 변경은 포함하지 않는다.
