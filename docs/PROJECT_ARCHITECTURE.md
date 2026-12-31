---

<div align="right">

## PP1

</div>

---

# Autonomous Navigation Simulator
**Version:** 0.1   
**Date:** 12/30/2026  
**Document Identifier:** 


---

# Revision History

| Date | Version | Description |
|------|---------|------------|
| 12/30/2026 | 0.1 | Initial Design |

---


## 1. Architecture Overview

The Autonomous Navigation Simulator follows a modular, object-oriented architecture designed around separation of concerns and encapsulation.

The system consists of four primary components:

1. Environment
2. Robot
3. Pathfinder
4. Simulator

Each component has a clearly defined responsibility and communicates with other components through established interfaces.

The initial implementation focuses on navigation within a fully known, two-dimensional environment.

Future versions will introduce simulated sensors, incomplete environmental knowledge, and dynamic path recalculation.

---

## 2. Component Responsibilities
### 2.1 Environment

The Environment component manages the simulated world.

Responsibilities:

    Initialize and maintain a two-dimensional grid.
    Manage obstacle placement and removal.
    Validate grid coordinates.
    Determine whether positions are traversable.
    Provide environment dimensions.

Design decisions:

    The grid is represented using std::vector<std::vector<int>>.
    Grid dimensions are specified during initialization.
    All cells are initially empty.
    Obstacles are represented by the value 1.
    Empty cells are represented by the value 0.
    The internal grid is private.
    Other components interact with the Environment through public methods.

### 2.2 Robot

The Robot component represents the simulated autonomous robot.

Responsibilities:

    Maintain the robot's current position.
    Execute movement commands.
    Respect environment boundaries and obstacles.
    Follow paths calculated by the Pathfinder.

Design decisions:

    The robot's position is stored separately from the Environment grid.
    Movement is restricted to four directions:
    Up
    Down
    Left
    Right
    Diagonal movement is excluded from the initial implementation.

### 2.3 Pathfinder

The Pathfinder component calculates navigation routes.

Responsibilities:

    Search the environment for a valid route.
    Determine whether a destination is reachable.
    Calculate a shortest path.
    Return the calculated path to the calling component.

Design decisions:

    Breadth-First Search (BFS) is the initial pathfinding algorithm.
    Each movement has an equal cost of 1.
    BFS explores reachable positions level by level.
    Parent relationships are recorded to reconstruct the shortest path.
    The result contains:
    A Boolean indicator specifying whether a path was found.
    A sequence of coordinates representing the path.
    Pathfinder does not control robot movement.

### 2.4 Simulator

The Simulator component coordinates the simulation.

Responsibilities:

    Initialize the Environment and Robot.
    Establish starting and destination positions.
    Configure obstacles.
    Request path calculations from Pathfinder.
    Coordinate robot movement along calculated paths.
    Report simulation outcomes.

Design decisions:

    Initial environment configurations are predefined.
    The Simulator specifies the destination.
    User-defined and randomly generated configurations are deferred.

---

## 3. Component Interactions

The initial simulation follows this sequence:

1) Simulator initializes the Environment.
2) Simulator requests obstacle placement.
3) Environment validates and updates its grid.
4) Simulator initializes the Robot and destination.
5) Simulator requests a route from Pathfinder.
6) Pathfinder queries Environment for traversable positions.
7) Pathfinder calculates and returns a shortest path.
8) Simulator coordinates Robot movement along the returned path.
9) Simulator reports whether the destination was reached.

If no path exists, Pathfinder reports failure and the Simulator handles the unsuccessful navigation attempt.

---

## 4. Encapsulation and Interfaces

Components communicate through public interfaces rather than directly modifying one another's internal state.

Environment

- Provides coordinate validation.
- Provides traversability checks.
- Supports obstacle placement and removal.
- Exposes environment dimensions.

Robot

- Provides controlled movement operations.
- Exposes its current position.

Pathfinder

- Accepts the information required for path calculation.
- Returns a pathfinding result.

Simulator

- Coordinates interactions between components.

---

## 5. Error Handling

The simulator distinguishes between invalid operations and expected navigation outcomes.

### Invalid Operations

Invalid configuration operations, such as placing an obstacle outside the grid, are handled using C++ exceptions.

### Expected Navigation Outcomes

Expected conditions are handled through return values or status indicators.

Examples include:

a. A blocked movement.

b. An unreachable destination.

c. A failed pathfinding attempt.

This distinction prevents ordinary navigation conditions from being treated as exceptional programming errors.

---

## 6. Initial Scope and Future Extensions
Initial Implementation

The first version includes:

    - A fully known 2D environment.
    - Static obstacles.
    - Four-directional movement.
    - BFS shortest-path calculation.
    - Robot movement along calculated paths.
    - Basic visualization.
    - Navigation success and failure reporting.
    - Future Extensions

Potential enhancements include:

    + Virtual sensors.
    + Partially known environments.
    + Incremental environmental discovery.
    + Dynamic obstacle detection.
    + Path recalculation.
    + Alternative pathfinding algorithms.
    + Diagonal movement.
    + Advanced graphical visualization.

---


## 7. Architectural Principles

The project follows these principles:

#### Separation of Concerns

  * Each component is responsible for a specific aspect of the simulation.

#### Encapsulation

  * Internal component data is protected and accessed through defined interfaces.

#### Modularity

  * Components can be developed, tested, and modified independently.

#### Extensibility

  * The architecture should support future capabilities without requiring unnecessary changes to existing components.

#### Incremental Development

  * The simulator is developed in small, testable stages, beginning with essential functionality.

---

## AI Assistance Disclosure

This document was drafted with assistance from Microsoft 365 Copilot (GPT-6). Architectural decisions were discussed collaboratively, with final decisions made by Jerry Merveille..
