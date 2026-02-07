/*
** ETIB PROJECT, 2026
** assimp-poc
** File description:
** App
*/

#include "App.hpp"

size_t getMemoryUsageKB()
{
	rusage usage {};
	getrusage(RUSAGE_SELF, &usage);
	return usage.ru_maxrss;	   // en KB
}

uint32_t computeNumberOfVertices(aiNode *node, const aiScene *scene)
{
    uint32_t count = 0;

    for(unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        count += mesh->mNumVertices;
    }
    for(unsigned int i = 0; i < node->mNumChildren; i++) {
        count += computeNumberOfVertices(node->mChildren[i], scene);
    }

    return count;
}

void App::processMesh(aiMesh *mesh, const aiScene *scene, std::unordered_map<Vertex, uint32_t> &uniqueVertices)
{
    App::Vertex vertex{};

    for(unsigned int i = 0; i < mesh->mNumVertices; i++) {
        vertex.pos = {
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z
        };

        if(mesh->mTextureCoords[0]) {
            vertex.texCoord = {
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            };
        } else {
            vertex.texCoord = {0.0f, 0.0f};
        }

        vertex.color = {1.0f, 1.0f, 1.0f};

        if (uniqueVertices.count(vertex) == 0) {
            uniqueVertices[vertex] = static_cast<uint32_t>(_vertices.size());
            _vertices.push_back(vertex);
        }

        _indices.push_back(uniqueVertices[vertex]);
    }
}

void App::processNode(aiNode *node, const aiScene *scene, std::unordered_map<Vertex, uint32_t> &uniqueVertices)
{
    for(unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        processMesh(mesh, scene, uniqueVertices);
    }
    for(unsigned int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene, uniqueVertices);
    }
}

App::App(const std::string &usecaseName)
{
	std::string appName = "Assimp - PoC - " + usecaseName;
	Version version(1, 0, 0);
	std::string engineName = "No Engine";
	Version engineVersion(1, 0, 0);

	_appName	= appName;
	_appVersion = new Version(version._major, version._minor, version._patch);
	_engineName = engineName;
	_engineVersion = new Version(engineVersion._major, engineVersion._minor,
								 engineVersion._patch);

	_textureFolderPath = "textures/";

	auto modelsFolderContent = std::filesystem::directory_iterator("models/");
	std::cout << "Loading model from path: " << _modelPath << std::endl;
	_modelPath = "models/" + modelsFolderContent->path().filename().string();
}

App::~App()
{
	std::string cwd			= std::filesystem::current_path();
	std::string usecaseName = cwd.substr(cwd.find_last_of("/\\") + 1);
	std::ofstream debugFile(usecaseName + ".txt", std::ios::out);

	if (debugFile.is_open()) {
		debugFile << _debugMessage;
		debugFile.close();
	}

	std::cout << "Debug log saved to '" << usecaseName << ".txt'" << std::endl;
}

void App::loadModel()
{
	std::unordered_map<Vertex, uint32_t> uniqueVertices {};
	uint32_t meshVertexCount = 0;
	auto start				 = std::chrono::system_clock::now();

	auto memBefore = getMemoryUsageKB();
	Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(
		_modelPath, aiProcess_Triangulate | aiProcess_FlipUVs);

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE
		|| !scene->mRootNode) {
		debug("Error loading model: " + std::string(importer.GetErrorString()),
			  true);
		return;
	}
	auto memAfter = getMemoryUsageKB();
	auto end	  = std::chrono::system_clock::now();

	std::string memInKB = std::to_string(memAfter - memBefore) + " KB";
	std::string memInMB =
    std::to_string((memAfter - memBefore) / 1024.0) + " MB";
	auto duration =
    std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
    .count();

	debug("Memory used to load model: " + memInKB + " (" + memInMB + ")", true);
	debug("Loaded model '" + _modelPath + "' in " + std::to_string(duration)
			  + " ms.",
		  true);

	start	  = std::chrono::system_clock::now();
	memBefore = getMemoryUsageKB();

    this->processNode(scene->mRootNode, scene, uniqueVertices);
	memAfter = getMemoryUsageKB();
	end		 = std::chrono::system_clock::now();

	duration =
		std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
			.count();

	memInKB = std::to_string(memAfter - memBefore) + " KB";
	memInMB = std::to_string((memAfter - memBefore) / 1024.0) + " MB";

	debug("Processed model data memory usage: " + memInKB + " (" + memInMB
			  + ")",
		  true);
	debug("Processed model data in " + std::to_string(duration) + " ms.", true);

    meshVertexCount = computeNumberOfVertices(scene->mRootNode, scene);
	debug("Total mesh vertex count: " + std::to_string(meshVertexCount), true);
}

void App::debug(const std::string &message, bool enableRuntimeLog)
{
	if (enableRuntimeLog) {
		auto now  = std::chrono::system_clock::now();
		auto time = std::chrono::system_clock::to_time_t(now);

		std::cout << "[DEBUG] " << std::ctime(&time) << message << std::endl;
	}

	if (_debugMessage.empty()) {
		_debugMessage = message;
	} else {
		_debugMessage += "\n" + message;
	}
}
