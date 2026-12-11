#include <datamodel/instances/BasePart.h>
#include <core/Reflection.h>

#include <string>

namespace Engine {
	REGISTER_INSTANCE(BasePart, Instance);
	BasePart::BasePart(std::string className) : Creatable(className),
		m_scale(1, 1, 1),
		m_position(0, 0, 0),
		m_rotation(0, 0, 0),
		m_color(0.639f, 0.635f, 0.647f)
	{

	}

	DirectX::XMMATRIX BasePart::getCFrame() const
	{
		DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(
			m_rotation.x, m_rotation.y, m_rotation.z);

		DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(
			m_position.x, m_position.y, m_position.z);

		return rotation * translation;
	}

	DirectX::XMMATRIX BasePart::getWorldMatrix() const
	{
		DirectX::XMMATRIX scale = DirectX::XMMatrixScaling(
			m_scale.x, m_scale.y, m_scale.z);

		return scale * getCFrame();
	}

	void BasePart::setScale(Vector3 scale) {
		trySetProperty("Scale", scale, m_scale);
	}

	void BasePart::setPosition(Vector3 position) {
		trySetProperty("Position", position, m_position);
	}

	void BasePart::setRotation(Vector3 rotation) {
		trySetProperty("Rotation", rotation, m_rotation);
	}

	void BasePart::setColor(const Color3 color) {
		trySetProperty("Color", color, m_color);
	}

	void BasePart::setStatic(const bool makeStatic) {
		trySetProperty("Static", makeStatic, m_static);
	}

	void BasePart::setShadows(const bool shadows) {
		trySetProperty("Shadows", shadows, m_shadows);
	}

	void BasePart::setOpacity(const float opacity) {
		trySetProperty("Opacity", opacity, m_opacity);
	}

	void BasePart::setCollidable(const bool collidable) {
		trySetProperty("Collidable", collidable, m_collidable);
	}

	void BasePart::properties(Engine::ClassDescriptor* desc) {
		desc->addProperty(new TypedProperty<BasePart, Color3>(
			"Color",
			"Appearance",
			&BasePart::getColor,
			&BasePart::setColor
		));

		desc->addProperty(new TypedProperty<BasePart, bool>(
			"Shadows",
			"Appearance",
			&BasePart::hasShadows,
			&BasePart::setShadows
		));

		desc->addProperty(new TypedProperty<BasePart, float>(
			"Opacity",
			"Appearance",
			&BasePart::getOpacity,
			&BasePart::setOpacity
		));

		desc->addProperty(new TypedProperty<BasePart, bool>(
			"Static",
			"Part",
			&BasePart::isStatic,
			&BasePart::setStatic
		));

		desc->addProperty(new TypedProperty<BasePart, bool>(
			"Collidable",
			"Part",
			&BasePart::isCollidable,
			&BasePart::setCollidable
		));

		desc->addProperty(new TypedProperty<BasePart, Vector3>(
			"Position",
			"Transform",
			&BasePart::getPosition,
			&BasePart::setPosition
		));

		desc->addProperty(new TypedProperty<BasePart, Vector3>(
			"Rotation",
			"Transform",
			&BasePart::getRotation,
			&BasePart::setRotation
		));

		desc->addProperty(new TypedProperty<BasePart, Vector3>(
			"Scale",
			"Transform",
			&BasePart::getScale,
			&BasePart::setScale
		));
	}
}