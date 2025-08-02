// Copyright 2022-2025 Andrew Huang.
// SPDX-License-Identifier: GPL-3.0

#include "JsonSerializer.h"

#include <QJsonDocument>

#include "Ensure.h"
#include "mdl/BrushFace.h"
#include "mdl/BrushNode.h"
#include "mdl/EntityProperties.h"
#include "mdl/Material.h"

#include <fstream>

namespace
{

QJsonObject toJson(const vm::vec3d& v)
{
  QJsonObject json;
  json["x"] = v.x();
  json["y"] = v.y();
  json["z"] = v.z();
  return json;
}

QJsonObject toJson(const vm::vec2f& v)
{
  QJsonObject json;
  json["x"] = v.x();
  json["y"] = v.y();
  return json;
}

} // namespace

namespace tb::io
{

JsonSerializer::JsonSerializer(std::ofstream& jsonStream)
  : m_jsonStream(jsonStream)
{
}

void JsonSerializer::doBeginFile(
  [[maybe_unused]] const std::vector<const mdl::Node*>& nodes,
  [[maybe_unused]] kdl::task_manager& taskManager)
{
  ensure(m_entitiesJson.empty(), "Unfinished file!");
}

void JsonSerializer::doEndFile()
{
  const QByteArray json = QJsonDocument(m_entitiesJson).toJson(QJsonDocument::Indented);
  m_jsonStream << json.toStdString();
  m_entitiesJson = {};
}

void JsonSerializer::doBeginEntity([[maybe_unused]] const mdl::Node* node)
{
  ensure(m_entityJson.empty() && m_brushesJson.empty(), "Unfinished entity!");
}

void JsonSerializer::doEndEntity([[maybe_unused]] const mdl::Node* node)
{
  if (!m_brushesJson.empty())
  {
    m_entityJson["brushes"] = m_brushesJson;
    m_brushesJson = {};
  }
  m_entitiesJson.push_back(m_entityJson);
  m_entityJson = {};
}

void JsonSerializer::doEntityProperty(const mdl::EntityProperty& property)
{
  const QString key = QString::fromStdString(property.key());
  const QString value = QString::fromStdString(property.value());
  m_entityJson[key] = value;
}

void JsonSerializer::doBrush(const mdl::BrushNode* brush)
{
  QJsonObject brushJson;

  {
    QJsonArray verticesJson;
    for (const auto& position : brush->brush().vertexPositions())
    {
      verticesJson.push_back(toJson(position));
    }
    brushJson["vertices"] = verticesJson;
  }

  QJsonArray facesJson;
  for (const auto& face : brush->brush().faces())
  {
    QJsonObject faceJson;
    if (const mdl::Material* material = face.material())
    {
      faceJson["material"] = QString::fromStdString(material->name());
    }
    faceJson["normal"] = toJson(face.normal());
    QJsonArray verticesJson;
    for (const auto& position : face.vertexPositions())
    {
      QJsonObject vertexJson;
      vertexJson["pos"] = toJson(position);
      vertexJson["uv"] = toJson(face.uvCoords(position));
      verticesJson.push_back(vertexJson);
    }
    faceJson["vertices"] = verticesJson;
    facesJson.push_back(faceJson);
  }
  brushJson["faces"] = facesJson;

  m_brushesJson.push_back(brushJson);
}

void JsonSerializer::doBrushFace([[maybe_unused]] const mdl::BrushFace& face)
{
  // Ignored
}

void JsonSerializer::doPatch([[maybe_unused]] const mdl::PatchNode* patchNode)
{
  // Ignored
}

} // namespace tb::io
