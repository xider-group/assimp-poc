/*
** ETIB PROJECT, 2026
** assimp-poc
** File description:
** App
*/

#pragma once

#include <AApp.hpp>

#include <sys/resource.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class App : public etib::AApp
{
public:
    App(const std::string &usecaseName);
    ~App();

    void loadModel() override;

    void debug(const std::string &message, bool enableRuntimeLog = false);

    void processMesh(aiMesh *mesh, const aiScene *scene, std::unordered_map<Vertex, uint32_t> &uniqueVertices);
    void processNode(aiNode *node, const aiScene *scene, std::unordered_map<Vertex, uint32_t> &uniqueVertices);

    private:
        std::string _debugMessage;
        std::string _modelPath;

};
