	# Real-Time Operating Systems (RTOS)

# 1. Operating Systems

An **Operating System (OS)** is system software that manages computer hardware and provides services to application programs.

Examples:

- Windows
    
- Linux
    
- macOS
    

An operating system acts as an intermediary between application software and computer hardware.

### Hardware resources managed by an OS

|Hardware|Responsibility|
|---|---|
|CPU|Manages processing resources|
|RAM|Manages memory allocation|
|Storage|Manages files and storage devices|
|Keyboard|Handles input devices|
|Display|Manages display interfaces|
|Network Interface|Manages network communication|

The operating system provides an environment in which multiple applications can execute while sharing hardware resources.

# 2. Real-Time Operating Systems (RTOS)

An **RTOS (Real-Time Operating System)** is an operating system designed to execute tasks within predictable timing constraints.

Unlike a general-purpose operating system, whose primary objective is overall system performance and resource utilization, an RTOS emphasizes predictable and bounded response times.

### General-Purpose OS vs RTOS

|Feature|General-Purpose OS|RTOS|
|---|---|---|
|Primary objective|Overall system performance|Timing predictability|
|Scheduling|General workload optimization|Real-time requirements|
|Response time|May vary significantly|Designed to be bounded|
|Task priority|Supported|Central to scheduling|
|Determinism|Not always guaranteed|Important design objective|
|Typical application|Desktop computers|Embedded control systems|

## 2.1 Types of Real-Time Systems

Real-time systems are classified according to how they handle deadlines.

There are three major types:

1. Hard Real-Time System
    
2. Firm Real-Time System
    
3. Soft Real-Time System
    

|Type|Deadline behavior|Consequence of missing deadline|
|---|---|---|
|Hard Real-Time|Must never miss a deadline|System failure or unacceptable operation|
|Firm Real-Time|Late results have no value|Functional or quality loss|
|Soft Real-Time|Occasional deadline misses are tolerated|Reduced performance or quality|

### A. Hard Real-Time System

A hard real-time system must complete its operation within a specified deadline.

Missing a deadline is considered a system failure.

Examples:

- Aircraft flight control systems
    
- Automotive airbag deployment
    
- Critical industrial protection systems
    

### B. Firm Real-Time System

A firm real-time system requires results before a deadline. However, occasional missed deadlines do not necessarily cause total system failure.

A result delivered after its deadline becomes useless.

Examples:

- Industrial inspection systems
    
- Real-time image processing
    
- Some automated manufacturing systems
    

### C. Soft Real-Time System

A soft real-time system can tolerate occasional deadline misses.

However, missing deadlines reduces system performance or quality.

Examples:

- Audio streaming
    
- Video playback
    
- Multimedia applications
    

## 2.2 Determinism

**Determinism** means that a system behaves predictably under defined operating conditions.

In an RTOS, determinism particularly concerns execution time, scheduling delays, interrupt latency, and response time.

Consider a task that requires 2 ms of CPU execution time.

- Best-case execution time: 2 ms
    
- Worst-case execution time: 2 ms
    

However, its actual response time may be longer because the task could be waiting for:

- CPU access
    
- Higher-priority tasks
    
- Interrupt handling
    
- Synchronization
    
- Shared resource availability
    

A deterministic system aims to establish meaningful upper bounds for these delays.

### Important Timing Terms

|Term|Meaning|
|---|---|
|BCET|Best-Case Execution Time|
|WCET|Worst-Case Execution Time|
|Response Time|Time between an event occurring and the corresponding response being completed|
|Latency|Delay between an event and the beginning of its response|
|Deadline|Maximum permitted time to complete an operation|
|Jitter|Variation in the timing of an event or operation|

**Important:** WCET is not necessarily the same as the total response time. Response time also includes waiting, scheduling, and other delays.

Determinism is one of the most important principles in real-time system design.

# 3. RTOS Architecture

An RTOS generally consists of several major components.

|Component|Responsibility|
|---|---|
|Kernel|Core operating system functionality|
|Scheduler|Determines which task executes|
|Task Management|Creates, deletes, and manages tasks|
|Interrupt Management|Handles hardware interrupts|
|Synchronization|Coordinates access to shared resources|
|IPC|Enables communication between tasks|
|Memory Management|Manages memory resources|
|Timer Management|Handles timing events|
|Device Drivers|Provides interfaces to hardware peripherals|

## 3.1 Kernel

The kernel is the central component of an operating system.

It manages the fundamental operations required to execute multiple tasks.

### Kernel Responsibilities

- Task Management
    
- Scheduling
    
- Context Switching
    
- Synchronization
    
- Inter-Task Communication
    
- Timing Services
    
- Resource Management
    

An RTOS kernel is generally smaller than a desktop operating system kernel, although the actual size and functionality depend on its implementation and configuration.

### Examples of RTOS Implementations

