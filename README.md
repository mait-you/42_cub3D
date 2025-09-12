# MiniLibX Guide - Low Level Graphics on macOS

## What is MiniLibX?

MiniLibX is a **simple graphics library** for C programming. It helps you make:
- Windows with graphics
- Basic drawings (lines, circles, pixels)
- Handle keyboard and mouse events
- Display images

MiniLibX is an easy way to create graphical software, without any X-Window/Cocoa programming knowledge.

## How MiniLibX Works on macOS (Low Level)

### The Old Way vs New Way

**Old Way (Linux):**
- Used X11 system
- Needed XQuartz on Mac
- More complex setup

**New Way (macOS):**
- Uses Cocoa (AppKit) and OpenGL without X11
- Direct connection to macOS graphics
- Faster and simpler

### What Happens Inside macOS?

When you use MiniLibX on macOS, this happens:

1. **Your C Code** → Calls MiniLibX functions
2. **MiniLibX Library** → Talks to macOS frameworks
3. **AppKit Framework** → Creates windows and handles events
4. **OpenGL Framework** → Draws graphics fast using GPU
5. **macOS System** → Shows everything on screen

```
Your Program → MiniLibX → AppKit + OpenGL → GPU → Screen
```

## Why We Need Those LDFLAGS?

The line `LDFLAGS = -lmlx -framework OpenGL -framework AppKit` tells the compiler:

### `-lmlx`
- **What it does**: Links the MiniLibX library
- **Why we need it**: Your program needs MiniLibX functions
- **Low level**: Connects your code to `libmlx.dylib` file

### `-framework OpenGL`
- **What it does**: Links OpenGL framework
- **Why we need it**: MiniLibX uses OpenGL for fast graphics
- **Low level**: Uses GPU for drawing (much faster than CPU)
- **What it gives**: Hardware acceleration for graphics

### `-framework AppKit`
- **What it does**: Links AppKit (Cocoa) framework
- **Why we need it**: MiniLibX needs Cocoa of MacOSX (AppKit)
- **Low level**: Creates native macOS windows and events
- **What it gives**: 
  - Window creation
  - Keyboard/mouse input
  - macOS look and feel

## Simple Example with Explanation

```c
#include <mlx.h>

int main(void)
{
    void *mlx_ptr;      // Connection to graphics system
    void *win_ptr;      // Window pointer
    
    // Step 1: Connect to graphics system (AppKit + OpenGL)
    mlx_ptr = mlx_init();
    
    // Step 2: Create window using AppKit
    win_ptr = mlx_new_window(mlx_ptr, 800, 600, "My Window");
    
    // Step 3: Keep window open and wait for events
    mlx_loop(mlx_ptr);
    
    return (0);
}
```

### What Happens Low Level:

1. `mlx_init()` - Creates connection to AppKit and OpenGL
2. `mlx_new_window()` - Asks AppKit to create native macOS window
3. `mlx_loop()` - Starts event loop (waits for keyboard, mouse, close button)

## Makefile Example (C Language)

```makefile
NAME = my_program
SOURCES = main.c
OBJECTS = $(SOURCES:.c=.o)

# Compiler settings for C
CC = cc
CFLAGS = -Wall -Wextra -Werror

# Link flags - THIS IS THE IMPORTANT PART
LDFLAGS = -lmlx -framework OpenGL -framework AppKit

# Build rule
$(NAME): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $(NAME)

# Object files rule
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean rules
clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean $(NAME)
```

