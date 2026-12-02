#ifndef MODEL__H
#define MODEL__H

#include <vector>
#include <fastgltf/types.hpp>

#include "BaseAssetVisitor.h"
#include "../LlynCore.h"

#include "Ressource.h"

struct Vertex;

struct Mesh
{
	std::string name = DEFAULT_ENTITY_NAME;

	Transform* transform = nullptr;
	MeshRender* meshRender = nullptr;
	MeshFilter* meshFilter = nullptr;

	std::vector<Mesh> subMeshes;
};

class Model : public IRessource, public BaseAssetVisitor
{
private:
	std::string m_rootDir;
	std::string m_name;

	std::vector<Mesh> m_rootModels;
public:
	bool Load(const std::string& _filePath) override;
	void Unload() override;
	
	bool Add(const std::string& _filePath, IRessource* _ressource) override;

	void SetModel(ECS* _ecs, Entity* _entity);

	void Accept(AssetVisitor* _visitor) override;
private:
	void ParseRootModel(ECS* _ecs, Entity* _entity, const Mesh* _rootModel);
	void ParseNode(Mesh* _rootModel, const fastgltf::Asset& _gltfAsset, size_t _nodeIndex);
	
	void LoadPrimitive(const fastgltf::Asset& _asset, const fastgltf::Primitive& _primitive,
	                   const size_t& _uvIndex, std::vector<Vertex>& _outVertices, std::vector<Index>& _outIndices);
	RessourceID GetMaterial(const fastgltf::Asset& _gltfAsset, const fastgltf::Material& _material, uint32_t _materialIndex);

	Texture* GetTexture(const fastgltf::Asset& _asset, const fastgltf::Optional<fastgltf::TextureInfo>& _textureInfo);
	Texture* GetTexture(const fastgltf::Asset& _asset,
	                    const fastgltf::Optional<fastgltf::NormalTextureInfo>& _textureInfo);
	Texture* GetTexture(const fastgltf::Asset& _asset,
	                    const fastgltf::Optional<fastgltf::OcclusionTextureInfo>& _textureInfo);

	void ComputeTangent(std::vector<Vertex>& _vertices, std::vector<Index> _indices);
};

#endif