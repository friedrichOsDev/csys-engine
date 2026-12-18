# csys-engine
My own custom game engine with focus on action RPG and quest mechanics.

## VNC Desktop in GitHub Codespaces

Das Start-Skript erstellt einen virtuellen Desktop mit Fluxbox, einen VNC-Server
und noVNC.

```bash
chmod +x scripts/vnc-start.sh scripts/vnc-stop.sh
./scripts/vnc-start.sh
```

Danach öffne in VS Code den Bereich **Ports**, suche Port `6080` und öffne ihn
im Browser. noVNC direkt erreichbar unter:

`http://localhost:6080/vnc.html`

Wenn das Fenster oder die Ports nicht erscheinen, öffne in der VS-Code-Befehls-
palette `Ports: Port weiterleiten`, gib `6080` ein und setze die Sichtbarkeit auf
`Private` oder `Public`. Verwende für die direkte Weiterleitung nicht den
Codespaces-Basis-URL-Pfad; noVNC liegt unter `/vnc.html`.

Die Standardwerte können vor dem Start angepasst werden:

```bash
VNC_DISPLAY=1 VNC_PORT=5900 NOVNC_PORT=6080 ./scripts/vnc-start.sh
```

Die Sitzung beenden:

```bash
./scripts/vnc-stop.sh
```

### GLFW-Fehler ohne Änderung am Run-Button beheben

Wenn GLFW `XDG_RUNTIME_DIR is invalid or not set` oder `Failed to detect any
supported platform` meldet, richte die Umgebung einmalig für interaktive Bash-
Terminals ein:

```bash
chmod +x scripts/install-glfw-display-env.sh
./scripts/install-glfw-display-env.sh
```

Danach alle integrierten Terminals schließen und ein neues öffnen. Der Hook wird
automatisch geladen, setzt ein gültiges `XDG_RUNTIME_DIR` und `DISPLAY=:1` und
startet Xvfb bei Bedarf. Der Run-Button muss nicht angepasst werden. Xvfb muss
installiert sein; bei Bedarf: `sudo apt-get install xvfb`.

### Fehlerbehebung

- **Port 6080 oder 5900 bereits verwendet:** Prüfe vorhandene Dienste mit
  `ss -ltnp | grep -E ':(6080|5900)\b'`. Beende die alte Sitzung mit
  `./scripts/vnc-stop.sh` oder starte mit anderen Ports.
- **`Address already in use` auf IPv6:** Der VNC-Server verwendet absichtlich
  `-localhost`; prüfe zusätzlich `lsof -iTCP:5900 -sTCP:LISTEN`.
- **noVNC zeigt keine Verbindung:** Öffne exakt `/vnc.html`, nicht `/`. Prüfe
  `curl -I http://127.0.0.1:6080/vnc.html` und die Logs unter
  `${XDG_RUNTIME_DIR:-/tmp}/csys-vnc/`.
- **XKB/XKEYBOARD-Warnungen oder `Failed to read: session.*`:** Diese Meldungen
  sind in der Regel nicht kritisch. Das Skript verwendet `-noxdamage` für
  stabilere Bildaktualisierung und erzeugt beim Start keine XKB-Dateien.
- **X11-Socket-Warnung:** `sudo mkdir -p /tmp/.X11-unix && sudo chmod 1777
  /tmp/.X11-unix` sollte nur nötig sein, wenn Xvfb das Socket nicht erstellen kann.
- **Pakete fehlen:** Das Start-Skript führt `sudo apt-get update` und die
  Installation von `xvfb`, `fluxbox`, `x11vnc`, `novnc` und `websockify` aus.
