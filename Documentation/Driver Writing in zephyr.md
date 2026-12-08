	To write a driver in zephyr first we need to understand the model architecture of the zephyr

* Devicetree binding (.yaml)
* Kconfig
* Config struct
* Data struct
* API struct + init

### Devicetree bindings

it says what the hardware look like to the user, its a yaml file that tells zephyr, what the device must have, it tells the zephyr how compatible, reg, #gpio-cells and DT_NODELABEL and other macro works. Its mainly used to describe any hardware we connected to our system and communicate with C

in a project it need to be in a structure

```file
{PROJECT}/dts/bindings/{peripheral}/custom,{driver_name}.yaml
```

lets us consider writing a driver for pcf8574

```file
{PROJECT}/modules/{name}/dts/bindings/gpio/custom,pcf8574.yaml
```

```yaml
description: PCF8574 8-bit I2C I/O expander (custom driver)
compatible: "custom,pcf8574"

include: [gpio-controller.yaml, i2c-device.yaml]

properties:
  ngpios:
    required: true
     const: 8
  "#gpio-cells":
    const: 2

gpio-cells:
  - pin
  - flags
```

