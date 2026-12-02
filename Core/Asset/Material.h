#ifndef MATERIAL__H
#define MATERIAL__H

#include <cstdint>
#include <memory>

#include "BaseAssetVisitor.h"
#include "Ressource.h"
#include "MaterialMode.h"
#include "../../Math/Vector/Vec3.h"
#include "../LlynCore.h"


class Material : public IRessource, public BaseAssetVisitor
{
private:
	MaterialMode m_mode = MaterialMode::SPECULAR;

	Texture* m_baseTexture = nullptr;
	Texture* m_specularTexture = nullptr;
	Texture* m_metallicTexture = nullptr;
	Texture* m_normalTexture = nullptr;
	Texture* m_emissiveTexture = nullptr;
	Texture* m_aoTexture = nullptr;

	Vec3f m_baseColor = { 1.0f, 1.0f, 1.0f };
	Vec3f m_specularColor = { 1.0f, 1.0f, 1.0f };
	Vec3f m_emissiveColor = { 1.0f, 1.0f, 1.0f };

	float m_smoothness = 0.5f;
	
	//bool m_alphaClipping = false;
public:
	Material() = default;
	~Material() override;

	Material(const Material&) = default;
	Material& operator=(const Material&) = default;
	Material(Material&&) = default;
	Material& operator=(Material&&) = default;

	bool Load(const std::string& _fileName) override;
	void Unload() override;

	bool Add(const std::string& _filePath, IRessource* _ressource) override;

	void SetBase(const std::string& _texturePath);
	void SetBase(Texture* _texture);
	Texture* GetBase() const;

	void SetBaseColor(const Vec3f& _color);
	Vec3f GetBaseColor() const;

	void SetSpecular(const std::string& _texturePath);
	void SetSpecular(Texture* _texture);
	Texture* GetSpecular();
	void SetSpecularColor(const Vec3f& _color);
	Vec3f GetSpecularColor();

	void SetMetallic(const std::string& _texturePath);
	void SetMetallic(Texture* _texture);
	Texture* GetMetallic();

	void SetNormal(const std::string& _texturePath);
	void SetNormal(Texture* _texture);
	Texture* GetNormal();

	void SetEmissive(const std::string& _texturePath);
	void SetEmissive(Texture* _texture);
	Texture* GetEmissive();
	void SetEmissiveColor(const Vec3f& _color);
	const Vec3f& GetEmissiveColor();

	void SetAO(const std::string& _texturePath);
	void SetAO(Texture* _texture);
	Texture* GetAO();

	void SetMode(const MaterialMode& _mode);
	const MaterialMode& GetMode() const;

	void SetSmoothness(float _smoothness);
	float GetSmoothness() const;

	void Accept(AssetVisitor* _visitor) override;
};

#endif