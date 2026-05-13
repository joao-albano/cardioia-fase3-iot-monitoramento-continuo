from __future__ import annotations

import json
from pathlib import Path

import pytest

from scripts.cardioia_logic import (
    build_payload,
    enqueue_sample,
    evaluate_alerts,
    flush_pending,
)


PROJECT_ROOT = Path(__file__).resolve().parents[1]


def test_build_payload_includes_required_fields():
    payload = build_payload(
        patient_id="paciente001",
        timestamp="2026-05-12T21:30:00Z",
        temperature_c=36.8,
        humidity_pct=52.3,
        bpm=78,
    )

    assert payload["patient_id"] == "paciente001"
    assert payload["timestamp"] == "2026-05-12T21:30:00Z"
    assert payload["temperature_c"] == 36.8
    assert payload["humidity_pct"] == 52.3
    assert payload["bpm"] == 78
    assert payload["alerts"] == []


@pytest.mark.parametrize(
    ("temperature_c", "bpm", "expected"),
    [
        (38.4, 82, ["high_temperature"]),
        (36.7, 125, ["high_bpm"]),
        (36.7, 48, ["low_bpm"]),
        (38.2, 130, ["high_temperature", "high_bpm"]),
    ],
)
def test_evaluate_alerts_applies_thresholds(temperature_c, bpm, expected):
    assert evaluate_alerts(temperature_c=temperature_c, bpm=bpm) == expected


def test_offline_queue_respects_limit_by_dropping_oldest():
    pending = []

    for index in range(4):
        pending = enqueue_sample(
            pending_samples=pending,
            sample={"seq": index},
            max_samples=3,
        )

    assert pending == [{"seq": 1}, {"seq": 2}, {"seq": 3}]


def test_flush_pending_returns_sent_and_clears_queue():
    pending = [{"seq": 1}, {"seq": 2}]

    sent, remaining = flush_pending(pending)

    assert sent == [{"seq": 1}, {"seq": 2}]
    assert remaining == []


def test_required_delivery_files_exist():
    expected_files = [
        PROJECT_ROOT / "README.md",
        PROJECT_ROOT / "config" / "topics_mqtt.md",
        PROJECT_ROOT / "document" / "relatorio_parte1_edge_computing.md",
        PROJECT_ROOT / "document" / "relatorio_parte2_mqtt_dashboard.md",
        PROJECT_ROOT / "src" / "esp32" / "cardioia_monitoramento" / "cardioia_monitoramento.ino",
        PROJECT_ROOT / "src" / "nodered" / "flows_cardioia_fase3.json",
    ]

    missing = [str(path.relative_to(PROJECT_ROOT)) for path in expected_files if not path.exists()]
    assert missing == []


def test_nodered_flow_contains_mqtt_and_dashboard_nodes():
    flow_path = PROJECT_ROOT / "src" / "nodered" / "flows_cardioia_fase3.json"
    flow = json.loads(flow_path.read_text())

    node_types = {node["type"] for node in flow}

    assert "mqtt in" in node_types
    assert "ui_chart" in node_types
    assert "ui_gauge" in node_types
    assert "ui_text" in node_types


def test_readme_mentions_external_services_and_deliverables():
    readme = (PROJECT_ROOT / "README.md").read_text()

    assert "Wokwi" in readme
    assert "Node-RED" in readme
    assert "MQTT" in readme
    assert "HiveMQ" in readme
