# CITA 417 – Lab 08: Character State & Animation Architecture

## Project Overview

This project demonstrates how gameplay state can control character animations in Unreal Engine using C++ and Animation Blueprints. The character supports normal movement, jumping, sprinting, and real-time animation state debugging.

## Architecture Diagram

```text
Player Input
      |
      v
C++ Character / Character Movement
(Speed, Direction, IsAirborne, IsSprinting)
      |
      v
Animation Blueprint (ABP_Unarmed)
      |
      v
State Machine / Blend Space
      |
      v
Final Skeletal Pose
      |
      v
Rendering
```

## Responsibility Separation

The C++ character is responsible for calculating gameplay state, including movement speed, direction, airborne status, and sprinting status. The Animation Blueprint reads these values and handles animation selection, blending, and transitions. Separating these responsibilities allows gameplay and animation systems to be modified independently. Directly calling individual animations from gameplay functions would increase coupling and make the character more difficult to maintain and reuse.

## Independent Improvement – Sprinting

I implemented a sprinting system that allows the player to increase their movement speed by holding Left Shift. The character's normal movement speed is 500 cm/s, while its sprinting speed is 800 cm/s. The Animation Blueprint reads the sprinting state and adjusts animation playback accordingly. Releasing Left Shift returns the character to normal movement.

## Debugging

An on-screen debug display provides real-time information about the following character states:

- Speed
- Direction
- Airborne status
- Sprinting status

## Reusability

The character and its animation architecture were reused in a second test level without recreating the C++ character or Animation Blueprint.

## Controls

| Input | Action |
|---|---|
| WASD | Movement |
| Mouse | Camera control |
| Spacebar | Jump |
| Left Shift | Sprint |

## Technical Challenge

One technical issue I encountered was that the character's animations stopped playing after modifying the Animation Blueprint. I discovered that the incorrect execution pin was connected during initialization. Correcting the connection restored the animations and allowed the Animation Blueprint to receive the character's state correctly.