|RTOS|Description|
|---|---|
|Zephyr|Modular RTOS with a broad collection of kernel services, device drivers, and hardware support|
|FreeRTOS|Lightweight real-time kernel widely used in embedded systems|
|ThreadX|Real-time operating system providing scheduling and synchronization services|

# 4. Zephyr RTOS

Zephyr is an open-source real-time operating system designed primarily for resource-constrained embedded devices.

It provides:

- Multithreading
    
- Preemptive and cooperative scheduling
    
- Interrupt management
    
- Device drivers
    
- Device Tree hardware descriptions
    
- Synchronization mechanisms
    
- Inter-Process Communication
    
- Memory management
    
- Power management
    
- Networking support
    

Zephyr uses a modular architecture. Applications enable the required functionality through configuration.

# 5. Zephyr Project Structure

A typical Zephyr application can be organized as follows:

```
zephyr-learn/
│
└── project/
    │
    ├── CMakeLists.txt
    ├── prj.conf
    │
    ├── boards/
    │   └── <board>.overlay
    │
    ├── include/
    │   └── app_config.h
    │
    ├── src/
    │   ├── main.c
    │   │
    │   ├── gpio/
    │   │   ├── gpio_app.c
    │   │   └── gpio_app.h
    │   │
    │   ├── adc/
    │   │   ├── adc_app.c
    │   │   └── adc_app.h
    │   │
    │   ├── uart/
    │   │   ├── uart_app.c
    │   │   └── uart_app.h
    │   │
    │   ├── i2c/
    │   ├── spi/
    │   └── pwm/
    │
    └── build/
```

### Important Project Files

|File|Responsibility|
|---|---|
|`CMakeLists.txt`|Defines the application build configuration|
|`prj.conf`|Enables and configures Zephyr features|
|`*.overlay`|Modifies the board's Devicetree description|
|`main.c`|Application entry point|
|`include/`|Contains application header files|
|`src/`|Contains application source files|
|`build/`|Contains generated build artifacts|

The folder organization is flexible. You can organize application source files according to your project requirements.

## 5.1 CMakeLists.txt

CMake is the build-system configuration tool used by Zephyr.

A basic `CMakeLists.txt`:

```
cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(project_name)

target_sources(app PRIVATE src/main.c)
```

### Understanding the Statements

|Statement|Purpose|
|---|---|
|`cmake_minimum_required()`|Specifies the minimum CMake version|
|`find_package(Zephyr)`|Loads Zephyr's build system|
|`project()`|Defines the application project|
|`target_sources()`|Adds source files to the application target|

If the application has multiple source files:

```
target_sources(app PRIVATE
    src/main.c
    src/gpio/gpio_app.c
    src/adc/adc_app.c
    src/uart/uart_app.c
)
```

## 5.2 prj.conf

`prj.conf` is the application configuration file.

It determines which Zephyr features are enabled and allows configuration of kernel services and drivers.

Example:

```
CONFIG_GPIO=y
CONFIG_ADC=y
CONFIG_SERIAL=y
CONFIG_PRINTK=y
```

Here:

| Configuration     | Purpose                               |
| ----------------- | ------------------------------------- |
| `CONFIG_GPIO=y`   | Enables GPIO driver support           |
| `CONFIG_ADC=y`    | Enables ADC driver support            |
| `CONFIG_SERIAL=y` | Enables serial support                |
| `CONFIG_PRINTK=y` | Enables kernel printing functionality |

The exact configuration requirements depend on the application and board.

# 6. Devicetree in Zephyr

Devicetree is a hardware description mechanism used by Zephyr to describe the hardware available on a development board.

It provides information about:

- Hardware peripherals
    
- GPIO controllers
    
- Pin connections
    
- Interrupt connections
    
- Clock sources
    
- ADC channels
    
- I2C and SPI devices
    
- Peripheral configurations
    

Instead of hardcoding hardware details throughout the application, we describe the hardware using Devicetree.

Zephyr processes the Devicetree during the build process and generates information that can be accessed through C macros.

## 6.1 Devicetree Overlay

A Devicetree overlay is an additional Devicetree source file that modifies or extends the existing board Devicetree.

For example:

```
project/
│
├── CMakeLists.txt
├── prj.conf
├── app.overlay
└── src/
    └── main.c
```

The application overlay is commonly named `app.overlay`.

Board-specific overlays can also be used when different hardware configurations are required.

### Important Concept

An overlay does not replace the entire original board description.

Instead, it modifies matching nodes or adds new nodes to the existing Devicetree.

## 6.2 Devicetree Basic Syntax

Example:

```
/ {
    example_node {
        status = "okay";
    };
};
```

### A. Root Node

```
/ {
};
```

The root node is the top-level node of the Devicetree.

All other nodes exist inside the root node.

### B. Child Node

```
/ {
    soc {
    };
};
```

Here, `soc` is a child node of the root node.

It generally represents the System on Chip.

### C. Node Label

```
gpio_example: gpio_controller {
};
```

There are two separate identifiers:

- `gpio_example` is the node label.
    
- `gpio_controller` is the node name.
    

