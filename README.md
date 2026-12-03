# hellbliss

**hellbliss** is a lightweight 2D game engine written in C++.

The engine provides basic game development functionality, including scenes, objects, scripts, input handling, logging, rendering, and resource management.

## Core concepts

### Scenes and Objects

A scene is the main container for game objects. Objects can also contain other objects, allowing you to build hierarchies and organize game entities.

Each object has an integer position and size. This keeps basic object transformations straightforward and easy to work with.

### Scripts

Scripts are components attached to objects. They define object behavior and provide three main methods:

- `start()` - called when the script is added to an object.
- `update(float dt)` - called every frame. Receives the frame's delta time as a parameter.
- `render()` - called during the rendering phase. Can be used to implement custom rendering for objects.

This approach allows game logic and rendering behavior to be separated into reusable components.

## Rendering

The engine provides a built-in rendering system with support for sprites, textures, shaders, and raycasting.

### Sprites

Sprites are rectangular objects that can be rendered with a solid color or a texture. Textures are optional, allowing sprites to be used as simple colored rectangles.

Textured sprites support three display modes:

- `fit` — preserves the texture's aspect ratio while fitting it into the target area.
- `stretch` — stretches the texture to fill the target area.
- `tile` — repeats the texture across the target area.

### Shaders

The engine supports custom shaders, allowing you to control and customize the rendering process.

### Raycasting

The raycasting system allows you to detect interactions with objects and handle events such as hovering and mouse clicks.

Scripts can also implement custom rendering through their `render()` method.

## Resources

All resources are dynamic and remain as separate, accessible files. They are not compressed or packed into archives.

Textures and shaders can be loaded, replaced, and reloaded, including at runtime. This makes resource management straightforward and allows changes to assets without rebuilding or repacking the application.

## Input and Logging

The engine provides mouse and keyboard input handling, including button states and mouse movement and scroll data.

A logging system is also included for reporting information during development.

### Camera

The engine provides a camera system that controls the visible area of the scene. The camera can be moved and scaled, allowing you to follow objects, change the visible area, and implement zooming.

## Frame Rate

The engine includes a configurable FPS limiter with dynamic frame timing. It allows you to set a target frame rate while keeping delta time available for frame-independent updates.

#LICENSE
- MIT

*This engine is still a work in progress. It may break, behave unexpectedly, or question your life choices. I'm working on it.*
*Tested by trial and error. Powered by questionable decisions.*
