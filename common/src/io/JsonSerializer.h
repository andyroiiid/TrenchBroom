// Copyright 2022-2025 Andrew Huang.
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <QJsonArray>
#include <QJsonObject>

#include "io/NodeSerializer.h"

namespace tb::io
{

class JsonSerializer final : public NodeSerializer
{
public:
  explicit JsonSerializer(std::ofstream& jsonStream);

private:
  void doBeginFile(
    const std::vector<const mdl::Node*>& nodes, kdl::task_manager& taskManager) override;
  void doEndFile() override;

  void doBeginEntity(const mdl::Node* node) override;
  void doEndEntity(const mdl::Node* node) override;
  void doEntityProperty(const mdl::EntityProperty& property) override;

  void doBrush(const mdl::BrushNode* brush) override;
  void doBrushFace(const mdl::BrushFace& face) override;

  void doPatch(const mdl::PatchNode* patchNode) override;

  std::ofstream& m_jsonStream;

  QJsonArray m_entitiesJson;
  QJsonObject m_entityJson;
  QJsonArray m_brushesJson;
};

} // namespace tb::io