The label allows the node to be referenced elsewhere.

For example:

```
&gpio_example {
    status = "okay";
};
```

In C:

```
#define GPIO_NODE DT_NODELABEL(gpio_example)
```

### D. Properties

Example:

```
reg = <0x50000000 0x400>;
status = "okay";
compatible = "example,gpio";
```

|Property|Meaning|
|---|---|
|`reg`|Describes a device's register address and size|
|`status`|Indicates whether the device is enabled|
|`compatible`|Identifies the device type for matching a binding|
|`label`|Optional descriptive property|

These properties are interpreted according to their corresponding Devicetree bindings.

**Important:** These are illustrative properties. You should not create a fake GPIO controller node in an application overlay. GPIO controllers and their register definitions should normally come from the SoC and board Devicetree descriptions.

## 6.3 How Overlay Merging Works

Consider the original board Devicetree:

```
/ {
    leds {
        led_0 {
            status = "okay";
        };
    };
};
```

Now suppose the application overlay contains:

```
/ {
    leds {
        led_0 {
            status = "disabled";
        };
    };
};
```

After merging, the resulting node has:

```
/ {
    leds {
        led_0 {
            status = "disabled";
        };
    };
};
```

The overlay modifies the matching node rather than replacing the entire board description.

This process is called **Devicetree overlay merging**.

## 6.4 Devicetree Syntax Reference

|Syntax|Meaning|
|---|---|
|`/`|Root node|
|`{ }`|Defines a node's contents|
|`;`|Terminates a property or node declaration|
|`:`|Defines a node label|
|`&`|References an existing node|
|`=`|Assigns a property value|
|`< >`|Defines integer cells|
|`[ ]`|Defines byte arrays|
|`" "`|Defines strings|
|`,`|Separates values|
|`/include/`|Includes another DTS file|
|`/delete-node/`|Deletes a node|
|`/delete-property/`|Deletes a property|
|`/omit-if-no-ref/`|Conditionally omits an unreferenced node|

# 7. Adding GPIO Devices Through Devicetree

GPIO devices are commonly described using GPIO-related Devicetree bindings.

Two commonly used compatible identifiers are:

- `gpio-leds`
    
- `gpio-keys`
    

## 7.1 GPIO Output: LED

Suppose the board already defines an LED node named `led0`.

We can create an application-specific alias:

```
/ {
    aliases {
        app-led = &led0;
    };
};
```

### Understanding the code

|Element|Meaning|
|---|---|
|`aliases`|Special Devicetree node for defining aliases|
|`app-led`|Application-defined alias|
|`&led0`|Reference to an existing LED node|

In C:

```
#define APP_LED_NODE DT_ALIAS(app_led)
```

Zephyr converts hyphens in Devicetree alias names into underscores when used in the corresponding C macros.

## 7.2 GPIO Input: Button

We can also create an alias for a predefined button.

```
/ {
    aliases {
        app-led = &led0;
        app-button = &sw0;
    };
};
```

In C:

```
#define APP_LED_NODE    DT_ALIAS(app_led)
#define APP_BUTTON_NODE DT_ALIAS(app_button)
```

Here:

- `led0` is an existing board LED node.
    
- `sw0` is an existing board button node.
    

The actual node labels depend on the board.

## 7.3 Custom GPIO Pin Selection

Instead of using predefined board LEDs and buttons, we can describe our own GPIO connections.

Example:

```
#include <zephyr/dt-bindings/gpio/gpio.h>

/ {
    leds {
        compatible = "gpio-leds";

        my_led: led_1 {
            gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
        };
    };

    buttons {
        compatible = "gpio-keys";

        my_button: button_1 {
            gpios = <&gpioc 13
                    (GPIO_PULL_DOWN | GPIO_ACTIVE_HIGH)>;
        };
    };

    aliases {
        my-led = &my_led;
        my-button = &my_button;
    };
};
```

**Note:** `gpioa` and `gpioc` are illustrative controller labels for an STM32-style example. The actual labels and supported pin configurations must be verified against the selected board's Devicetree.

### GPIO Binding Definitions

The following header provides GPIO-related definitions:

```
#include <zephyr/dt-bindings/gpio/gpio.h>
```

|Definition|Meaning|
|---|---|
|`GPIO_ACTIVE_HIGH`|The signal is logically active when physically HIGH|
|`GPIO_ACTIVE_LOW`|The signal is logically active when physically LOW|
|`GPIO_PULL_UP`|Enables a pull-up configuration|
|`GPIO_PULL_DOWN`|Enables a pull-down configuration|

These definitions are used in Devicetree GPIO specifications.

## 7.4 Understanding `leds` and `buttons`

Consider:

```
leds {
    compatible = "gpio-leds";
};
```

There are two important elements.

**Node name:**

`leds` is the node name.

You can choose a different node name.

**Compatible:**

`compatible = "gpio-leds";`

The compatible property identifies the type of device represented by the node.

