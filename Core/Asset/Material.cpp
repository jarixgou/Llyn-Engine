#include "Material.h"

#include <fstream>
#include <JSON/simdjson.h>
#include <JSON/json.hpp>

#include "AssetVisitor.h"
#include "RessourceManager.h"
#include "Texture.h"
#include "../Utils/Utils.h"
#include "AssetVisitor.h"

Material::~Material()
{
}

bool Material::Load(const std::string& _fileName)
{
	if (!Utils::CheckFileExtension(_fileName, "mat"))
	{
		LOGGER_ERROR("Not the right extensions to load mat");
		return false;
	}

	simdjson::padded_string json;
	if (simdjson::padded_string::load(_fileName).get(json))
	{
		LOGGER_ERROR("Failed to load json file");
		return false; // Failed to load json file
	}

	simdjson::ondemand::parser parser;
	simdjson::ondemand::document data;

	if (parser.iterate(json).get(data))
	{
		LOGGER_ERROR("Failed to parse json");
		return false; // Failed to parse json
	}

	simdjson::ondemand::object root = data.get_object();
	for (auto field : root)
	{
		std::string_view key = field.unescaped_key();

		if (key == "Mode" && field.value().is_integer())
		{
			m_mode = static_cast<MaterialMode>(field.value().get_int32().value());
		} 
		else if (key == "BaseMap")
		{
			simdjson::ondemand::object baseMap = field.value().get_object();
			for (auto baseField : baseMap)
			{
				std::string_view baseKey = baseField.unescaped_key();
				if (baseKey == "Texture" && baseField.value().is_string())
				{
					std::string_view texturePath = baseField.value().get_string();
					m_baseTexture = RessourceManager::Get().GetRessource<Texture>(std::string(texturePath));
				}
				else if (baseKey == "Color")
				{
					float color[3] = { 0.0f };
					int i = 0;
					for (auto value : baseField.value().get_array())
					{
						if (value.is_scalar())
						{
							if (i < 3)
							{
								color[i] = static_cast<float>(value.get_double());

								i += 1;
							}
						}
					}

					m_baseColor = { color[0], color[1], color[2] };
				}
			}
		}
		else if (key == "SpecularMap")
		{
			simdjson::ondemand::object specularMap = field.value().get_object();
			for (auto specularField : specularMap)
			{
				std::string_view specularKey = specularField.unescaped_key();
				if (specularKey == "Texture" && specularField.value().is_string())
				{
					std::string_view texturePath = specularField.value().get_string();
					m_specularTexture = RessourceManager::Get().GetRessource<Texture>(std::string(texturePath));
				}
				else if (specularKey == "Color")
				{
					float color[3] = { 0.0f };
					int i = 0;
					for (auto value : specularField.value().get_array())
					{
						if (value.is_scalar())
						{
							if (i < 3)
							{
								color[i] = static_cast<float>(value.get_double());

								i += 1;
							}
						}
					}

					m_specularColor = { color[0], color[1], color[2] };
				}
				else if (specularKey == "Smoothness" && specularField.value().is_scalar())
				{
					m_smoothness = static_cast<float>(specularField.value().get_double());
				}
			}
		}
		else if (key == "NormalMap" && field.value().is_string())
		{
			std::string_view texturePath = field.value().get_string();
			m_normalTexture = RessourceManager::Get().GetRessource<Texture>(std::string(texturePath));
		}
		else if (key == "MetallicMap" && field.value().is_string())
		{
			std::string_view texturePath = field.value().get_string();
			m_metallicTexture = RessourceManager::Get().GetRessource<Texture>(std::string(texturePath));
		}
		else if (key == "EmissiveMap")
		{
			simdjson::ondemand::object emissiveMap = field.value().get_object();
			for (auto emissiveField : emissiveMap)
			{
				std::string_view emissiveKey = emissiveField.unescaped_key();
				if (emissiveKey == "Texture" && emissiveField.value().is_string())
				{
					std::string_view texturePath = emissiveField.value().get_string();
					m_emissiveTexture = RessourceManager::Get().GetRessource<Texture>(std::string(texturePath));
				}
				else if (emissiveKey == "Color")
				{
					float color[3] = {0.0f};
					int i = 0;
					for (auto value : emissiveField.value().get_array())
					{
						if (value.is_scalar())
						{
							if (i < 3)
							{
								color[i] = static_cast<float>(value.get_double());

								i += 1;
							}
						}
					}

					m_emissiveColor = { color[0], color[1], color[2] };
				}
			}
		}
		else if (key == "AOMap" && field.value().is_string())
		{
			std::string_view texturePath = field.value().get_string();
			m_aoTexture = RessourceManager::Get().GetRessource<Texture>(std::string(texturePath));
		}
	}

	return true;
}

void Material::Unload()
{
	RessourceManager::Get().Unload<Texture>(m_baseTexture->m_id);
	m_baseTexture = nullptr;

	RessourceManager::Get().Unload<Texture>(m_specularTexture->m_id);
	m_specularTexture = nullptr;

	RessourceManager::Get().Unload<Texture>(m_normalTexture->m_id);
	m_normalTexture = nullptr;
}

