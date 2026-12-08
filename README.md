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

## Lab 10 – Autonomous AI & Systems Integration

### Project Overview

Lab 10 expands upon the character animation system developed in Lab 08 and the combat and health systems developed in Lab 09. The goal was to create an autonomous enemy capable of sensing the player, making decisions, navigating the environment, and attacking through existing gameplay systems.

### Implemented Features

- C++ AI Controller
- NavMesh navigation and pathfinding
- Line-of-sight player detection
- Blackboard decision-state management
- Behavior Tree with Selectors, Sequences, and Decorators
- Idle, pursuit, attack, search, and return behaviors
- Custom C++ attack task
- Reusable Combat and Health Components
- Shared player and enemy Animation Blueprint
- Configurable search timeout
- Enemy death and AI shutdown

### Architecture and Responsibilities

The AI Controller detects the player and updates the Blackboard with information such as the target, attack range, and last known location. The Behavior Tree uses this information to determine which behavior should be performed.

The Combat Component handles attack execution, hit detection, damage, and cooldowns for both the player and enemy. The Health Component manages health reduction and death. The Animation Blueprint reads gameplay state to determine which animations should play.

This architecture separates decision-making, combat, health, and animation responsibilities while allowing both player-controlled and AI-controlled characters to reuse the same gameplay systems.

### Independent Systems Improvement

My independent improvement was a configurable search timeout. When the enemy loses sight of the player, it searches the player's last known location before returning to its original position.

The search duration can be modified directly in the Unreal Editor without changing the underlying C++ code. This improves configurability and allows future enemies to have different search behaviors while using the same AI architecture.

### Technical Challenges

One integration challenge was getting the enemy's locomotion animation to play while using NavMesh navigation. The Animation Blueprint originally required both movement speed and acceleration to activate locomotion. This caused the enemy to move without playing its walking animation.

I resolved this issue by making the locomotion condition depend on ground speed rather than requiring acceleration. This allowed both player-controlled and AI-controlled characters to reuse the same Animation Blueprint.

Another challenge involved a Live Coding class-reference mismatch between the Combat Component and Animation Blueprint. Performing a full project rebuild and repairing the Blueprint references resolved the issue.

### Validation

The following functionality was tested successfully:

- AI navigation
- Player detection
- Idle behavior
- Player pursuit
- Attack range and damage
- Lost-target search behavior
- Return to starting location
- Enemy damage and death
- Shared locomotion and attack animations
- Configurable AI settings

### Development Tools

- Unreal Engine 5.8
- C++
- JetBrains Rider
- Blueprints
- Behavior Trees
- Blackboards
- NavMesh
- GitHub


# The Lost General

**Developer:** David McGregor  
**Course:** CITA417 – Game Engine Architecture  
**Semester:** Fall 2026  
**Institution:** SUNY Morrisville  
**Game Engine:** Unreal Engine 5.8  
**Programming Languages:** C++ and Blueprint  
**Genre:** Third-Person Action Survival  
**Platform:** Windows

## Game Overview

The Lost General is a third-person action survival game in which the player must survive waves of enemies before confronting a powerful final boss. As the encounter progresses, the player faces increasingly challenging combat situations that require movement, positioning, and effective attacks.

The final boss features two phases, becoming more dangerous when its health reaches a specified threshold. The player achieves victory by completing the encounter and experiences defeat if their health reaches zero.

The project builds upon the gameplay foundations established in Labs 08, 09, and 10 while introducing new gameplay systems, encounter progression, and player experience improvements.

The game was also designed to serve as a potential foundation for a larger action-adventure game.

## Core Gameplay Loop

1. Launch the game and select Play Game from the main menu.
2. Enter the combat arena.
3. Fight and defeat the regular enemies.
4. Progress through the enemy encounters.
5. Confront the Lost General.
6. Survive both phases of the boss encounter.
7. Achieve victory or experience defeat.
8. Restart the game or quit using the end screen.

## Controls

| Input | Action |
|---|---|
| W, A, S, D | Character movement |
| Mouse | Camera movement |
| Spacebar | Jump |
| Left Shift | Sprint |
| Left Mouse Button | Attack |

