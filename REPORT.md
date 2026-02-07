# Report

## Introduction

This report provides a continuous documentation of the development process for the **assimp** proof of concept (POC) project. It includes details about the project's objectives, implementation steps,
challenges faced, and solutions devised.
It will be updated each time we work on the project to ensure that all changes and progress are well documented.

*Example of a day entry:*

```markdown
## Day x: Dummy summary

- Time Spent: 2 hours

### First thing done

- ...
- ...

### And else...
```

## Day 1: Project Initialization

- Time Spent: 2 hours

### Project Setup

We first add the **assimp** library to our project using cmake. It fetches the library from the system if available; otherwise, it downloads and builds it from source.

Then we add our base from the tinyobjloader POC to have a starting point for loading and rendering 3D models.

### First good point for assimp

We saw while compiling the project that the **assimp** library provides so many file formats that we can use directly without worrying about compatibility issues:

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

-> Compared to tinyobjloader, which only supports the OBJ format, this is a significant advantage.

### Model Loading Implementation

Then we had to implement the `loadModel()` method in the `App` class from the `VulkanBase` repository.

So we load all the usecases of tinyobjloader and adapt them to **assimp**. And it works pretty well!

## Summary

We saw that, that time, it was pretty easier than before. Mainly because we did not have to make changes to the VulkanBase repository.

We also discovered that **assimp** supports a wide range of 3D file formats, making it a versatile choice for our project compared to tinyobjloader, which only supports the OBJ format. This versatility will allow us to work with various 3D models without worrying about compatibility issues.

You will find in the `docs/samples/` folder the debug log files generated for each usecase,
containing the loading times and memory usage measurements for each model.

You will also find in the `docs/RESULT.md` file a summary of the performance measurements for each usecase, and also the features supported by assimp that we identified during our testing.

## Next Steps

We must now try performances measurements on different file formats in order to compare them and see how **assimp** handles them (maybe between 2 similar models in different formats).

