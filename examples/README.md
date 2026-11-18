# 이전 셔틀 설계 예시

이 폴더의 JSON 3개는 MuJoCo 로봇팔 계획으로 변경하기 전의 셔틀 데이터 계약 초안이다.
현재 로봇 모델·어댑터·자동 시험의 입력이나 실행 가능한 예제로 사용하지 않는다.
JSON 내용은 승인된 문서 정리 범위에서 변경하지 않고 보존했다.

- scene.json: 이전 box 기반 5m 레일과 셔틀 장면.
- telemetry.json: 이전 셔틀 위치·속도·상태 표본.
- move_to_2m.scenario.json: 이전 셔틀의 2m 이동 시험 초안.

현재 규약은 [구조와 데이터 규약](../docs/ARCHITECTURE.md), 작업 범위는 [로드맵](../docs/planning/ROADMAP.md)을 따른다.
로봇용 모델·메시지·시험 예제는 해당 구현 작업에서 별도 diff 검토·승인 후 추가한다.