## Installation and Play Instructions

1. Download the packaged Windows build using the link provided below.
2. Extract the entire ZIP file.
3. Open the extracted Windows folder.
4. Launch AnimationLab.exe.
5. Select Play Game from the main menu.

Unreal Engine is not required to play the packaged version.

## Common Gameplay Foundations

### Lab 08 – Character Movement and Animation

- Third-person character movement.
- Jumping and sprinting mechanics.
- C++ character movement and animation state variables.
- Animation Blueprints and Animation State Machines.
- Integration between C++ gameplay logic and character animations.
- Animation transitions based on character movement and combat states.

### Lab 09 – Combat, Health, and Damage

- Reusable Combat Component.
- Reusable Health Component.
- Attack detection and damage application.
- Configurable attack damage, range, and cooldown.
- Health management for the player and enemies.
- Attack animations and combat feedback.
- Death and character disabling functionality.
- Multiple damageable character types.

### Lab 10 – Autonomous Enemy AI

- Custom AI Controller.
- Behavior Tree and Blackboard integration.
- Navigation using Unreal Engine's NavMesh system.
- Player detection and tracking.
- Enemy pursuit and attack behavior.
- Searching for the player's last known location.
- Returning to the original position when the player is no longer detected.
- Integration between AI behavior, combat, health, and animation systems.

## Individual Project Extensions

### Extension A – Major Gameplay/System Extension: Two-Phase Boss

The first major extension introduces a boss encounter that provides a greater challenge than regular enemies.

Features include:

- Dedicated boss character.
- Reusable C++ Boss Component.
- Configurable boss health and combat properties.
- Two distinct combat phases.
- Enrage behavior triggered by a health threshold.
- Increased combat difficulty during the second phase.
- Integration with the existing health, combat, AI, and animation systems.

The boss demonstrates how existing gameplay components can be extended to create more advanced enemy types without rebuilding the entire combat system.

### Extension B – Progression/World/Encounter Extension: Encounter Manager

The second extension introduces a reusable C++ Encounter Manager responsible for controlling gameplay progression.

Features include:

- Enemy spawning.
- Configurable enemy encounters.
- Wave progression.
- Tracking remaining enemies.
- Final boss spawning.
- Encounter completion detection.
- Integration with the HUD and victory conditions.

The Encounter Manager separates encounter progression from individual character behavior, allowing the system to potentially support additional encounters and levels in the future.

### Extension C – Player Experience/Polish Extension: HUD and Game Flow

The third extension focuses on improving the player's experience through visual feedback and a complete gameplay loop.

Features include:

- Player health bar.
- Current wave indicator.
- Remaining enemy counter.
- Boss health bar.
- Boss phase indicator.
- Main menu with controls and objectives.
- Victory and defeat screens.
- Restart and quit functionality.
- Mouse cursor and input mode management.

These features communicate important gameplay information and allow the player to complete and replay the game without interacting with the Unreal Editor.

## Technical Architecture

The project uses a combination of C++ classes, reusable Actor Components, Unreal Engine AI systems, Animation Blueprints, and Widget Blueprints.

### Main System Responsibilities

| System | Responsibility |
|---|---|
| AnimationLabCharacter | Character movement, player input, and animation state |
| CombatComponent | Attack execution, hit detection, damage, and attack cooldown |
| HealthComponent | Health tracking, damage reception, and death handling |
| BossComponent | Boss phase management and enrage behavior |
| EncounterManager | Enemy spawning, wave progression, and encounter completion |
| EnemyAIController | Enemy detection, decision-making, and AI state |
| Behavior Tree and Blackboard | Autonomous enemy behavior and stored AI information |
| ABP_Unarmed | Character animation states and transitions |
| WBP_GameHUD | Displays gameplay and encounter information |
| WBP_MainMenu | Provides the starting interface and controls |
| WBP_EndScreen | Displays victory or defeat and provides replay options |
| Level Blueprint | Coordinates level-specific UI and game flow |

### Architecture Diagram

Insert the architecture diagram provided below into this section.

## Technical Decisions and Trade-offs

