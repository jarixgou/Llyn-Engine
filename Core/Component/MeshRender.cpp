#include "MeshRender.h"

#include "../Asset/Material.h"
#include "../Asset/RessourceManager.h"

void MeshRender::SetMaterial(const std::string& _name)
{
	m_material = RessourceManager::Get().GetRessource<Material>(_name);
}

void MeshRender::SetMaterial(Material* _material)
{
	m_material = _material;
}

Material* MeshRender::GetMaterial() const
{
	return m_material;
}
