from __future__ import annotations

from dataclasses import dataclass


HIGH_TEMPERATURE_C = 38.0
HIGH_BPM = 120
LOW_BPM = 50


@dataclass(frozen=True)
class Thresholds:
    high_temperature_c: float = HIGH_TEMPERATURE_C
    high_bpm: int = HIGH_BPM
    low_bpm: int = LOW_BPM


def evaluate_alerts(
    temperature_c: float,
    bpm: int,
    thresholds: Thresholds | None = None,
) -> list[str]:
    limits = thresholds or Thresholds()
    alerts: list[str] = []

    if temperature_c > limits.high_temperature_c:
        alerts.append("high_temperature")
    if bpm > limits.high_bpm:
        alerts.append("high_bpm")
    if bpm < limits.low_bpm:
        alerts.append("low_bpm")

    return alerts


def build_payload(
    patient_id: str,
    timestamp: str,
    temperature_c: float,
    humidity_pct: float,
    bpm: int,
    thresholds: Thresholds | None = None,
) -> dict:
    alerts = evaluate_alerts(
        temperature_c=temperature_c,
        bpm=bpm,
        thresholds=thresholds,
    )

    return {
        "patient_id": patient_id,
        "timestamp": timestamp,
        "temperature_c": round(temperature_c, 1),
        "humidity_pct": round(humidity_pct, 1),
        "bpm": bpm,
        "alerts": alerts,
    }


def enqueue_sample(
    pending_samples: list[dict],
    sample: dict,
    max_samples: int,
) -> list[dict]:
    queue = [*pending_samples, sample]
    overflow = len(queue) - max_samples

    if overflow > 0:
        queue = queue[overflow:]

    return queue


def flush_pending(pending_samples: list[dict]) -> tuple[list[dict], list[dict]]:
    return list(pending_samples), []
