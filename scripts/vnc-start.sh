#!/usr/bin/env bash

set -Eeuo pipefail

DISPLAY_NUM="${VNC_DISPLAY:-1}"
VNC_PORT="${VNC_PORT:-5900}"
NOVNC_PORT="${NOVNC_PORT:-6080}"
STATE_DIR="${XDG_RUNTIME_DIR:-/tmp}/csys-vnc"
PID_DIR="$STATE_DIR"

missing=()
for command in Xvfb fluxbox x11vnc websockify; do
    command -v "$command" >/dev/null 2>&1 || missing+=("$command")
done

if ((${#missing[@]})); then
    echo "Fehlende VNC-Pakete: ${missing[*]}"
    if command -v apt-get >/dev/null 2>&1; then
        echo "Installation mit sudo..."
        sudo apt-get update
        sudo apt-get install -y xvfb fluxbox x11vnc novnc websockify
    else
        echo "Bitte installiere Xvfb, Fluxbox, x11vnc und noVNC manuell." >&2
        exit 1
    fi
fi

mkdir -p "$PID_DIR"
mkdir -p /tmp/.X11-unix

if [[ -f "$PID_DIR/processes" ]]; then
    echo "Eine VNC-Sitzung scheint bereits zu laufen."
    echo "Beende sie zuerst mit: $PWD/scripts/vnc-stop.sh"
    exit 1
fi

for port in "$VNC_PORT" "$NOVNC_PORT"; do
    if command -v ss >/dev/null 2>&1 && ss -ltn "sport = :$port" | grep -q LISTEN; then
        echo "Port $port wird bereits verwendet." >&2
        echo "Beende die alte Sitzung oder setze VNC_PORT/NOVNC_PORT beim Start." >&2
        exit 1
    fi
done

cleanup() {
    kill "${WEBSOCKIFY_PID:-}" "${X11VNC_PID:-}" "${FLUXBOX_PID:-}" 2>/dev/null || true
    if [[ "${REUSE_XVFB:-0}" != "1" ]]; then
        kill "${XVFB_PID:-}" 2>/dev/null || true
    fi
    rm -rf "$PID_DIR"
}
trap cleanup EXIT

XVFB_SOCKET="/tmp/.X11-unix/X${DISPLAY_NUM}"
XVFB_LOCK="/tmp/.X${DISPLAY_NUM}-lock"
REUSE_XVFB=0
XVFB_PID=""

if [[ -S "$XVFB_SOCKET" && -f "$XVFB_LOCK" ]]; then
    read -r XVFB_PID <"$XVFB_LOCK" || XVFB_PID=""
    if [[ "$XVFB_PID" =~ ^[0-9]+$ ]] && kill -0 "$XVFB_PID" 2>/dev/null; then
        REUSE_XVFB=1
        echo "Bestehende Xvfb-Anzeige :$DISPLAY_NUM wird wiederverwendet."
    fi
fi

if [[ "$REUSE_XVFB" != "1" ]]; then
    Xvfb ":$DISPLAY_NUM" -screen 0 1280x720x24 -nolisten tcp \
        >"$PID_DIR/xvfb.log" 2>&1 &
    XVFB_PID=$!

    sleep 1
    if ! kill -0 "$XVFB_PID" 2>/dev/null; then
        echo "Xvfb konnte nicht starten:" >&2
        cat "$PID_DIR/xvfb.log" >&2
        exit 1
    fi
fi

export DISPLAY=":$DISPLAY_NUM"
fluxbox >"$PID_DIR/fluxbox.log" 2>&1 &
FLUXBOX_PID=$!

x11vnc -display ":$DISPLAY_NUM" -noxdamage -nopw -forever -shared \
    -rfbport "$VNC_PORT" -localhost \
    >"$PID_DIR/x11vnc.log" 2>&1 &
X11VNC_PID=$!

websockify --web=/usr/share/novnc \
    "127.0.0.1:$NOVNC_PORT" "127.0.0.1:$VNC_PORT" \
    >"$PID_DIR/websockify.log" 2>&1 &
WEBSOCKIFY_PID=$!

sleep 2

for pid in "$FLUXBOX_PID" "$X11VNC_PID" "$WEBSOCKIFY_PID"; do
    if ! kill -0 "$pid" 2>/dev/null; then
        echo "VNC-Start fehlgeschlagen. Prüfe die Logs in $PID_DIR." >&2
        exit 1
    fi
done

cat >"$PID_DIR/processes" <<EOF
XVFB_PID=$XVFB_PID
REUSE_XVFB=$REUSE_XVFB
FLUXBOX_PID=$FLUXBOX_PID
X11VNC_PID=$X11VNC_PID
WEBSOCKIFY_PID=$WEBSOCKIFY_PID
DISPLAY_NUM=$DISPLAY_NUM
EOF

chmod 600 "$PID_DIR/processes"
trap - EXIT

echo "VNC läuft auf http://localhost:$NOVNC_PORT/vnc.html"
echo "In VS Code: Terminal -> Ports -> Port $NOVNC_PORT öffnen oder aufrufen."
echo "Zum Beenden: $PWD/scripts/vnc-stop.sh"
