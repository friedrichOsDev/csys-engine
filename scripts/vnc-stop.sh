#!/usr/bin/env bash

set -Eeuo pipefail

STATE_DIR="${XDG_RUNTIME_DIR:-/tmp}/csys-vnc"
PID_FILE="$STATE_DIR/processes"

if [[ ! -f "$PID_FILE" && -f /tmp/csys-vnc/processes ]]; then
    STATE_DIR=/tmp/csys-vnc
    PID_FILE="$STATE_DIR/processes"
fi

if [[ ! -f "$PID_FILE" ]]; then
    echo "Keine laufende VNC-Sitzung gefunden."
    exit 0
fi

source "$PID_FILE"

for pid in "${WEBSOCKIFY_PID:-}" "${X11VNC_PID:-}" "${FLUXBOX_PID:-}"; do
    if [[ -n "$pid" ]] && kill -0 "$pid" 2>/dev/null; then
        kill "$pid" 2>/dev/null || true
    fi
done

for pid in "${WEBSOCKIFY_PID:-}" "${X11VNC_PID:-}" "${FLUXBOX_PID:-}"; do
    if [[ -n "$pid" ]] && kill -0 "$pid" 2>/dev/null; then
        for _ in {1..20}; do
            kill -0 "$pid" 2>/dev/null || break
            sleep 0.1
        done
        kill -9 "$pid" 2>/dev/null || true
    fi
done

if [[ "${REUSE_XVFB:-0}" != "1" ]] && [[ -n "${XVFB_PID:-}" ]] && kill -0 "$XVFB_PID" 2>/dev/null; then
    kill "$XVFB_PID" 2>/dev/null || true
fi

rm -rf "$STATE_DIR"
echo "VNC-Sitzung beendet."
