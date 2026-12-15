![](./docs/images/opensourcehw-100x82.png)

-----

<h1>Paris Relay module</h1>

This module is part of the VSCP project. It is free to use, modify and sell. The only thing we kindly ask is that improvements and extensions are contributed back to the project (at your will). This to make the project better for everyone. All design files is licensed under the MIT license.

![](docs/images/paris1_800.png)

In the repository you find the development files for the Kelvin NTC10K module. The project is also the base reference for a VSCP implementation on a Microchip 18F PIC device together with the [Kelvin NTC10K module](https://github.com/grodansparadis/can4vscp-kelvin-ntc10k)

## Abstract

Paris is a relay module that connects to a CAN4VSCP bus and can control up to seven external relays. The module can be attached to a standard DIN Rail or be mounted directly on a wall.

The module fully adopts to the CAN4VSCP specification and can be powered directly over the bus with a 9-28V DC power source. It has a rich register set for configuration and any information events defined. It also have a decision matrix for easy dynamic event handling.

VSCP CAN modules are designed to work on a CAN4VSCP bus which use ordinary RJ-45 connectors and is powered with 9-28V DC over the same cable. This means there is no need for a separate power cable. All that is needed is a CAT5 or better twisted pair cable. Bus length can be a maximum of 500 meters with drops of maximum 24 meters length (up to a total of 120 meters). As for all CAN4VSCP modules the communication speed is fixed at 125 kbps.

All VSCP modules contains information of there own setup, manual, hardware version, manufacturer etc. You just ask the module for the information you need and you will get it. When they are started up they have a default functionality that often is all that is needed to get a working setup. If the module have something to report it will send you an event and if it is setup to react on a certain type of event it will do it's work when you send event(s) to it. 

<hr>

## Project files

### User manual
  * [User Manual](https://grodansparadis.github.io/can4vscp-paris/#)

### Schematic, PCB, 3D files etc
  * [Schematics reversion B](./eagle/paris_revb_sch.png)
 * Hardware design files is made in [KiCad](https://kicad.org) and can be found in the `kicad` directory. Valid from reversion B of the hardware.
   * Gerber files for PCB production can be found in the `gerber` directory (in the `kicad` folder).
 * Eagle schema and board files for reversion A and B can be found in the `eagle` directory. Only the KiCad version is actively updated.

 ### Firmware

 The firmware is developed in [MPLAB X IDE](https://www.microchip.com/mplab/mplab-x-ide) using the [XC8 compiler](https://www.microchip.com/mplab/compilers).

 It builds with XC8 v4.00 and the PIC18Fxxxx_DFP (PIC18F2580) and PIC18F-K_DFP (PIC18F26K80) device pack. The [vscp-firmware](https://github.com/grodansparadis/vscp-firmware) repository must be checked out next to this one, as `../vscp-firmware`. Configurations with "reloc" in the name are release builds that start at 0x800, behind the bootloader:

  * `Debug_2580`
  * `Relocated_2580`
  * `Relocated_26K80`
  * `Debug_26K80`

 To build from the command line, in `paris_relay.X`: `make CONF=Relocated_26K80 build`. The hex file is put in `dist/Relocated_26K80/production`.

  * Binary release files is available [here](https://github.com/grodansparadis/can4vscp-paris/releases)

### MDF - Module Description File(s)
  * [MDF file version: 1.1.3 Release date: 2022-03-25](http://www.eurosource.se/paris_010.xml)
  * [MDF file version: 0.0.2 Release date: 2009-10-07](http://www.eurosource.se/paris_001.xml)

### Support
If you need support, please open an issue in the [GitHub repository](https://github.com/grodansparadis/can4vscp-paris/issues).

### Buy a ready made modules
You can buy a ready made module from [Grodans Paradis](http://www.grodansparadis.com).

### Project related links
  * [VSCP project](https://www.vscp.org)
  * [VSCP Documentation site](https://docs.vscp.org/)
  * [VSCP Wiki](https://github.com/grodansparadis/vscp/wiki)



## Steps you should go through to adopt this file for your own VSCP project.

  * The frequency for your system may be different. This will affect the CAN bit rate settings which are defined in the beginning of the can18f.c file. Here you also find the filter/mask  defines if you need to change these. Timer0 is used as a 1 ms timer for the VSCP functionality. You should adopt the timer reload value in the main.h file to your system.

  * The GUID (Glocal Unique ID) is defined in the beginning of vscp.c This number should be different for each piece of equiment you produce. Regard it is as the device serial number. It can be moved to EEPROM if that is found more convenient. In that case the vscp_rcv_readreg  procedure in vscp.c also has to be changed.

  * The device URL is defined in the beginning of the vscp.c file. This is an URL without the initial "http://" that should point to a XML file that give information about your piece of equipment.

  * The manufacturer id is also defined in the beginning of the vscp.c file. You can use this id in any way you like.

In addition to this you may use different pins for the INIT button (RC0 today) and the status LED (RC1) today. Changes affect the main interrupt vector.

## Manual as PDF

The whole manual is available as a PDF:
[can4vscp-paris.pdf](https://github.com/grodansparadis/can4vscp-paris/releases/download/docs-latest/can4vscp-paris.pdf) (latest, made from the docs on master).
Every release includes the PDF manual of its own version, made by the
**PDF manual** workflow; see [docs/tools/README.md](docs/tools/README.md).