Zephyr uses the compatible identifier to match the appropriate Devicetree binding.

|Element|Meaning|
|---|---|
|`my_gpio_devices`|User-defined node name|
|`compatible`|Standard Devicetree property|
|`"gpio-leds"`|Predefined compatible for GPIO-controlled LEDs|
|`"gpio-keys"`|Predefined compatible for GPIO-controlled keys and buttons|

You can change the node name, but the compatible identifier must match an existing binding when you want Zephyr's corresponding driver or binding behavior.

## 7.5 Understanding `my_led: led_1`

Consider:

```
my_led: led_1 {
    gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
};
```

There are two separate identifiers.

**Node label:**

`my_led`

**Node name:**

`led_1`

The colon separates the node label from the node name.

The node label is used to reference the node elsewhere.

For example:

```
aliases {
    status-led = &my_led;
};
```

You could rename the label:

```
status_led: led_1 {
    gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
};
```

Now you must reference it using:

```
&status_led
```

Remember:

- `my_led` is the node label.
    
- `led_1` is the node name.
    
- `&my_led` references the node using its label.
    

## 7.6 Understanding the `gpios` Property

Consider:

```
gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
```

This is a GPIO specification.

It contains three important elements:

|Element|Meaning|
|---|---|
|`&gpioa`|GPIO controller reference|
|`5`|GPIO pin number|
|`GPIO_ACTIVE_HIGH`|GPIO active-state flag|

### GPIO Controller

```
&gpioa
```

References the GPIO controller node defined in the underlying SoC or board Devicetree.

For STM32, it commonly refers to GPIO port A.

For Raspberry Pi Pico, the GPIO controller may be referenced using a label such as:

```
&gpio0
```

The exact controller label depends on the board.

### Pin Number

```
5
```

Selects pin number 5 on the specified controller.

For STM32:

```
<&gpioa 5 GPIO_ACTIVE_HIGH>
```

Typically represents PA5.

For Raspberry Pi Pico:

```
<&gpio0 18 GPIO_ACTIVE_HIGH>
```

Typically represents GPIO18.

### Active State

`GPIO_ACTIVE_HIGH` and `GPIO_ACTIVE_LOW` describe the logical active state of the GPIO signal.

|Flag|Active condition|
|---|---|
|`GPIO_ACTIVE_HIGH`|Physical HIGH|
|`GPIO_ACTIVE_LOW`|Physical LOW|

The electrical circuit determines which configuration is appropriate.

**Important:** Logical GPIO values and physical voltage levels are not always identical. This becomes particularly important when using active-low devices.

## 7.7 Understanding Aliases

Consider:

```
aliases {
    my-led = &my_led;
};
```

An alias provides an alternative name for an existing Devicetree node.

Here:

- `my-led` is the alias name.
    
- `&my_led` references the actual node.
    

In C:

```
#define LED_NODE DT_ALIAS(my_led)
```

Both names refer to the same hardware node.

You can also define multiple aliases for the same node:

```
aliases {
    my-led = &my_led;
    status-led = &my_led;
};
```

## 7.8 Understanding `zephyr,user`

`zephyr,user` is a special application-specific Devicetree node convention provided by Zephyr.

It is useful when describing hardware connections that do not necessarily belong to an existing standard device binding.

Example:

```
/ {
    zephyr,user {
        led-gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
        button-gpios = <&gpioc 13 GPIO_ACTIVE_LOW>;
    };
};
```

Unlike `gpio-leds`, this node does not automatically create a GPIO driver instance.

Instead, it provides application-specific hardware information that can be retrieved through Devicetree macros.

Example:

```
#define APP_NODE DT_PATH(zephyr_user)

static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(APP_NODE, led_gpios);

static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(APP_NODE, button_gpios);
```

You can define your own properties, provided they follow the correct Devicetree format and are compatible with the relevant binding.

# 8. GPIO Programming in Zephyr

Before writing GPIO code, understand the three basic GPIO operations.

## 8.1 GPIO Input

The microcontroller reads an external electrical signal.

Examples:

- Push buttons
    
- Switches
    
- Digital sensors
    

## 8.2 GPIO Output

The microcontroller drives an electrical signal.

Examples:

- LEDs
    
- Relay control signals
    
- Enable pins
    

## 8.3 GPIO Interrupt

The microcontroller responds to a configured GPIO event.

Examples:

- Button press detection
    
- Sensor state changes
    
- External digital signals
    

Unlike continuous polling, GPIO interrupts allow the application to respond to configured input events without repeatedly checking the pin.

## 8.4 Typical GPIO Programming Sequence

A typical Zephyr GPIO application follows this sequence:

1. Identify the GPIO pin through Devicetree.
    
2. Retrieve its GPIO specification in C.
    
3. Check whether the GPIO controller is ready.
    
4. Configure the pin direction and electrical behavior.
    
5. Read or write the GPIO.
    
6. Handle errors appropriately.
    

# 9. GPIO Using Devicetree API

## 9.1 Required Header Files

