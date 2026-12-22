# Build environment setup

The current UI shell needs only a C++20 compiler, CMake, Ninja and Qt 6 Widgets.
The other libraries below are for later stages.

## Windows (MSYS2)

1. Install MSYS2 from https://www.msys2.org and open the **UCRT64** terminal.
2. Update, reopening the terminal if asked and running it again:

       pacman -Syu

3. Install the tools (press Enter at the toolchain prompt, then Y):

       pacman -S --needed git mingw-w64-ucrt-x86_64-{toolchain,cmake,ninja,qt6-base,qt6-multimedia,qt6-serialport,fftw,catch}

4. Hamlib: download `hamlib-w64-<version>.zip` from
   https://github.com/Hamlib/Hamlib/releases and extract it to `C:\dev\hamlib`.
5. Install the Icom USB driver and the Silicon Labs CP210x driver (FT-991A).

Build and run:

    cmake -S . -B build -G Ninja
    cmake --build build
    ./build/skimwave.exe

## Linux (Bazzite with a Fedora distrobox)

On the host, allow serial port access, then reboot:

    grep -q '^dialout:' /etc/group || grep '^dialout:' /usr/lib/group | sudo tee -a /etc/group
    sudo usermod -aG dialout $USER

Create and enter a container (skip if you already have one):

    distrobox create --name fedora-dev --image registry.fedoraproject.org/fedora-toolbox:latest
    distrobox enter fedora-dev

Inside the container:

    sudo dnf install gcc-c++ gdb cmake ninja-build git pkgconf-pkg-config \
      qt6-qtbase-devel qt6-qtmultimedia-devel qt6-qtserialport-devel \
      fftw-devel liquid-dsp-devel hamlib hamlib-devel \
      systemd-devel pulseaudio-libs-devel pulseaudio-utils catch-devel

Build and run:

    cmake -S . -B build-linux -G Ninja
    cmake --build build-linux
    ./build-linux/skimwave

## Flatpak tools (on the host, for later)

    flatpak install flathub org.flatpak.Builder
    flatpak remote-ls flathub | grep -E 'org\.kde\.(Platform|Sdk)'

Install the newest matching 6.x `org.kde.Platform` and `org.kde.Sdk`.
The project has no Flatpak manifest yet.
