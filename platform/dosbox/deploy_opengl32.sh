#!/bin/bash
set -e

IMG_PATH="$HOME/games/dosbox-x/w98.img"
MOUNT_VOL="/Volumes/NO NAME"
DLL_SOURCE="minigl32.dll"

echo "=========================================="
echo " Deploying minigl32.dll to Windows 98 Image"
echo "=========================================="

if [ ! -f "$DLL_SOURCE" ]; then
    echo "Error: $DLL_SOURCE not found. Please compile it first."
    exit 1
fi

echo "[1/3] Mounting disk image..."
if ! hdiutil attach "$IMG_PATH"; then
    echo "Error: Failed to mount disk image. Is DOSBox-X still running?"
    exit 1
fi

echo "[2/3] Copying files to all OpenGL/MiniGL driver locations..."
mkdir -p "$MOUNT_VOL/SIERRA/Half-Life/gldrv"
cp "$DLL_SOURCE" "$MOUNT_VOL/WINDOWS/SYSTEM/minigl32.dll"
cp "$DLL_SOURCE" "$MOUNT_VOL/WINDOWS/SYSTEM/opengl32.dll"
cp "$DLL_SOURCE" "$MOUNT_VOL/WINDOWS/SYSTEM/3dfxgl.dll"
cp "$DLL_SOURCE" "$MOUNT_VOL/SIERRA/Half-Life/opengl32.dll"
cp "$DLL_SOURCE" "$MOUNT_VOL/SIERRA/Half-Life/minigl32.dll"
cp "$DLL_SOURCE" "$MOUNT_VOL/SIERRA/Half-Life/3dfxgl.dll"
cp "$DLL_SOURCE" "$MOUNT_VOL/SIERRA/Half-Life/gldrv/3dfxgl.dll"
cp "install_minigl.reg" "$MOUNT_VOL/install_minigl.reg"
echo "      Copy successful to all driver target paths."

echo "[3/3] Unmounting disk image..."
if hdiutil detach "$MOUNT_VOL"; then
    echo "=========================================="
    echo " Deployment successful! You can now launch DOSBox-X."
    echo "=========================================="
else
    echo "Error: Failed to unmount disk image. You might need to manually eject it."
    exit 1
fi