Start your `main.c` with:

```
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>
```

### Header File Responsibilities

|Header|Purpose|
|---|---|
|`zephyr/kernel.h`|Kernel functions, threads, delays, synchronization|
|`zephyr/device.h`|Device model and device-related functions|
|`zephyr/drivers/gpio.h`|GPIO structures, configuration, reading, writing, and interrupts|
|`zephyr/devicetree.h`|Devicetree access macros|

## 9.2 Accessing Devicetree Nodes

First, define the node identifiers:

```
#define LED_NODE    DT_ALIAS(my_led)
#define BUTTON_NODE DT_ALIAS(my_button)
```

These macros identify the corresponding Devicetree nodes.

They do not configure the physical GPIO pins.

They provide compile-time references to the hardware description.

## 9.3 Retrieving GPIO Specifications

```
static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(LED_NODE, gpios);

static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);
```

`GPIO_DT_SPEC_GET()` retrieves the GPIO information from the selected Devicetree node.

The resulting structure contains:

### LED Structure

|Member|Meaning|
|---|---|
|`port`|GPIO controller device|
|`pin`|GPIO pin number|
|`dt_flags`|GPIO flags from Devicetree|

For example:

```
port     = GPIOA device
pin      = 5
dt_flags = GPIO_ACTIVE_HIGH
```

### Button Structure

```
port     = GPIOC device
pin      = 13
dt_flags = GPIO_ACTIVE_LOW
```

These structures are initialized at compile time using the information generated from Devicetree.

## 9.4 Checking Device Readiness

Before accessing a GPIO controller, verify that the device is ready.

```
if (!gpio_is_ready_dt(&led)) {
    return -1;
}
```

`gpio_is_ready_dt()` checks whether the GPIO controller associated with the specification is ready.

## 9.5 Configuring GPIO Direction

```
gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

gpio_pin_configure_dt(&button, GPIO_INPUT);
```

These functions configure the physical GPIO hardware.

|Function|Purpose|
|---|---|
|`gpio_pin_configure_dt()`|Configures a GPIO pin using its Devicetree specification|
|`GPIO_OUTPUT_INACTIVE`|Configures the output initially to its inactive logical state|
|`GPIO_INPUT`|Configures the pin as an input|

The `_dt` suffix indicates that the function uses a Devicetree GPIO specification.

## 9.6 GPIO Output

To control an output:

```
gpio_pin_set_dt(&led, 1);

gpio_pin_set_dt(&led, 0);
```

`gpio_pin_set_dt()` sets the logical state of the GPIO.

|Function|Meaning|
|---|---|
|`gpio_pin_set_dt(&led, 1)`|Sets the GPIO to logical active|
|`gpio_pin_set_dt(&led, 0)`|Sets the GPIO to logical inactive|

**Important:** These are logical values, not necessarily physical HIGH and LOW voltage levels.

For an active-low GPIO, logical `1` corresponds to physical LOW.

## 9.7 GPIO Input

To read an input:

```
int state = gpio_pin_get_dt(&button);
```

`gpio_pin_get_dt()` reads the logical state of the GPIO.

Possible results:

- `1`: Logical active
    
- `0`: Logical inactive
    
- Negative value: Error
    

For active-low buttons, a physically LOW signal is interpreted as logically active.

Always check for errors when reading GPIO values.

## 9.8 Main GPIO API Reference

| API                                 | Purpose                                      |
| ----------------------------------- | -------------------------------------------- |
| `GPIO_DT_SPEC_GET()`                | Retrieves GPIO specification from Devicetree |
| `gpio_is_ready_dt()`                | Checks GPIO controller readiness             |
| `gpio_pin_configure_dt()`           | Configures a GPIO pin                        |
| `gpio_pin_set_dt()`                 | Sets the logical output state                |
| `gpio_pin_get_dt()`                 | Reads the logical input state                |
| `gpio_pin_toggle_dt()`              | Toggles the logical output state             |
| `gpio_pin_interrupt_configure_dt()` | Configures GPIO interrupt behavior           |
|                                     |                                              |

# 10. GPIO Without Using Devicetree GPIO Specifications

Zephyr also provides lower-level GPIO APIs that allow you to retrieve the GPIO controller and configure individual pins directly.

Example:

```
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>

#define GPIO_CONTROLLER DT_NODELABEL(gpioa)
#define LED_PIN 5

int main(void)
{
    const struct device *gpio =
        DEVICE_DT_GET(GPIO_CONTROLLER);

    if (!device_is_ready(gpio)) {
        return 0;
    }

    gpio_pin_configure(gpio, LED_PIN,
                       GPIO_OUTPUT_INACTIVE);

    while (1) {
        gpio_pin_toggle(gpio, LED_PIN);
        k_msleep(500);
    }

    return 0;
}
```

### Understanding the API

**1. Accessing the GPIO Controller**

```
const struct device *gpio =
    DEVICE_DT_GET(GPIO_CONTROLLER);
```

