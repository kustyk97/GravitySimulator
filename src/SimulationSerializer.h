#pragma once

#include "Simulation.h"

#include <QString>
#include <vector>

class QJsonObject;

class SimulationSerializer
{
public:
    static bool massPointToJson(const MassPoint& point, QJsonObject& object,
                                QString* errorMessage = nullptr);
    static bool massPointFromJson(const QJsonObject& object, MassPoint& point,
                                  QString* errorMessage = nullptr);
    static bool pointsToJson(const std::vector<MassPoint>& points,
                             QJsonObject& object,
                             QString* errorMessage = nullptr);
    static bool pointsFromJson(const QJsonObject& object,
                               std::vector<MassPoint>& points,
                               QString* errorMessage = nullptr);
    static bool saveToJsonFile(const std::vector<MassPoint>& points,
                               const QString& filePath,
                               QString* errorMessage = nullptr);
    static bool loadFromJsonFile(const QString& filePath,
                                 std::vector<MassPoint>& points,
                                 QString* errorMessage = nullptr);
};
