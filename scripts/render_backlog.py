"""Render the local project board. No third-party dependencies required."""

import json
import math
from pathlib import Path


def cell(value: str) -> str:
    return value.replace("|", "\\|").replace("\n", " ")


def current_plan_lines(data: dict, labels: dict) -> list[str]:
    plan = data["execution_plan"]
    phases = plan["phases"]
    tasks = data["tasks"]
    ids = {task["id"] for task in tasks}
    phase_ids = [phase["id"] for phase in phases]
    if not phases or len(phase_ids) != len(set(phase_ids)):
        raise ValueError("Execution phases must be present and unique")
    covered = set()
    for phase in phases:
        hours = phase["remaining_hours"]
        if len(hours) != 2 or any(
            type(value) not in (int, float) or not math.isfinite(value) or value < 0
            for value in hours
        ) or hours[0] > hours[1]:
            raise ValueError(f"Invalid remaining hours: {phase['id']}")
        if not set(phase["task_ids"]) <= ids:
            raise ValueError(f"Unknown task in phase: {phase['id']}")
        covered.update(phase["task_ids"])
    pending = {task["id"] for task in tasks if task["status"] != "done"}
    if not pending <= covered:
        raise ValueError(f"Unscheduled pending tasks: {sorted(pending - covered)}")
    low, high = [sum(phase["remaining_hours"][i] for phase in phases) for i in (0, 1)]
    if [low, high] != plan["remaining_hours"]:
        raise ValueError("Remaining total does not match phase budgets")
    daily = data["hours_per_day"]
    if daily <= 0:
        raise ValueError("Daily budget must be positive")
    actual = sum(task["actual_minutes"] for task in tasks)
    completed = sum(task["status"] == "done" for task in tasks)
    snapshot = data["progress_snapshot"]
    first_low, first_high = plan["first_integration_hours"]
    lines = [
        f"## 현재 계획 {plan['revision']} — {plan['revised_on']}",
        "",
        f"남은 임시 예산 **{low}~{high}시간** · 하루 {daily}시간 기준 **{math.ceil(low / daily)}~{math.ceil(high / daily)}작업일**",
        "",
        f"첫 통합 시연: 앞으로 {first_low}~{first_high}시간. {plan['basis']}",
        "",
        plan["estimate_includes"],
        "",
        "학습 시간: 미기록 (actual_minutes=0)." if actual == 0 else f"기록된 학습 시간: {actual}분.",
        "",
        f"## {snapshot['date']} 확인한 진척",
        "",
    ]
    lines += [f"- 기본 실행 확인: {item}" for item in snapshot["verified_runtime"]]
    lines += [f"- 설계·문서 완료: {item}" for item in snapshot["documentation_completed"]]
    lines += ["", snapshot["note"], "", "아직 미검증: " + " · ".join(snapshot["not_yet_verified"]), ""]
    lines += ["## 단계별 남은 예산", "", "| 단계 | 시간 | 통과 결과 | 관련 인수 ID |", "|---|---:|---|---|"]
    for phase in phases:
        minimum, maximum = phase["remaining_hours"]
        budget = f"{minimum}시간" if minimum == maximum else f"{minimum}~{maximum}시간"
        lines.append(f"| {phase['id']}. {cell(phase['title'])} | {budget} | {cell(phase['outcome'])} | {', '.join(phase['task_ids'])} |")
    lines += ["", plan["phase_reference_note"], "", "## 다음 3작업일", "", "| 순서 | 예산 | 작업 | 결과물 |", "|---|---:|---|---|"]
    for session in plan["next_sessions"]:
        lines.append(f"| {session['id']} | {session['hours']}시간 | {cell(session['title'])} | {cell(session['goal'])} |")
    lines += ["", "실행 절차는 [WEEK01.md](WEEK01.md), 전체 판단은 [ROADMAP.md](ROADMAP.md)를 따른다.", ""]
    lines += [f"- 재산정: {item}" for item in plan["review_points"]]
    lines += [
        "", "## 상세 인수 목록 — 이전 ID 순", "",
        f"인수 조건 전체 충족 {completed}/{len(tasks)}개. 이 수치는 프로젝트 진척률이나 오늘 한 일의 비율이 아니다.",
        "", plan["legacy_note"], "",
        "상태: 예정 → 시작 가능 → 진행 중 → 완료. 장애가 있으면 막힘과 원인을 기록한다.", "",
        "| ID | 작업 | 상태 | 완료 조건 | 현재 메모 |", "|---|---|---|---|---|",
    ]
    for task in tasks:
        lines.append(f"| {task['id']} | {cell(task['title'])} | {labels[task['status']]} | {cell(task['acceptance'])} | {cell(task.get('progress_note', '—'))} |")
    lines.append("")
    return lines


def render(root: Path) -> None:
    data = json.loads((root / "docs/planning/tasks.json").read_text(encoding="utf-8"))
    tasks = data["tasks"]
    labels = {
        "planned": "예정",
        "ready": "시작 가능",
        "in_progress": "진행 중",
        "blocked": "막힘",
        "done": "완료",
    }
    ids = [task["id"] for task in tasks]
    if len(ids) != len(set(ids)):
        raise ValueError("Duplicate task IDs")
    for task in tasks:
        if task["status"] not in labels:
            raise ValueError(f"Unknown status: {task['id']}")
        if task["status"] == "done" and not task["evidence"]:
            raise ValueError(f"Completion evidence required: {task['id']}")
    completed = sum(task["status"] == "done" for task in tasks)
    planned = sum(task["planned_hours"] for task in tasks)
    actual = sum(task["actual_minutes"] for task in tasks)
    lines = [
        "# 작업 보드",
        "",
        "기준: docs/planning/tasks.json. 수정 후 `python scripts/render_backlog.py`로 갱신한다.",
        "",
    ]
    if "execution_plan" in data:
        lines += current_plan_lines(data, labels)
        low, high = data["execution_plan"]["remaining_hours"]
        summary = f"{low}-{high} provisional remaining hours"
    else:
        lines += [
            f"구현 작업 완료 {completed}/{len(tasks)} · 계획 {planned}시간 · 기록 시간 {actual}분", "",
            "모든 항목은 하루 4시간 묶음이다. 작업 안에서 학습·구현·검증·기록을 진행한다.",
            "상태: 예정 → 시작 가능 → 진행 중 → 완료. 장애가 있으면 막힘과 원인을 기록한다.", "",
        ]
        for week in range(1, data["planned_weeks"] + 1):
            lines += [f"## {week}주 차", "", "| ID | 작업 | 시간 | 상태 | 완료 조건 |", "|---|---|---:|---|---|"]
            for task in (item for item in tasks if item["week"] == week):
                lines.append(f"| {task['id']} | {cell(task['title'])} | {task['planned_hours']}h | {labels[task['status']]} | {cell(task['acceptance'])} |")
            lines.append("")
        summary = f"{planned} legacy planned hours"
    (root / "docs/planning/BACKLOG.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"docs/planning/BACKLOG.md updated: {completed}/{len(tasks)} acceptance items done, {summary}")


if __name__ == "__main__":
    render(Path(__file__).resolve().parents[1])
