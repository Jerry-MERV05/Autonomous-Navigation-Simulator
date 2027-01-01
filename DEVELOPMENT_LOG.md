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

I added 'PROJECT_REQUIREMENTS.md' and updated 'PROJECT_PLAN.md' to docs/. <br/>
Next phase in the development process is to define the architecture of the different components and how they should interact with each other.<br/><br/>


---


# 12/28/2026 - Design the Environment component interface

The objectives are:
  - How should the data be represented (best-suited data structure)?
  - What operations should the component perform (Responsibilities)?
  - How should other components interact with each other? What would be implemented in its Interface? 
  - How will we verify correctness (testing)?

#### Matter 01 - How should the 2D Grid be represented inside 'Environment'? <br/>


I think using a dynamic 2d array could be an optimal choice. It offers flexible dimensions ad we only allocate memory for the work we do and free when it is no longer needed, however this requires careful memory management. Furthermore, a fixed array size doesn't do well with changes, extensibility, or scalabity.<br/>
**Solution** -> use C++ std::vector<std::vector<?>>. It is a dynamic 2d array (uses dynamic memory allocation) and unlike manually allocated arrays, it automatically manage the allocated memory but it introduces some memory overhead.<br/>
So for the Simulator, we can create environments of different size without worrying about memory management.<br/>

### DESIGN DECISION #6

Environment representation: std::vector<std::vector<int>><br/><br/>

-Suppose the Pathfinder wants to determine whether a position is traversable, then it asks the Environment component.<br/>
-> The Environment checks whether the coordinate is within the grid boundaries and whether the cell contains an obstacle (hence provides operations for checking using encapsulation).<br/><br/>

### DESIGN DECISION #7
#### Environment Component's Interface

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
**IMPORTANT** -  Exceptions are useful for exceptional failures, while return values (False) often work better for expected outcomes. 


---

# 12/29/2026 - Implementation (Environment)

I implemented environment.hpp and environment.cpp. <br/>
While implementing environment.cpp, I was wondering whether the 2d grid is randomly generated or I would have to set each cell, and also, would the destination be set by a user or is it randomly generated by the simulator? <br/>
**!** For the first version, I will keep it both simple and predictable as recommended by copilot. The destination is specified by the simulator. Random generation introduces additional considerations; later I could allow users to enter coordinates or generate destinations randomly. <br/><br/>

Next phase in the development process is to implement the robot component/interface. <br/><br/>

---


# 12/30/2026 - Design the Robot component interface & Project Architecture

I added 'PROJECT_ARCHITECTURE.md' and started working on the design of robot.hpp and robot.cpp.<br/><br/>

The objectives are:
  - How should the data be represented (best-suited data structure)?
  - What operations should the component perform (Responsibilities)?
  - How should other components interact with each other? What would be implemented in its Interface?

The robot knows and maintains its position, perform four-directional movements, and follows the path returned by pathfinder. 

~What private attributes should the Robot class contain to represent its current position?<br/>
I consider storing the position as a single coordinate object, such as std::tuple<int, int>. Why? Primarily for consistency. Using a struct would be otherwise simpler regarding member element access. Later, I could refactor components to use a shared Position struct which communicates the meaning of its data more clearly.<br/>

** From 'DESIGN DECISION #9', it will also have an environment reference as a private attribute.

### DESIGN DECISION #8

For our initial implementation:

    > The Robot stores its position as std::tuple<int, int>.
    > The first element represents x.
    > The second element represents y.
    > The position remains private.
    > Other components access it through public methods.

The movements are coordinate-based (not direction-based). <br/>
First, pathfinder returns a sequence of coordinates representing the path from the robot's starting position to its destination.<br/>
For robustness, and because later we might add dynamic obstacles, the robot also verifies the coordinate is adjacent to its current position (1 cell over) by performing (x_2 - x_1) + (y_2 - y_1).<br/><br/>

! I was thinking that the robot would simply have to follow the path return by pathfinder because 'pathfinder' communicates with 'environment' in the frist place, hence the path positions can only be valid because it checks correctness.<br/>
**BUT** robot should also validate movements. It ensures movement integrity and protects from environmental changes.

### DESIGN DECISION #9

The Robot will:

1. Receive the next coordinate.
2. Verify that it is exactly one cell away.
3. Ask Environment whether the position is traversable.
4. Update its position only if both conditions are satisfied.

#### Error Handling <br/>
I hesitated between returning false to indicate that movement failed and throwing an exception. <br/>
**IMPORTANT** -  Exceptions are useful for exceptional failures, while return values (False) often work better for expected outcomes. <br/>
Hard to say. A blocked movement is both an exceptional failure and resulting from an expected outcome. <br/>
Copilot - "...it is rather a failure and not necessarily an exceptional failure."<br/>
Therefore, it returns true on success or false on failure.


Additionally, the Robot should receive an Environment reference during construction and keep it for future movement checks. This keeps the code simple and reduces overhead.

### DESIGN DECISION #10 (Environment Dependency)

  1) Robot stores a reference to Environment.
  2) The reference is initialized through Robot's constructor.
  3) Robot can query Environment but cannot modify it through this reference.
  4) Simulator creates Environment before Robot.

### DESIGN DECISION #11
#### Robot Component's Interface

| Operation | Function |
| :---: | :---: |
| getPosition() | Returns the Robot's current coordinates.  |
| moveTo() | Returns whether a move was successful. |
| checkDistance() | Returns whether a target coordinate is exactly one cell away. |


---


# 12/31/2026 - Implementation (Robot)


! During implementation, I was thinking whether we should getPosition() by extracting the first position in the array of position sequence passed by pathfinder. In that case we would also need a private attribute representing the path to follow (and this one can be a copy) and whenever a move is successful we wpuld remove the first element of our 'path' (acting as a queue).<br/>
**BUT** Copilot recommended that getPosition() return the Robot's stored current position instead, independently of its path. My proposal introduces another responsibility and generates another scenario, which I will later consider if I want Robot to execute navigation plans more independently.

  * Also, supposing the robot is halfway through its path when a new obstacle appears, the simulator should decide whether the remaining path needs to be recalculated. 

### DESIGN DECISION #12
For Version 1:

    Simulator: Stores the path, coordinates movement, and specifies the starting position instead (revised).
    Pathfinder: Calculates or recalculates the path when requested.
    Robot: Maintains its current position and executes individual movements.
    
I added a checkDistance() as a private member function to ensure movements of exactly 1 cell.

Challenge: I realized my constructor initializes the robot at (0, 0), but what if the position is occupied or the environment is empty? So I am considering that the simulator specifies the starting position instead. <br/>
Additionally, The Simulator should ensure that it provides a valid starting position, however, Copilot recommended that Robot also validates the position during construction because I might eventually create a Robot independently of Simulator and besides, it ensures integrity.<br/>

    *****IMPORTANT***** checkDistance() uses integer subtraction, hence extreme integer coordinates could cause signed integer overflow for extremely large environments. This should be an acknowledged limitation for the project.


---


# 01/01/2027 - Testing 1 (Environment + Robot) & Happy New Year

