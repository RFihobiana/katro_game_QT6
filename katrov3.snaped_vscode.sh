#!/usr/bin/env bash
set -e

# This program is for an user who installed vscode from snap
#
# Why not just running it right away?
# The reason is that snap disturb many environment that qt uses.
# So you have to setup them all before being able to run the app
#
# Note: You must install qt6 before running

TARGET_DIR=build
mkdir -p "$TARGET_DIR"
cd "$TARGET_DIR" || exit

cmake ..
cmake --build .

env -i HOME=$HOME DISPLAY=:0 XAUTHORITY=$XAUTHORITY XDG_RUNTIME_DIR=/run/user/1000 LD_LIBRARY_PATH=/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu ./katroV3