`DEVICE_DT_GET()` retrieves the device object associated with the specified Devicetree node.

**2. Checking Readiness**

```
device_is_ready(gpio);
```

Checks whether the device is ready for use.

**3. Configuring the Pin**

```
gpio_pin_configure(gpio, LED_PIN,
                   GPIO_OUTPUT_INACTIVE);
```

Configures pin 5 as an output.

**4. Toggling the Output**

```
gpio_pin_toggle(gpio, LED_PIN);
```

Changes the output to its opposite logical state.

**5. Adding a Delay**

```
k_msleep(500);
```

Suspends the current thread for approximately 500 milliseconds.

### Difference Between the Two GPIO Approaches

|Feature|Devicetree GPIO Specification|GPIO Controller API|
|---|---|---|
|Hardware reference|GPIO node specification|GPIO controller device|
|Pin number|Retrieved from Devicetree|Specified in C|
|GPIO flags|Retrieved from Devicetree|Specified in C|
|Portability|Better hardware abstraction|Requires more hardware-specific configuration|
|API example|`gpio_pin_set_dt()`|`gpio_pin_set()`|

Both approaches use Zephyr's GPIO driver framework.

The first approach is generally preferable for applications that benefit from hardware configuration being separated from application code.

# 11. Different Levels of Hardware Access

Embedded applications can interact with hardware at different abstraction levels.

The following examples demonstrate how to toggle an STM32 GPIO pin.

## 11.1 Zephyr GPIO API

```
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

#define GPIO_CONTROLLER DT_NODELABEL(gpioa)
#define LED_PIN 5

int main(void)
{
    const struct device *gpio =
        DEVICE_DT_GET(GPIO_CONTROLLER);

    if (!device_is_ready(gpio)) {
        return 0;
    }

    gpio_pin_configure(gpio, LED_PIN,
                       GPIO_OUTPUT_INACTIVE);

    while (1) {
        gpio_pin_toggle(gpio, LED_PIN);
        k_msleep(500);
    }

    return 0;
}
```

This uses Zephyr's hardware abstraction layer through its GPIO driver framework.

## 11.2 STM32 HAL

STM32 HAL provides an abstraction layer specifically for STM32 microcontrollers.

Example:

```
#include <zephyr/kernel.h>
#include <stm32g0xx_hal.h>

int main(void)
{
    while (1) {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);

        k_msleep(500);
    }

    return 0;
}
```

**Important:** This is an illustrative integration example. A Zephyr application must correctly initialize and configure the STM32 HAL peripheral and clocks. Direct HAL access can also conflict with Zephyr drivers managing the same hardware.

## 11.3 Bare-Metal Register-Level Programming

At the lowest abstraction level, we can directly access the microcontroller's peripheral registers.

Example:

```
#include <zephyr/kernel.h>
#include <stm32g070xx.h>

int main(void)
{
    /* Enable GPIOA clock */
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;

    /* Configure PA5 as output */
    GPIOA->MODER &= ~(3U << (5U * 2U));
    GPIOA->MODER |=  (1U << (5U * 2U));

    while (1) {

        /* Toggle PA5 */
        GPIOA->ODR ^= (1U << 5U);

        k_msleep(500);
    }

    return 0;
}
```

This example demonstrates direct peripheral register access.

**Important:** When running inside Zephyr, the kernel owns and manages hardware resources. Direct register access should only be used when the peripheral is not being managed by a Zephyr driver and the required clock and pin configurations are handled correctly.

## 11.4 Hardware Abstraction Comparison

|Level|Technology|Hardware Dependency|
|---|---|---|
|High-level|Zephyr GPIO API|Relatively low|
|MCU-specific|STM32 HAL|STM32-specific|
|Low-level|Peripheral registers|MCU-specific|

For portable embedded applications, Zephyr's driver APIs are generally the preferred approach.

# 12. ADC (Analog-to-Digital Converter)

An ADC converts an analog electrical signal into a digital numerical value that the microcontroller can process.

Examples of analog inputs:

- Potentiometers
    
- Temperature sensors
    
- Analog pressure sensors
    
- Light sensors
    
- Battery voltage monitoring
    

Unlike GPIO, which reads digital HIGH or LOW states, ADC measures an analog voltage within its supported input range.

## 12.1 Enabling ADC in prj.conf

```
CONFIG_ADC=y
CONFIG_PRINTK=y
CONFIG_SERIAL=y
```

|Configuration|Purpose|
|---|---|
|`CONFIG_ADC=y`|Enables ADC driver support|
|`CONFIG_PRINTK=y`|Enables kernel printing|
|`CONFIG_SERIAL=y`|Enables serial support|

The selected board must also have the required ADC hardware and driver support.

## 12.2 ADC Devicetree Configuration

For GPIO, we previously used:

```
gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
```

For ADC, we use a different Devicetree property:

```
io-channels = <&adc1 10>;
```

### Understanding the ADC Specification

