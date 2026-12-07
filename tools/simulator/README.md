# Generate the QuickSort visual

The native program sorts the displayed input with the actual library and writes a self-contained SVG. It needs CMake and a C++11 compiler; no Arduino board or graphics dependency is required.

Run from the repository root:

```sh
cmake -S tools/simulator -B build-visuals
cmake --build build-visuals --config Release
./build-visuals/quicksort_visuals docs/images/quicksort.svg
```

With Visual Studio, use `build-visuals/Release/quicksort_visuals.exe` for the final command.
