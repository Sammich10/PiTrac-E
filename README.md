# PiTrac E

PiTrac E is an experimental personal project inspired by the PiTrac project (see here: https://github.com/PiTracLM/PiTrac)

## Development Guide

PiTrac-E software is developed using a Yocto SDK installed within a containerized build environment. 

### Windows Host

To setup the development environment on a Windows host machine, you will need WSL installed with Podman. A WSL installation guide from microsoft can be found [here](https://learn.microsoft.com/en-us/windows/wsl/install). 

### Linux (or other Unix-like) Host

To setup the development environment on a Unix-Like host machine, you will need Podman installed.

### Installing up the container

Once you are in a linux environment, either natively or through WSL, the `run-container` script can be executed to build or download the container image and enter into it. You can either run it with the `--build` option to build the container from the Containerfile, or the `--fetch` option to fetch it remotely from the github registry. The container will have the Yocto SDK already installed in it.

### Setting up the container

Once in the build container, simply source the `setup-env` file

`. setup-env`

And you should see an output similar to:

`SDK environment sourced successfully.`

`Cross compiler: aarch64-pitrac-linux-gcc  -mcpu=cortex-a76+crypto -mbranch-protection=standard -fstack-protector-strong  -O2 -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -Werror=format-security --sysroot=/tmp/pitrac/5.0.12/sysroots/cortexa76-pitrac-linux` 

`Target: arm64`

### Custom environment parameters

When first setting up your development environment, after sourceing the `setup-env` script, the `dev-env` file will be created from the `dev-env.example` file. This file is used for environment variables specific to your setup (Pi IP, CMake build parameters, etc). It is suggested you update these for your specific development. You can, of course, add other environment variables here too as you see fit. Simply source `dev-env` again when you've made the appropriate changes. This file is not tracked by Git, it is for your specific environment/setup.
