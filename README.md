# On-Chip SDK

This project represents Ubilite's SDK that the user needs to develop his own
on-chip application based on the available public APIs.

## Hierarchy

The following are some important directories that the SDK user should be aware of:

```bash
on-chip-sdk
│
├── apps                          # Directory containing example applications          
│   └── network_public_api_usage  # An application that is built on `main_app_sta`
│       ├── user_app_config.cmake # Configurable options for this application
│       ├── CMakeLists.txt        # The build rules for this application
│       ├── inc                   # Contains the application headers
│       └── src                   # Contains the application sources
│
├── cmake                                                  
│   └── Userconfig.cmake          # The user configuration (board, mac address, ...)
│
├── lib                           # Directory that contains all the pre-compiled libraries and public headers
│   │
│   └── mac80211                  # The Wi-Fi stack
│       ├── inc
│       │   └── ub_sdk
│       │       └── ub_wlan.h     # The header files that contain the public APIs of WLAN
│       └── titan
│           └── libmac80211.a     # An archive of the Wi-Fi stack for Titan builds
```

## Writing an application

To write a new application:

1. create a folder under `apps` with the desired application name, example: `my_new_app`.
2. create a `CMakeLists.txt` file with the correct `LNAME` inside it (ref: `network_public_api_usage`)
3. create a source file in `src` called `main.c` having the function `void user_app_init()` implemented
4. refer to the public APIs under `ub_sdk/**` to include the necessary headers and utilize the APIs.
5. write an application using the APIs

## Configuration

Before building a new or existing application, you need to complete the configuration:

1. Open ``cmake/Userconfig.cmake``.
2. Make sure the desired application, new or existing, is listed in ``APP_LIST``.
3. Set ``APP_NAME`` to the desired application.
4. Make sure to set the target board using ``USER_TARGET_VERSION``.

Example:

```cmake
set(USER_TARGET_VERSION ${TITAN_SOC})
set(ACTIVE_APP          network_public_api_usage)
```

## Building

Make sure you choose `UBILITE` as a build target, and press the `build` button.

## Building Documentation

### Prerequisites

1. Doxygen
2. Python3 and pip

### Steps to Generate Documentation

1. Navigate to the `Documentation` directory.

```bash:
cd Documentation
```

2. Execute the following commands to generate the documentation:

```bash
make setup    # Install the required packages
make html     # Generate HTML documentation
```

After running the above commands, you can preview the documentation by opening the following file in your browser: `Documentation/build/html/index.html`