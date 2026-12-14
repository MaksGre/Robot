# Autonomous Arduino Robot

[Русская версия](README.md)

**Historical engineering project · 2014–2016 · Arduino / C++**

A small autonomous mobile robot using an ultrasonic distance sensor, two DC motors, a push button, LEDs and a buzzer.

## Engineering focus

The project demonstrates cyclic input processing, discrete output control, finite-state machines, timer-based sequencing and status indication — principles also used in industrial automation. It is a hobby robot, not an industrial control system.

## Features

- Autonomous forward motion and reactive obstacle avoidance.
- Distance measurement with averaging of two consecutive readings.
- Stop, reverse, randomly select a turn direction, turn and resume motion.
- Push-button start/stop, motor control, light and sound indication.

## Hardware and source

Electrical schematic: [PDF](Схема_The_Robot.pdf) · [Visio](Схема_The_Robot.vsdx).

Arduino sketch: [The_Robot.ino](The_Robot.ino).

| Component | Arduino pin |
|---|---:|
| Ultrasonic trigger / echo | 5 / 6 |
| Start/stop button | 8 |
| Right motor A-IA / A-IB | 9 / 10 |
| Left motor B-IA / B-IB | 11 / 12 |
| Front LEDs | 2 |
| Buzzer | 3 |
| Reverse LED | 4 |
| Brake LEDs | 7 |

## Control logic

```mermaid
flowchart TD
    A[100: Forward] -->|Obstacle detected| B[601: Stop]
    B --> C[201: Reverse if previously moving]
    C --> D[500: Choose direction]
    D --> E[301: Turn left]
    D --> F[401: Turn right]
    E --> G[602: Stop]
    F --> G
    G --> A
```

This simplified diagram shows the automatic movement sequence. Button-controlled start and stop are handled separately.

The state variable `stat` represents the current movement or transition state. Timing and distance thresholds are defined near the beginning of the sketch. The nominal obstacle threshold is 60 cm.

## Reproduction and limitations

The sketch requires Arduino IDE, compatible hardware and an `Ultrasonic.h` library providing `Ranging(CM)`. The exact library version and board model are not recorded. Consult the schematic before connecting hardware.

The original implementation is preserved. Timers count loop iterations, while loop delays vary, so actual durations may differ from nominal settings. This is not a functional safety system. Modern build compatibility and hardware operation have not been revalidated.

## History

- 2014: initial version.
- 2015: movement algorithm, LED indication and timer adjustments.
- 2016: buzzer and pin assignment updates (v0.5.3).

The detailed original version history is available in the [Russian README](README.md).

**Author:** Максим Гребеножко.
