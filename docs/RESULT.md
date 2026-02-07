# Result of the PoC research

This document summarizes the results of the Proof of Concept (PoC) research conducted on assimp.
The research aimed to evaluate the feasibility, performance, and potential applications of the subject under investigation.

## Features

Here are the features we wanted to evaluate:
- Support for various file formats (beyond .obj)
- Material and texture handling
- Animation support
- Ease of integration into existing projects
- Documentation and community support

### Supported File Format

- AMF
- 3DS
- AC
- SE
- ASSBIN
- B3D
- BVH
- COLLADA
- DXF
- CSM
- HMP
- IRRMESH
- IQM
- IRR
- LWO
- LWS
- MD2
- MD3
- MD5
- MDC
- MDL
- NFF
- NDO
- OFF
- OBJ
- OGRE
- OPENGEX
- PLY
- MS3D
- COB
- BLEND
- IFC
- XGL
- FBX
- Q3D
- Q3BSP
- RAW
- SIB
- SMD
- STL
- TERRAGEN
- 3D
- X
- X3D
- GLTF
- 3MF
- MMD

### Material and Texture Handling

- Material support (including multiple materials per model)
- Texture loading capabilities (using external libraries, already integrated)

### Animation Support

- Support for skeletal animations
- Keyframe animations support
- Morph target animations support

### Ease of Integration

- C++ library with a straightforward API
- Cross-platform compatibility (Windows, Linux, macOS)
- CMake support for easy integration into projects
- But maybe could not run on Android devices ? (such as headsets)

### Documentation and Community Support

- Comprehensive documentation available on GitHub
- Active community for support and contributions
- Regular updates and maintenance of the library

## Performance

You will find the performance samples in **samples** directory.

Memory used to load model: 19398656 KB (18944.000000 MB)
Loaded model 'models/tutorial_example.obj' in 201 ms.
Processed model data memory usage: 0 KB (0.000000 MB)
Processed model data in 4 ms.
Total mesh vertex count: 3566

Memory used to load model: 83722240 KB (81760.000000 MB)
Loaded model 'models/sponza.obj' in 1179 ms.
Processed model data memory usage: 0 KB (0.000000 MB)
Processed model data in 251 ms.
Total mesh vertex count: 161238

Memory used to load model: 2442297344 KB (2385056.000000 MB)
Loaded model 'models/san-miguel.obj' in 36575 ms.
Processed model data memory usage: 293322752 KB (286448.000000 MB)
Processed model data in 12218 ms.
Total mesh vertex count: 29845469

### Loading Speed

| Model                | Load Time (ms)  | Number of Vertices |
|----------------------|-----------------|--------------------|
| tutorial_example.obj | 201             | 3566               |
| sponza.obj           | 1179            | 161238             |
| san-miguel.obj       | 36575           | 29845469           |

```mermaid
xychart
    title "Loading Speed (ms)"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "Time (ms)"
    line [9,763,33745]
```

| Model                    | Time / Vertex (ms) | Time / Vertex (µs)  |
|--------------------------|--------------------|---------------------|
| tutorial_example.obj     | 0.056 ms           | 56.4 µs             |
| sponza.obj               | 0.007 ms           | 7.3 µs              |
| san-miguel.obj           | 0.001 ms           | 1.2 µs              |

```mermaid
xychart
    title "Time per Vertex (µs)"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "Time (µs)"
    line [56.4,7.3,1.2]
```

| Model                | ms / 1M vertices |
|----------------------|------------------|
| tutorial_example.obj | ~56000 ms          |
| sponza.obj           | ~9700 ms          |
| san-miguel.obj       | ~11270 ms         |

```mermaid
xychart
    title "Milliseconds per 1M Vertices"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "ms / 1M vertices"
    line [56000,9700,11270]
```


### Memory Usage

| Model                | Memory Used (MB) | Number of Vertices |
|----------------------|------------------|--------------------|
| tutorial_example.obj | 18944            | 11484              |
| sponza.obj           | 81760            | 786801             |
| san-miguel.obj       | 2385056          | 29942097           |

```mermaid
xychart
    title "Memory Usage (MB - Log Scale)"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "Memory (MB)"
    bar [18944,81760,2385056]
```

### Summary

Pearson correlation coefficient between number of vertices and load time: 0.999

Pearson correlation coefficient between number of vertices and memory used: 0.999


```mermaid
xychart
    title "Load Time vs Memory Usage"
    x-axis "Load Time (ms)" [201,1179,36575]
    y-axis "Memory Used (MB)"
    line [18944,81760,2385056]
```