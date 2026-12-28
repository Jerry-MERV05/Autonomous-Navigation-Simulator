---

<div align="right">

## PP1

</div>

---

# Autonomous Navigation Simulator
**Version:** 0.1   
**Date:** 12/27/2026  
**Document Identifier:** Software Development Plan

---

# Revision History

| Date | Version | Description |
|------|---------|------------|
| 12/27/2026 | 0.1 | Initial Design |

---

## 1. Project Overview

The Autonomous Navigation Simulator is a C++ application that simulates a robot navigating a two-dimensional environment.

The robot must determine a path from its starting position to a destination while avoiding obstacles.

The project will initially use a completely known environment. Later versions will introduce virtual sensors and navigation with incomplete environmental information.

---

## 2. Functional Requirements

These describe what the simulator must accomplish.

| ID | Requirement |
| :---: | :---: |
| FR-01	| The simulator shall represent an environment using a 2D grid. | 
| FR-02	| The environment shall support empty cells and obstacles. | 
| FR-03	| The robot shall maintain its position using row and column coordinates. | 
| FR-04	| The robot shall support four-directional movement. | 
| FR-05	| The simulator shall prevent movement outside the grid boundaries. | 
| FR-06	| The simulator shall prevent movement into obstacles. | 
| FR-07	| The Pathfinder shall calculate a shortest path using BFS. | 
| FR-08	| The Pathfinder shall return a success indicator and a sequence of coordinates. | 
| FR-09	| The robot shall follow the calculated path. | 
| FR-10	| The simulator shall report whether the destination was reached. | 
| FR-11	| The simulator shall provide a basic visualization of the environment and robot's movement. | 

---

## 3. Nonfunctional Requirements

These describe qualities the simulator should maintain.

| ID | Requirement |
| :---: | :---: |
| NFR-01 |	The simulator shall be implemented primarily in C++.  |
| NFR-02 |	The project shall use a modular architecture. |
| NFR-03 |	Components shall have clearly defined responsibilities. |
| NFR-04 |	The simulator shall handle unreachable destinations without crashing. |
| NFR-05 |	The project shall include tests for important functionality. |
| NFR-06 |	The project shall maintain documentation of development progress. |

---

## 4. Initial Components
| Component |	Responsibility |
| :---: | :---: |
| Environment |	Manage the grid and obstacles. |
| Robot	| Manage position and execute movements. |
| Pathfinder |	Calculate shortest paths using BFS. |
| Simulator	| Coordinate the simulation. |

NOTE: These are conceptual components. C++ classes or interfaces aren't final.

---

## 5. Future Enhancements

The following features are outside the initial implementation:

    - Virtual distance sensors.
    - Navigation with incomplete environmental knowledge.
    - Dynamic obstacle detection.
    - Path recalculation.
    - Use of A* or Dijkstra's algorithm.
    - Diagonal movement.
    - More advanced graphical visualization.

---

## AI Assistance Disclosure

This document was drafted with assistance from Microsoft 365 Copilot (GPT-6). Project requirements and design decisions were discussed collaboratively, with final decisions made by Jerry Merveille.
