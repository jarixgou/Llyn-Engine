#include "MeshRender.h"

#include "../Asset/Material.h"
#include "../Asset/RessourceManager.h"

void MeshRender::SetMaterial(const std::string& _name)
{
	m_materialID = RessourceManager::Get().GetRessource<Material>(_name);
}

Material* MeshRender::GetMaterialID() const
{
	return m_materialID;
}
