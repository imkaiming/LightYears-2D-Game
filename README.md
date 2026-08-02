🚧 Work in progress

This project is a c++ game based on a udemy course
https://www.udemy.com/course/complete-game-development-series-04-making-a-game-with-c/


The project is separated in 2 part, the engine and the game itself.
The engine handle ...
The game handle ...

I am not following exactly the demonstrations code as I progress through the 
course. Im trying to implement it my own way.


I Added a BulletPool system that instantiates a fixed numbers of bullets to 
avoid rewriting and resizing the actors vector in the level at each tick. 
The Bullets lifecycle would have required constant modification of the main 
vector, which would have caused performance issues. But honestly for the needs
of the game, I think we can consider that premature optimization or over 
engineering. 
Also it was originally the level that was responsible to update and render the
actors but now and only for the bullets actors this it the bullet Pool attached
to the weapons that are responsible of updating and rendering the bullets only.
Maybe there is an issue with giving too much responsability to the bullet Pool.
This level of complexity makes it way harder to debug. I will take notes of 
this for the future projects.


Also added the mlohmann_josn library to centralize the path to resources in 
the json file itself, at a human level. it is more convenient to modify the 
json than to hardcode the relative path in different place in the code.


As I am currently learning c++ I took opportunity to use standard algorithms
as much as possible. I admit that sometimes it can reduces the readibility of 
the code.


Added Interfaces for code modularity for polymorphism.


There might be some coupling (Working on it)

we use 2dbox 3.1.1 instead of the 2.4.1
I used sfml 3.0.0 instead of 2.5.1



2D game engine written in C++.
Focus: rendering, ECS, audio integration, tooling.

This project is actively developed and not production-ready.


---

build command : 

```bash
cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Debug

cmake --build out
```
