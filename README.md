# wayshell-blanker

A minimal screen blanker for Wayland compositors that support the
[wlr-layer-shell](https://wayland.app/protocols/wlr-layer-shell-unstable-v1)
protocol (e.g. Sway, Hyprland, niri).

When launched it covers every monitor with a solid black overlay and grabs
exclusive keyboard focus. Any key press or mouse click dismisses it and
returns focus to the previously active window.

This is my alternative to using swaylock with the no-password patch since
I needed something to just black-out my OLED monitor during idle periods
on my HTPC and didn't like specifically having to hit enter.

## Dependencies

| Library | pkg-config name | Common package name |
|---------|-----------------|---------------------|
| GTK 4 | `gtk4` | `gtk4` / `libgtk-4-dev` |
| gtk4-layer-shell | `gtk4-layer-shell` or `gtk4-layer-shell-0` | `gtk4-layer-shell` / `libgtk4-layer-shell-dev` |

### Installing dependencies

**Arch Linux**
```sh
pacman -S gtk4 gtk4-layer-shell
```

**Debian / Ubuntu**
```sh
apt install libgtk-4-dev libgtk4-layer-shell-dev
```

**Fedora**
```sh
dnf install gtk4-devel gtk4-layer-shell-devel
```

**Alpine**
```sh
apk add gtk4.0-dev gtk4-layer-shell-dev
```

> **Note:** gtk4-layer-shell may not be in older distribution repositories.
> You can build it from source at <https://github.com/wmww/gtk4-layer-shell>.

## Building

```sh
make
```

The `check-deps` step runs automatically and will report any missing
`pkg-config` packages before attempting to compile.

## Installation

```sh
make install              # installs to /usr/local/bin by default
make install PREFIX=~/.local
```

## Usage

Right now, I just implement this using swayidle.


```sh
swayidle timeout 180 'wayshell-blanker'
```

Press any key or click anywhere to dismiss the blank screen.

## Uninstalling

```sh
make uninstall
```

## License

Public domain / no license. Do whatever you want with it.
