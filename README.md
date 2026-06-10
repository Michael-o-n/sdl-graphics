# SDL Gallery Wall Composition

Combines two rendered 3D scene images into a single framed wall composition using SDL2.

## Requirements

- SDL2
- SDL2_image

### Install dependencies (Ubuntu/Debian)
```bash
sudo apt install libsdl2-dev libsdl2-image-dev
```

## Build & Run

```bash
make
./gallery_wall
```

## Image Setup

Place the following PNG files in the same directory as the binary before running:

| File | Description |
|------|-------------|
| `blender_scene.png` | Rendered image of the Blender nature scene |
| `opengl_scene.png` | Screenshot of the OpenGL hexagonal prism |

If the images are missing, placeholder dark rectangles are shown instead.

## Controls

- `Escape` — quit

## Description

Renders a warm beige wall with two framed pictures hanging on it, each with a wooden outer frame, inner border, and cream mat. A subtle wire detail is drawn above each frame.