|Element|Meaning|
|---|---|
|`io-channels`|Identifies the analog input channels used by a device|
|`&adc1`|Reference to the ADC controller|
|`10`|ADC channel identifier|

The exact ADC controller label and channel identifier depend on the selected SoC and its Devicetree bindings.

### Important Difference: GPIO vs ADC

|GPIO|ADC|
|---|---|
|Reads digital signals|Measures analog signals|
|Uses `gpios`|Uses `io-channels`|
|Uses GPIO controller|Uses ADC controller|
|Returns logical input state|Returns converted numerical value|
|Example: button|Example: potentiometer|

## 12.3 ADC Programming Sequence

A typical Zephyr ADC application follows this sequence:

1. Enable ADC driver support in `prj.conf`.
    
2. Identify the ADC controller and channel.
    
3. Configure the ADC hardware through Devicetree where required.
    
4. Retrieve the ADC device and channel information.
    
5. Check whether the ADC device is ready.
    
6. Configure the ADC channel.
    
7. Set up an ADC sequence.
    
8. Perform the conversion.
    
9. Process the resulting digital value.
    

**Note:** ADC configuration involves more than specifying `io-channels`. The channel configuration, resolution, gain, reference voltage, and acquisition time must also be considered according to the selected ADC driver and hardware.

# 13. GPIO vs ADC: Summary

|Feature|GPIO|ADC|
|---|---|---|
|Signal type|Digital|Analog|
|Input|HIGH / LOW|Analog voltage|
|Output|Digital signal|Not an ADC function|
|Devicetree property|`gpios`|`io-channels`|
|Driver header|`zephyr/drivers/gpio.h`|`zephyr/drivers/adc.h`|
|Typical application|Buttons, LEDs|Potentiometers, analog sensors|
|Result|Logical state|Digital conversion value|

---

## Thread Scheduling and Thread Priority

Thread Scheduling: It is the process by which an RTOS decides which thread should execute on the CPU at a particular moment.

Imagine you have 3 threads:
* Thread A: LED Blinks once every 2 second
* Thread B: Read ADC count
* Thread C: Read UART Data

Your MCU have only one CPU core

types of scheduling:
* Preemptive Scheduling
* Co-operative Scheduling

 **Preemptive Priority Scheduling**

What is Preemptive Priority Scheduling?

Preemptive Priority Scheduling is an RTOS scheduling mechanism in which a higher-priority thread can interrupt (preempt) a currently running lower-priority thread.

The higher-priority thread gets CPU time immediately when it becomes READY, and the interrupted thread resumes later from where it stopped.

Example

Consider two threads:

| Thread   | Priority | Initial State |
| -------- | -------- | ------------- |
| Thread A | 5        | RUNNING       |
| Thread B | 2        | NOT READY     |

**Note:** In Zephyr RTOS, a smaller numerical priority value represents a higher priority.

Therefore, Thread B (priority 2) has a higher priority than Thread A (priority 5).

Execution Flow

1. Thread A starts executing because Thread B is not ready.
    
2. While Thread A is executing, Thread B becomes READY.
    
3. The scheduler detects that Thread B has a higher priority.
    
4. Thread A is preempted (interrupted).
    
5. Thread A's execution context is saved.
    
6. Thread B starts executing.
    
7. Thread B finishes execution or enters a non-runnable state (such as BLOCKED).
    
8. The scheduler selects Thread A again.
    
9. Thread A resumes execution from exactly where it was interrupted.
    
Execution Timeline

```
CPU TIME ---------------------------------------->

Thread A:  [ RUNNING ] [ PREEMPTED ] [ RUNNING  ]
Thread B:  [ NOT READY ] [ RUNNING ] [ FINISHED ]

                            ^
                  Thread B becomes READY
```

What Happens During a Context Switch?

When Thread B preempts Thread A, the RTOS performs a **Context Switch**.

The RTOS saves the execution context of Thread A, including:

- CPU registers
    
- Program Counter (PC)
    
- Stack Pointer (SP)
    
- Other required CPU state
    

When Thread A gets CPU time again, its saved context is restored.

**Important:** Thread A does not restart from the beginning. It continues from where it was interrupted.

 What If Thread B Has Lower Priority?

Suppose:

|Thread|Priority|State|
|---|---|---|
|Thread A|2|RUNNING|
|Thread B|5|READY|

In this situation:

- Thread A continues executing.
    
- Thread B waits in the READY state.
    
- Thread B gets CPU time only when Thread A blocks, yields, or otherwise stops being runnable, assuming no other higher-priority thread is ready.
    

Key Takeaways

- A higher-priority READY thread can preempt a lower-priority RUNNING thread.
    
- A preempted thread does not lose its execution progress.
    
- The RTOS saves and restores thread context.
    
- A preempted thread resumes from where it was interrupted.
    
- A lower-priority thread cannot preempt a higher-priority running thread.
    

> **Remember:** In preemptive priority scheduling, the highest-priority READY thread gets the CPU.