### Component-Based Architecture

The project uses reusable Actor Components instead of placing all gameplay functionality inside one large character class.

The Health Component and Combat Component can be shared between the player, regular enemies, and the boss. This reduces duplicated code and makes gameplay systems easier to maintain and extend.

### C++ and Blueprint Integration

C++ was used for reusable gameplay systems and core functionality, while Blueprints were used for user interfaces, animation integration, configuration, and level-specific behavior.

This approach combines the structure and flexibility of C++ with the visual development capabilities of Unreal Engine Blueprints.

### Configurable Gameplay Properties

Important gameplay properties are exposed to the Unreal Editor, allowing health, damage, movement speed, attack cooldowns, and encounter settings to be adjusted without repeatedly modifying C++ code.

### Project Scope

The project focuses on a complete combat encounter rather than a large action-adventure world. This decision allowed the core gameplay systems to be developed, integrated, and tested within the available development time.

## Development Challenges and Solutions

### Animation Integration

Connecting C++ gameplay states to Animation Blueprints required careful configuration of animation variables and state transitions.

This was resolved by connecting movement and combat information to the Animation Blueprint and testing transitions during gameplay.

### Combat and Damage Detection

During development, characters initially experienced issues receiving damage correctly.

Collision settings, attack detection, and Health Component integration were reviewed and corrected to allow both the player and enemies to receive damage.

### Enemy AI

Enemy movement, attack behavior, and animation synchronization required testing across multiple systems.

Navigation, Behavior Trees, Blackboard values, and animation conditions were adjusted to produce functional autonomous enemies.

### User Interface and Game Flow

The HUD and end screens required communication between C++ gameplay systems and Widget Blueprints.

Object references, validity checks, Boolean conditions, and input modes were configured to allow the interface to display gameplay information and respond to victory and defeat.

## Testing and Validation

The project was tested in the Unreal Editor and as a packaged Windows application.

Testing included:

- Character movement, jumping, and sprinting.
- Player and enemy combat.
- Enemy navigation and attack behavior.
- Damage and health tracking.
- Enemy spawning and wave progression.
- Boss phase transitions.
- HUD updates.
- Main menu navigation.
- Victory and defeat conditions.
- Restart and quit functionality.
- Standalone Windows build execution.

## Screenshots

### Main Menu

Insert main menu screenshot.

### Regular Enemy Combat

Insert enemy encounter screenshot.

### Boss Encounter

Insert boss encounter screenshot.

### Victory Screen

Insert victory screen screenshot.

## Current Limitations and Future Development

The current version focuses on a single combat arena and a structured encounter progression system.

Potential future improvements include:

- Additional levels and explorable environments.
- Additional enemy and boss types.
- Expanded melee combat and attack combinations.
- Enemy targeting and lock-on mechanics.
- Inventory and equipment systems.
- Health pickups and checkpoints.
- Storytelling and mission objectives.
- Improved environmental design and visual effects.
- Expansion into a complete action-adventure game.

The reusable component architecture provides a foundation for implementing these features in future versions.

## Lessons Learned

This project demonstrated the importance of separating gameplay responsibilities into reusable systems.

I gained a better understanding of how C++ and Blueprints communicate within Unreal Engine, particularly when integrating combat, animation, artificial intelligence, and user interfaces.

I also learned the importance of testing individual systems before integrating them into a complete gameplay experience. Resolving problems involving collision, object references, animation transitions, and AI behavior improved my debugging and problem-solving skills.

Finally, I learned that managing project scope is essential. Completing a smaller, functional game with reusable systems provides a stronger foundation than attempting to implement too many unfinished features.

## Credits

- David McGregor – Game development, programming, gameplay systems, and integration.
- Epic Games – Unreal Engine and Third Person template.
- CITA417 course materials – Gameplay foundation and technical guidance.

Additional third-party asset credits should be listed here, if applicable.

## Project Links

- **GitHub Repository:** Insert repository URL.
- **Playable Windows Build:** Insert download URL.
- **Final Presentation:** Insert presentation link, if available.
- **Final Version:** Insert final Git tag or commit identifier.
