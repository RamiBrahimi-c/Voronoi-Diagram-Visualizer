# Voronoi Diagram Visualizer

This project is a C program using SDL2 to generate and visualize Voronoi diagrams in real time. Each region in the diagram is colored based on the closest randomly generated seed point. The application allows for interactive exploration and exporting of the diagram as a PPM image.

---

## Features

- **Random Seed Generation:**  
  Generates a set of random colored points ("seeds") on a 2D grid.

- **Voronoi Diagram Rendering:**  
  For each pixel, the program finds the nearest seed and colors the pixel accordingly, creating a Voronoi diagram.

- **Interactive Controls:**  
  - `ESC`: Quit the application.
  - `a`: Print current seed positions to the console.
  - `r`: Regenerate random seeds and colors.
  - `n`: Toggle between displaying seeds as points or as small circles.
  - `s`: Save the current diagram as a PPM image (`voronoi-diagram.ppm`).

- **PPM Export:**  
  You can export the current Voronoi diagram as a PPM image using the `s` key.

---

## How It Works

- The main rendering function is `renderVoronoi`, which loops over every pixel, finds the closest seed, and sets the pixel color.
- Seeds are managed as arrays of `Point` and `Seed` structs.
- The program uses SDL2 for window management and drawing.
- The Voronoi diagram is recomputed and redrawn every frame for real-time interactivity.

---

## Build Instructions

Make sure you have SDL2 installed. Then compile with:

```sh
gcc main.c -o voronoi -lSDL2 -lm
```

---

## Run Instructions

```sh
./voronoi
```

---

## Example Usage

- Launch the program to see a Voronoi diagram with 10 random seeds.
- Press `r` to randomize the seeds and colors.
- Press `n` to toggle between seed display modes.
- Press `s` to save the current diagram as a PPM image.
- Press `ESC` to exit.

---

## About `test.c`

The `test.c` file is a minimal, standalone C program for generating Voronoi diagrams and exporting them as PPM images **without using SDL**. It is useful for testing, benchmarking, or generating Voronoi images in batch mode.

**Key points:**
- Uses the same Voronoi logic as the main SDL program, but writes directly to a 2D array and outputs to PPM files.
- Generates both ASCII (`test.ppm`) and binary (`test_b.ppm`) PPM images.
- Useful for verifying the Voronoi algorithm or creating images without a graphical window.

**How to use:**
```sh
gcc test.c -o test -lm
./test
```
This will create `test.ppm` and `test_b.ppm` in the current directory.

---

## Proposed Enhancements

1. **Performance Optimization:**  
   The current algorithm is O(WIDTH × HEIGHT × SEEDS). Consider using spatial partitioning or parallelization for faster rendering.

2. **Interactive Seed Manipulation:**  
   Allow users to add, move, or remove seeds using mouse input.

3. **Custom Seed Colors:**  
   Let users choose or randomize color palettes.

4. **Resizable Window:**  
   Support dynamic resizing and adapt the diagram accordingly.

5. **Export to More Formats:**  
   Add support for PNG or BMP export using SDL_image or stb_image_write.

6. **Anti-Aliasing:**  
   Smooth region edges for better visual quality.

7. **Save/Load Seed Configurations:**  
   Allow saving and loading of seed positions and colors for reproducibility.

8. **Code Documentation:**  
   Add more comments and documentation for maintainability.

---

## License

This project is provided as-is for educational and demonstration purposes.

---


**Contributions and suggestions are welcome!**