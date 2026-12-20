#!/bin/sh
# .devcontainer/claude-code/install.sh

# create the claude code config directory, which holds {.claude.json} too because of
# {CLAUDE_CONFIG_DIR}, before the volume is mounted on it: a new volume takes its owner
# from the directory it is mounted on, so this makes the volume writable by the remote user
set -e
mkdir -p "$_REMOTE_USER_HOME/.claude"
chown "$_REMOTE_USER:$_REMOTE_USER" "$_REMOTE_USER_HOME/.claude"

# end of file
