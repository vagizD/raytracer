## Raytracer

The project implements a discrete C++ raytracer from scratch.

## Usage

You can build two source files in order to explore the functionality. The following script builds
the executables on Linux:

```bash
sudo apt-get install libpng-dev cmake
cd </path/to/raytracer>
mkdir build
cd build
cmake ..
make
```

One can render all examples from `objects` folder:

```bash
./raytracer
```

One can use the raytracer with custom options and `.obj` files:

```bash
./raytracer_custom
```

For example, you can render a deer in depth mode:

```bash
./raytracer_custom --obj objects/deer/CERF_Free.obj --out objects/deer/deer_normal.png --width 500 --height 500 --from 100 200 150 --to 0 100 0 --depth 1 --mode normal
Unknown argument: objects/deer/CERF_Free.obj
```

## Implementation

The raytracer consists of three major parts.

### 1. Geometry.

Phong Model is used for light modelling. The geometry is built using `std::array` - vectors of size $3$.

### 2. Reader.

The parser for `.obj` and corresponding `.mtl` files.

### 3. Rendering.

The recursive ray tracing procedure. Closest objects are found in linear manner, with potential improvement
to implement BVH trees.
