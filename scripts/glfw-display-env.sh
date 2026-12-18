if [ -z "${CSYS_GLFW_ENV_INITIALIZED:-}" ]; then
    runtime_dir="${XDG_RUNTIME_DIR:-}"
    current_uid="$(id -u)"

    if [ -z "$runtime_dir" ] || [ ! -d "$runtime_dir" ] ||
        [ "$(stat -c '%u:%a' "$runtime_dir" 2>/dev/null || true)" != "$current_uid:700" ]; then
        runtime_dir="/tmp/csys-runtime-$current_uid"
        if ! mkdir -p "$runtime_dir" || ! chmod 700 "$runtime_dir"; then
            echo "GLFW: konnte XDG_RUNTIME_DIR nicht anlegen: $runtime_dir" >&2
        elif [ "$(stat -c '%u:%a' "$runtime_dir" 2>/dev/null || true)" = "$current_uid:700" ]; then
            XDG_RUNTIME_DIR="$runtime_dir"
            export XDG_RUNTIME_DIR
        else
            echo "GLFW: XDG_RUNTIME_DIR muss dem aktuellen Benutzer gehören und Modus 700 haben." >&2
        fi
    fi

    if [ -z "${DISPLAY:-}" ]; then
        DISPLAY=:1
        export DISPLAY
    fi

    case "$DISPLAY" in
        :[0-9]*)
            display_num="${DISPLAY#:}"
            display_num="${display_num%%.*}"
            case "$display_num" in
                ''|*[!0-9]*) ;;
                *)
                    display_socket="/tmp/.X11-unix/X$display_num"
                    display_lock="/tmp/.X$display_num-lock"
                    display_running=0
                    if [ -S "$display_socket" ] && [ -f "$display_lock" ]; then
                        read -r display_pid <"$display_lock" || display_pid=""
                        if [ -n "$display_pid" ] && kill -0 "$display_pid" 2>/dev/null; then
                            display_running=1
                        fi
                    fi

                    if [ "$display_running" -eq 0 ]; then
                        if command -v Xvfb >/dev/null 2>&1; then
                            display_log="${XDG_RUNTIME_DIR:-/tmp}/csys-xvfb-$display_num.log"
                            Xvfb "$DISPLAY" -screen 0 1280x720x24 -nolisten tcp \
                                >>"$display_log" 2>&1 &
                            display_pid=$!
                            attempt=0
                            while [ ! -S "$display_socket" ] &&
                                kill -0 "$display_pid" 2>/dev/null &&
                                [ "$attempt" -lt 30 ]; do
                                sleep 0.1
                                attempt=$((attempt + 1))
                            done
                            if [ ! -S "$display_socket" ]; then
                                echo "GLFW: Xvfb konnte DISPLAY=$DISPLAY nicht starten. Details: $display_log" >&2
                            fi
                        else
                            echo "GLFW: Xvfb fehlt. Installiere es mit: sudo apt-get install xvfb" >&2
                        fi
                    fi
                    ;;
            esac
            ;;
    esac

    CSYS_GLFW_ENV_INITIALIZED=1
    export CSYS_GLFW_ENV_INITIALIZED
fi
