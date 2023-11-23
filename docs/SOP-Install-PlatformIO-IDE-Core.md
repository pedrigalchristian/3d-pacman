# How to install PlatformIO IDE + Core:

## 1. Install PlatformIO IDE

1.1 Go to Extensions on VS Code

1.2 Search for PlatformIO and Install

## 2. Install PlatformIO Core

2.1 Run the installer script by running this [command](https://docs.platformio.org/en/latest/core/installation/methods/installer-script.html)

```
curl -fsSL -o get-platformio.py https://raw.githubusercontent.com/platformio/platformio-core-installer/master/get-platformio.py
python3 get-platformio.py
```

2.2 Add shell [commands](https://docs.platformio.org/en/latest/core/installation/shell-commands.html#piocore-install-shell-commands) (i.e. be able to run `pio` commands on any shell) by adding these symlinks:

```
ln -s ~/.platformio/penv/bin/platformio ~/.local/bin/platformio
ln -s ~/.platformio/penv/bin/pio ~/.local/bin/pio
ln -s ~/.platformio/penv/bin/piodebuggdb ~/.local/bin/piodebuggdb
```
