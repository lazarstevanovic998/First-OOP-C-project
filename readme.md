**Object-Oriented Programming in C++ — 3 Mini-Projects (Visual Studio 2022)**

[C++ / MSVC] [Visual Studio 2022] [OOP] [Inheritance] [Polymorphism] [Operator Overloading] 

A collection of three OOP-focused C++ assignments (Task1–Task3), built as separate Visual Studio solutions.
Each task is designed to practice clean class design, inheritance + virtual methods, deep copying / cloning, and safe resource handling.

**What’s inside**

 3 standalone C++ projects (Task1, Task2, Task3)

 Inheritance & polymorphism (virtual methods, dynamic binding)

 Operator overloading used for expressive APIs

 Deep copy / clone patterns where object ownership matters

 Custom data structures (linked list for notifications)

 Works in Visual Studio 2022 via .sln + Local Windows Debugger

.
├── Task1/
│   ├── Project1.sln
│   ├── Project1/ (cpp/h files)
│   └── text_of_the_task1.pdf
├── Task2/
│   ├── Task2.sln
│   ├── Task2/ (cpp/h files)
│   └── text_of_the_task2.pdf
├── Task3/
│   ├── Task3.sln
│   ├── Task3/ (cpp/h files)
│   └── text_of_the_task3.pdf  


**The task statements are provided inside each task folder as .pdf.**

**How to run (Visual Studio 2022)

Install Visual Studio 2022 + workload: Desktop development with C++

Open one of the solutions:

Task1/Project1.sln

Task2/Task2.sln

Task3/Task3.sln

In Visual Studio:

Select x64 (or Win32 if needed)

Click Local Windows Debugger

Output appears in the Debug Console


**Task 1 — Terrain Map with Polymorphic Fields**

[Polymorphism] [Virtual clone()] [Operator overloading] [Deep copy]

**Idea**

Task 1 models a 2D map composed of different field types, where each field has a concept of impassability and a printable label.
The map owns a grid of pointers to the base class (Field) while storing derived objects like:

Plain Field (P)

Forest Field (S) — includes a density parameter

Road Field (Z / K) — includes road material like stone or dirt

**What the code demonstrates**

Inheritance + virtual functions (label(), clone(), etc.)

A map that supports:

Replacing a field at a given position

Updating terrain difficulty using operators:

m += value and m -= value (adjust impassability across the map)

Printable output using operator<<

**Results (console output)**



**Task 2 — Notification System (Users, Posts, Lists)**

[Custom linked list] [Ownership] [Clone] [Operator overloading]

**Idea**

Task 2 implements a small notification engine:

Users can generate notifications (e.g., Post notifications)

Notifications are stored in a custom list

The system tracks read/unread state and supports printing & querying

**Core components (from code)**

Notification (base class)

Unique id, timestamp, read/unread flag

clone() for safe copying into containers

Polymorphic printing through virtual hooks

Post (derived notification type)

Adds post-specific metadata (who posted, content, etc.)

NotificationList

Implemented as a linked list

Owns stored notifications (deletes them in destructor)

Useful overloaded operators:

list += notification → add a cloned copy

+list → count unread

list() → print unread

!list → mark all as read

~list → clear all

list[id] → get unread notification by id

**Results (console output)**


**Task 3 — Card Game Model (Players, Decks, Wizards & Fighters)**

[Class hierarchies] [Static IDs] [Game logic] [Collections]

**Idea**

Task 3 models a simplified card game with:

Cards that have energy cost, names, unique IDs

Specialized cards (e.g., Fighter, Wizard) with different activation logic

A Player that manages:

deck

hand

activated cards

graveyard

life points

**Core components (from code)**

Card (base class)

Static ID generation

Polymorphic activate() behavior

Printable card info via overridden output

Fighter / Wizard (derived classes)

Different behavior when used/activated

CardCollection

Manages groups of cards (ownership + iteration)

Player

Draw/play/activate cards, update life, move cards between zones

**Results (console output)**

**Quick comparison (what each task “proves”)**
Task	Topic	Main OOP focus	“Signature” feature
1	Terrain map	Polymorphism + cloning	Map owns Field* + derived fields
2	Notifications	Ownership + custom container	Linked list + unread/read operators
3	Card game	Class hierarchy + game state	Player zones + activation logic


**Tech stack**

Language: C++ (MSVC toolchain)

IDE: Visual Studio 2022

Paradigms: OOP, inheritance, polymorphism, RAII-style ownership

I/O: Console output (debug console)

**Skills demonstrated** 

Object-oriented design (clean responsibilities, extensible base classes)

Polymorphism in practice (virtual methods, base pointers to derived objects)

Safe copying via clone() (avoids slicing, respects dynamic type)

Operator overloading used as an API design tool (not “just for show”)

Memory ownership discipline (containers delete what they own)