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

# Lab 09 – Reusable Combat & Damage Architecture

## Project Overview

Lab 09 extends the character and animation architecture developed in Lab 08 by introducing a reusable combat and damage system. The player can attack targets, reduce their health, and defeat them without placing all combat logic inside the Player Character.

## Architecture Diagram

```text
Player Input (Left Mouse Button)
              |
              v
     AnimationLabCharacter
              |
              v
        CombatComponent
         /           \
        v             v
    Line Trace    IsAttacking
        |             |
        v             v
 HealthComponent   ABP_Unarmed
        |             |
        v             v
 Health Reduction  Attack Animation
        |
        v
 Feedback / Death State
```

## Responsibility Separation

The Player Character receives attack input and communicates with the Combat Component. The Combat Component handles hit detection, damage application, and attack cooldown. The Health Component manages health reduction and the target's disabled state. The Animation Blueprint reads the attacking state and controls the attack animation independently of the combat logic.

## Reusability

If a destructible crate were added to the project, it could reuse the existing Health Component without modifying the Combat Component. The crate would need appropriate collision settings and a Health Component with a configured maximum health value. The existing attack and damage systems would handle the remaining functionality.

## Independent Improvement – Attack Cooldown

I implemented a configurable attack cooldown of 0.5 seconds. This prevents the player from attacking continuously without a delay and allows the attack frequency to be adjusted through the Unreal Editor.

## Gameplay Feedback

The system displays debug lines to represent hit detection and on-screen messages to communicate remaining target health. When a target reaches zero health, it becomes hidden and its collision is disabled.

## Controls

| Input | Action |
|---|---|
| WASD | Movement |
| Mouse | Camera control |
| Spacebar | Jump |
| Left Shift | Sprint |
| Left Mouse Button | Attack |

## Lab 08 Integration

The existing movement, sprinting, jumping, and animation architecture remains functional. Combat extends the original character foundation without replacing its locomotion system.
## Technical Challenge

One technical issue I encountered was that the character's animations stopped playing after modifying the Animation Blueprint. I discovered that the incorrect execution pin was connected during initialization. Correcting the connection restored the animations and allowed the Animation Blueprint to receive the character's state correctly.
