"""Render the local project board. No third-party dependencies required."""

import json
from pathlib import Path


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
        f"구현 작업 완료 {completed}/{len(tasks)} · 계획 {planned}시간 · 기록 시간 {actual}분",
        "",
        "모든 항목은 하루 4시간 묶음이다. 작업 안에서 학습·구현·검증·기록을 진행한다.",
        "상태: 예정 → 시작 가능 → 진행 중 → 완료. 장애가 있으면 막힘과 원인을 기록한다.",
        "",
    ]
    for week in range(1, data["planned_weeks"] + 1):
        lines += [f"## {week}주 차", "", "| ID | 작업 | 시간 | 상태 | 완료 조건 |", "|---|---|---:|---|---|"]
        for task in (item for item in tasks if item["week"] == week):
            title = task["title"].replace("|", "\\|")
            condition = task["acceptance"].replace("|", "\\|")
            lines.append(f"| {task['id']} | {title} | {task['planned_hours']}h | {labels[task['status']]} | {condition} |")
        lines.append("")
    (root / "docs/planning/BACKLOG.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"docs/planning/BACKLOG.md updated: {completed}/{len(tasks)} done, {planned} planned hours")


if __name__ == "__main__":
    render(Path(__file__).resolve().parents[1])
