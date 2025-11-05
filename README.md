# Combat-Game-Management-System
This project is a console-based combat tournament management system built in modern C++. It simulates the creation of players, their combat matches, point tracking, and ranking. The project showcases advanced OOP concepts such as abstraction, inheritance, operator overloading, linked lists, templates, and exception handling.


KEY FEATURES:

Player Management: Create, store, and display players with attributes such as height, weight, birth year, and performance statistics (wins, losses, ties, points).
Combat Simulation: Manage matches between players with outcomes affecting each player’s statistics and ranking.
Dynamic Data Structures: Implements a templated linked-list container (GameContainer) for storing and searching player data efficiently.
Error Handling: Uses exceptions and custom error classes (GameError) to handle invalid operations (e.g., duplicate players, invalid combat setup).
Ranking System: Automatically determines the top player based on accumulated points.
File Persistence: Saves and loads player data to and from a text file (combat_records.txt).
Operator Overloading: Implements custom << and >> operators for intuitive player input/output.
Virtual and Abstract Classes: Demonstrates use of pure virtual functions (CoreGame) and polymorphism.


CONCEPTS:

Object-Oriented Programming (OOP): Abstraction, Inheritance, Encapsulation, Polymorphism
Templates and generic programming (Node<T>, GameContainer<T>)
Dynamic memory management and destructors
Linked list implementation
Operator overloading (>>, <<, >=)
Exception handling (try, catch, custom error class)
File I/O with fstream
Menu-driven console interface


PROGRAM FLOW

The program starts by loading existing player data (if available).
Users can:
Create new players
Simulate combat games between players
View all players and statistics
Display the overall winner
Save data to a file before exiting
Each combat updates both players’ fight count, points, and record.
Once a player reaches the fight limit, they can no longer participate.
