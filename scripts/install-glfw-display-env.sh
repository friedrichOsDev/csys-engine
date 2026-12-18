#!/usr/bin/env bash

set -Eeuo pipefail

hook="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)/glfw-display-env.sh"
bashrc="$HOME/.bashrc"
touch "$bashrc"

if ! grep -Fq "$hook" "$bashrc"; then
    printf '\n# csys-engine GLFW display environment\nif [[ -r %q ]]; then source %q; fi\n' \
        "$hook" "$hook" >>"$bashrc"
fi

echo "GLFW-Umgebung ist in $bashrc eingerichtet."
echo "Schließe die integrierten Terminals und öffne ein neues, damit die Änderungen gelten."