bool Material::Add(const std::string& _filePath, IRessource* _ressource)
{
	if (_ressource == nullptr)
	{
		return false;
	}

	Material* material = static_cast<Material*>(_ressource);

	m_mode = material->GetMode();
	m_baseTexture = material->GetBase();
	m_baseColor = material->GetBaseColor();

	m_specularTexture = material->GetSpecular();
	m_specularColor = material->GetSpecularColor();

	m_metallicTexture = material->GetMetallic();
	m_normalTexture = material->GetNormal();

	m_emissiveTexture = material->GetEmissive();
	m_emissiveColor = material->GetEmissiveColor();

	m_aoTexture = material->GetAO();

	m_smoothness = material->GetSmoothness();

	// Create material file 
	nlohmann::json json;

	json["Mode"] = static_cast<int>(m_mode);
	json["BaseMap"]["Texture"] = RessourceManager::Get().GetFilePath(m_baseTexture);
	json["BaseMap"]["Color"] = { m_baseColor.x, m_baseColor.y, m_baseColor.z };

	json["SpecularMap"]["Texture"] = RessourceManager::Get().GetFilePath(m_specularTexture);
	json["SpecularMap"]["Color"] = { m_specularColor.x, m_specularColor.y, m_specularColor.z };
	json["SpecularMap"]["Smoothness"] = m_smoothness;

	json["MetallicMap"] = RessourceManager::Get().GetFilePath(m_metallicTexture);

	json["NormalMap"] = RessourceManager::Get().GetFilePath(m_normalTexture);

	json["EmissiveMap"]["Texture"] = RessourceManager::Get().GetFilePath(m_emissiveTexture);
	json["EmissiveMap"]["Color"] = { m_emissiveColor.x, m_emissiveColor.y, m_emissiveColor.z };

	json["AOMap"] = RessourceManager::Get().GetFilePath(m_aoTexture);

	std::ofstream file(_filePath);
	file << json.dump(4);
	file.close();

	return true;
}

void Material::SetBase(const std::string& _texturePath)
{
	m_baseTexture = RessourceManager::Get().GetRessource<Texture>(_texturePath);
}

void Material::SetBase(Texture* _texture)
{
	m_baseTexture = _texture;
}

Texture* Material::GetBase() const
{
	return m_baseTexture;
}

void Material::SetBaseColor(const Vec3f& _color)
{
	m_baseColor = _color;
}

Vec3f Material::GetBaseColor() const
{
	return m_baseColor;
}

void Material::SetSpecular(const std::string& _texturePath)
{
	m_specularTexture = RessourceManager::Get().GetRessource<Texture>(_texturePath);
}

void Material::SetSpecular(Texture* _texture)
{
	m_specularTexture = _texture;
}

Texture* Material::GetSpecular()
{
	return m_specularTexture;
}

void Material::SetSpecularColor(const Vec3f& _color)
{
	m_specularColor = _color;
}

Vec3f Material::GetSpecularColor()
{
	return m_specularColor;
}

void Material::SetMetallic(const std::string& _texturePath)
{
	m_metallicTexture = RessourceManager::Get().GetRessource<Texture>(_texturePath);
}

void Material::SetMetallic(Texture* _texture)
{
	m_metallicTexture = _texture;
}

Texture* Material::GetMetallic()
{
	return m_metallicTexture;
}

void Material::SetNormal(const std::string& _texturePath)
{
	m_normalTexture = RessourceManager::Get().GetRessource<Texture>(_texturePath);
}

void Material::SetNormal(Texture* _texture)
{
	m_normalTexture = _texture;
}

Texture* Material::GetNormal()
{
	return m_normalTexture;
}

void Material::SetEmissive(const std::string& _texturePath)
{
	m_emissiveTexture = RessourceManager::Get().GetRessource<Texture>(_texturePath);
}

void Material::SetEmissive(Texture* _texture)
{
	m_emissiveTexture = _texture;
}

Texture* Material::GetEmissive()
{
	return m_emissiveTexture;
}

void Material::SetEmissiveColor(const Vec3f& _color)
{
	m_emissiveColor = _color;
}

const Vec3f& Material::GetEmissiveColor()
{
	return m_emissiveColor;
}

void Material::SetAO(const std::string& _texturePath)
{
	m_aoTexture = RessourceManager::Get().GetRessource<Texture>(_texturePath);
}

void Material::SetAO(Texture* _texture)
{
	m_aoTexture = _texture;
}

Texture* Material::GetAO()
{
	return m_aoTexture;
}

void Material::SetMode(const MaterialMode& _mode)
{
	m_mode = _mode;
}

const MaterialMode& Material::GetMode() const
{
	return m_mode;
}

void Material::SetSmoothness(float _smoothness)
{
	m_smoothness = _smoothness;
}

float Material::GetSmoothness() const
{
	return m_smoothness;
}

void Material::Accept(AssetVisitor* _visitor)
{
	_visitor->visit(this);
}
