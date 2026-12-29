# 12/26/2026 - Design process

## -- Design decisions --

### DESIGN DECISION #1 (Movements)
  The robot will move in 4 directions (up, doen, left, and right). Moving diagonally could be introduced in a later version of the project. <br/>
  A 2D grid will be used as the environment, inside which the obstacles, the destination, and the empty or free spaces are represented. <br/>
  
### DESIGN DECISION #2 
  Copilot - **"Should the robot's position be stored directly inside the grid, or should the robot maintain its own position separately?"** <br/><br/>
  
  ! I thought the position could be stored either way but storing it inside the grid sounded easier, which could have allowed for faster checks of surroundings. <br/>
  **BUT** having the robot maintaining its own position separately is preferable because this creates a more dynamic system where multiple robots, sensors, moving obstacles, and other possibly more sophisticated algorithms can be later introduced.
  
      Envirionment -> 2D grid that stores coordinates and obstacles
      Robot -> Only need to store its coordinate
      Destination -> Stored as a coordinate
  
### DESIGN DECISION #3 (Coordinates)
  -- What should we check before allowing movements? <br/>
  For the 2D grid, column numbers increase from left to right, and since the robot stores its own position, it would only need to check whether there is any obstacle lying at the new position it is trying to reach and whether the position is inside the environment. <br/>
  If both conditions are satisfied, the robot can move. <br/>
  
### DESIGN DECISION #4 (Navigation)
  What algorithm is best suited? <br/>
  Copilot - '... BFS because every movement has the same cost.' <br/>
  But what happen when the robot encounters an obstacle between itself and its destination, how could it determine whether going around the obstacle will eventually lead to the destination? <br/><br/>
  
  ! My thoughts were that the robot cannot possibly know whether going around could lead to the destination. It would have to guess by simulating multiple move decisions and choose the one that successfully reached the destination. <br/>
  **BUT** assuming the robot knows its position, destination, and the locations of all obstacles (complete knowledge), hence it has a complete map of its environment and can compute possible routes before moving by using BFS. In case the robot has an incomplete knowledge of its environment, 'virtual' sensors can be introduced. The robot would observe its surroundings, updatte its knowledge, and recompute a route if needed. <br/><br/>
  
  ** Movements could be enqueued as nodes and using BFS, add the reachable positions level by level until destination is reached and then determine a path by checking whether we arrived at the destination within a current iteration (whenever a node links to the destination).<br/><br/>

  -But how does BFS remember the path? (Union-find) -> Record each discovered/reachable coordinates' parents.<br/>
  -Destination Is Unreachable?<br/>
  Solution (via the pathfinder component) : Use a state indicator that, when set to false, indicates that the destination is not reachable (queue becomes empty).<br/>
  If a path exists, we go backward to reconstruct it. <br/> 

### DESIGN DECISION #5 (Separation of responsibilities)

    * Environment: Stores the grid and obstacles.
    * Pathfinder:	Calculates a valid shortest path using BFS.
    * Robot:	Maintains its position and performs movements.
    * Simulator:	Coordinates the components and manages the simulation.

  ~ Modular software design - It promotes extensibility and makes testing easier. <br/><br/>


---

# 12/27/2026 - Documentation

I added 'PROJECT_REQUIREMENTS.md' and updated 'PROJECT_PLAN.md' to docs/.
Next phase in the development process is to define the architecture of the different components and how they should interact with each other.<br/><br/>


---


# 12/28/2026 - Design the Environment component interface

The objectives are:
  - -How should the data be represented (best-suited data structure)?
  - -What operations should the component perform (Responsibilities)?
  - -How should other components interact with each other? What would be implemented in its Interface? 
  - -How will we verify correctness (testing)?

#### Matter 01 - How should the 2D Grid be represented inside 'Environment'? <br/>


I think using a dynamic 2d array could be an optimal choice. It offers flexible dimensions ad we only allocate memory for the work we do and free when it is no longer needed, however this requires careful memory management. Furthermore, a fixed array size doesn't do well with changes, extensibility, or scalabity.<br/>
**Solution** -> use C++ std::vector<std::vector<?>>. It is a dynamic 2d array (uses dynamic memory allocation) and unlike manually allocated arrays, it automatically manage the allocated memory but it introduces some memory overhead.<br/>
So for the Simulator, we can create environments of different size without worrying about memory management.<br/>

### DESIGN DECISION #6

Environment representation: std::vector<std::vector<int>><br/><br/>

-Suppose the Pathfinder wants to determine whether a position is traversable, then it asks the Environment component.<br/>
-> The Environment checks whether the coordinate is within the grid boundaries and whether the cell contains an obstacle (hence provides operations for checking using encapsulation).<br/><br/>

## Environment Component's Interface

| Operation | Function |
| :---: | :---: |
| isWithinBounds() | Checks whether coordinates are valid.  |
| isTraversable()	| Checks whether a position can be occupied. |
| addObstacle()	| Places an obstacle at a valid position. |
| removeObstacle() | Removes an existing obstacle. |
| getRows()	| Returns the environment's height. |
| getColumns() | Returns the environment's width. |

#### Error Handling <br/>
Using error handling through exception would be safer and more explicit to why the operation failed is reasonable but requires proper exception handling. <br/>
**IMPORTANT** -  Exceptions are useful for exceptional failures, while return values (False) often work better for expected outcomes. <br/><br/>


---