**Co-Operative Scheduling**: Unlike the Preemptive Scheduling the co-operative scheduling yields and give the chance for the other thread to execute

it yields by `k_yield()` function:

Here to have higher priority and lower priority, unlike the preemptive method, it doesn't interrupt the current running function 

|Thread|Priority|Priority level|
|---|---|---|
|Thread A|-3|Higher|
|Thread B|-2|Lower|
|Thread C|-1|Lowest|

**Remember:** Smaller numerical values mean higher priority.

we can use both the Co-operative and Preemptive method in the same application.

## Semaphores:

Semaphore is a synchronization mechanism used in an RTOS to control access to shared resources and coordinate the execution of multiple threads or tasks.

suppose there are two threads one is for getting the data from a sensor and other is for process the data, instead of continously waiting or checking or process the same data multiple time the processing thread wait of the semaphore, when the sensing thread finish reading it give the semaphore and thread2 wake up and process

in Zephyr its give and take, when the reading give and writing(processing) take

`k_sem_give()` and `k_sem_take()` are used

`k_sem_give` acquires the semaphore token
`k_sem_take` releases the semophore token

if no token available then the thread block and wait

there are two types of semaphores, 
	a) Binary Semaphore: it can only hold 2 states 0 and 1, (available and un available)
	b) Counting Semaphores: It can hold multiple value

Semaphore API:
`k_sem_init()` - Initialize Semaphore
`K_SEM_DEFINE()` -  Define and Initialize statically
`k_sem_take()` - Acquire a token
`k_sem_give` - give a token
`k_sem_count_get` - Get current count


initializing using the dynamic semaphore creation `k_sem_init()`;

`k_sem_init(semaphore, initial_count, limit);`

it is called in the run time of the program hence we need to create the semaphore by

`struct k_sem mysem;`

then we can initiate by

```C
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

struct k_sem mysem;

int main(void)
{
	k_sem_init(&mysem, 0, 1); //creating a binary semaphore
	while(true)
	{
	
		//infinite loop
		k_msleep(1000);
	}
}
```

this is for creation of the semaphores, 


the above is the dynamic Semaphore, that is created at the run time of the main or super fucntion

```C
#include <zephyr/kernel.h>

K_SEM_DEFINE(my_sem, 0, 1);

int main(void)
{
	while(true)
	{
		k_msleep(500);
	}
	return 0;
}
```

here the semaphore is created statically, thus created outside the super loop (function)

here we don't need to declare the semaphore seperately.

## MUTEX: 

It means Mutual Exclusion, is one of the most important RTOS concept. If you understand semaphores, mutexes will be much easier to understand.

the main purpose of the mutex is to protect shared resource when thread try to access them

defining a mutex statically 

`K_MUTEX_DEFINE(mutex_name)` - creates a mutex

APIs
**`k_mutex_lock(mutex_name, timeout)`**

Timeouts: 
`K_FOREVER` - WAIT INDEFINITELY UNTILE IT GETS THE KEY OR THE MUTEX IS FREE
`K_NO_WAIT` - DONT WAIT RETURN IMMEDIATELY
`K_MSEC()` - WAIT UPTO SPECIFIED MILLIE SECONDS



`k_mutex_unlock(mutex_name)`: unlocks the mutex so let the other thread handle it

## QUEUE:

A queue is a data storage mechanism that allows one thread to send data and another thread to receive it.

its basically a mode of communication between threads, its mainly used for the thread to communicate between one another.

let us assume that, there are two threads, 
	Thread - A: Read an ADC value
	Thread - B: Process the ADC value

without the Queue, we declare a global variable, but it cause some problems
* Thread A may overwrite the value before Thread B process it since both are independent to each other.
* Thread B may read the variable while Thread A is updating it
* You cannot easily store multiple readings. 
* You need additional synchronization if access is shared.

Solution: RTOS manages the data transfer and synchronization.

A Queue can store
* Integers
* Float
* char
* String
* Structure
* Pointer

When the queue is full
* Return immediately with error
* Wait until space become available
* Wait until the specified amount  of time, then an error if no space become available

When the queue is empty
* Return immediately if there is no data
* Wait until data arrives
* Wait for specified time, then return if no data arrives 

Zephyr APIs:

|Zephyr API|Purpose|
|---|---|
|`K_MSGQ_DEFINE()`|Statically define a message queue|
|`k_msgq_init()`|Initialize a message queue|
|`k_msgq_put()`|Send data|
|`k_msgq_get()`|Receive data|
|`k_msgq_peek()`|Read without removing|
|`k_msgq_purge()`|Remove all queued messages|
|`k_msgq_num_used_get()`|Get number of queued messages|
|`k_msgq_num_free_get()`|Get free slots|
|`k_msgq_cleanup()`|Release dynamically allocated queue resources|

Static initialization: `K_MSGQ_DEFINE(name, msg_size, max_msgs, alignment);`

The following creates the 
* Queue Name
* Item_size
* Capacity
* Alignment   