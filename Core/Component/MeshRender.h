#ifndef MESH_RENDER__H
#define MESH_RENDER__H

#include "Component.h"
#include "../LlynCore.h"

class MeshRender : public IComponent
{
private:
	Material* m_material = nullptr;
	// TODO: Add lighting parameters
public:
	void SetMaterial(const std::string& _name);
	void SetMaterial(Material* _material);
	Material* GetMaterial() const;
};

#endif