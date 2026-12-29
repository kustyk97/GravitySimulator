#include "SimulationSerializer.h"

#include <QFile>
#include <QIODevice>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QSaveFile>

#include <cmath>
#include <utility>

namespace
{
void setError(QString* errorMessage, const QString& message)
{
    if (errorMessage != nullptr)
    {
        *errorMessage = message;
    }
}

bool validMassPoint(const MassPoint& point)
{
    return std::isfinite(point.mass) && point.mass > 0.0 &&
           point.position.isFinite() && point.velocity.isFinite();
}

bool readFiniteDouble(const QJsonObject& object, const QString& key,
                      double& value)
{
    if (!object.contains(key) || !object.value(key).isDouble())
    {
        return false;
    }

    const double parsed = object.value(key).toDouble();
    if (!std::isfinite(parsed))
    {
        return false;
    }

    value = parsed;
    return true;
}

bool readVector(const QJsonObject& object, const QString& key, Vector2& vector)
{
    if (!object.contains(key) || !object.value(key).isObject())
    {
        return false;
    }

    const QJsonObject vectorObject = object.value(key).toObject();
    return readFiniteDouble(vectorObject, "x", vector.x) &&
           readFiniteDouble(vectorObject, "y", vector.y);
}
}

bool SimulationSerializer::massPointToJson(const MassPoint& point,
                                           QJsonObject& object,
                                           QString* errorMessage)
{
    if (!validMassPoint(point))
    {
        setError(errorMessage,
                 "Mass point values must have a positive finite mass and finite position and velocity.");
        return false;
    }

    QJsonObject position;
    position["x"] = point.position.x;
    position["y"] = point.position.y;

    QJsonObject velocity;
    velocity["x"] = point.velocity.x;
    velocity["y"] = point.velocity.y;

    QJsonObject parsed;
    parsed["name"] = point.name;
    parsed["mass"] = point.mass;
    parsed["position"] = position;
    parsed["velocity"] = velocity;
    object = std::move(parsed);
    return true;
}

bool SimulationSerializer::massPointFromJson(const QJsonObject& object,
                                             MassPoint& point,
                                             QString* errorMessage)
{
    if (!object.contains("name") || !object.value("name").isString())
    {
        setError(errorMessage, "Mass point JSON requires a string name.");
        return false;
    }

    MassPoint parsed{};
    parsed.name = object.value("name").toString();
    if (!readFiniteDouble(object, "mass", parsed.mass) ||
        !readVector(object, "position", parsed.position) ||
        !readVector(object, "velocity", parsed.velocity))
    {
        setError(errorMessage,
                 "Mass point JSON requires a finite numeric mass, position x/y, and velocity x/y.");
        return false;
    }
    if (!validMassPoint(parsed))
    {
        setError(errorMessage,
                 "Mass point values must have a positive finite mass and finite position and velocity.");
        return false;
    }

    point = std::move(parsed);
    return true;
}

bool SimulationSerializer::pointsToJson(const std::vector<MassPoint>& points,
                                        QJsonObject& object,
                                        QString* errorMessage)
{
    QJsonArray pointsArray;
    for (const MassPoint& point : points)
    {
        QJsonObject pointObject;
        if (!massPointToJson(point, pointObject, errorMessage))
        {
            return false;
        }
        pointsArray.append(pointObject);
    }

    QJsonObject parsed;
    parsed["points"] = pointsArray;
    object = std::move(parsed);
    return true;
}

bool SimulationSerializer::pointsFromJson(const QJsonObject& object,
                                          std::vector<MassPoint>& points,
                                          QString* errorMessage)
{
    if (!object.contains("points") || !object.value("points").isArray())
    {
        setError(errorMessage, "Simulation JSON requires a points array.");
        return false;
    }

    const QJsonArray pointsArray = object.value("points").toArray();
    std::vector<MassPoint> parsedPoints;
    parsedPoints.reserve(static_cast<std::size_t>(pointsArray.size()));
    for (const QJsonValue& value : pointsArray)
    {
        if (!value.isObject())
        {
            setError(errorMessage,
                     "Each simulation point must be a JSON object.");
            return false;
        }

        MassPoint point{};
        if (!massPointFromJson(value.toObject(), point, errorMessage))
        {
            return false;
        }
        parsedPoints.push_back(std::move(point));
    }

    points = std::move(parsedPoints);
    return true;
}

bool SimulationSerializer::saveToJsonFile(
    const std::vector<MassPoint>& points, const QString& filePath,
    QString* errorMessage)
{
    QJsonObject object;
    if (!pointsToJson(points, object, errorMessage))
    {
        return false;
    }

    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly))
    {
        setError(errorMessage,
                 "Could not open the simulation file for writing.");
        return false;
    }

    const QByteArray json =
        QJsonDocument(object).toJson(QJsonDocument::Indented);
    if (file.write(json) != json.size())
    {
        setError(errorMessage,
                 "Could not write the complete simulation JSON.");
        return false;
    }
    if (!file.commit())
    {
        setError(errorMessage,
                 "Could not finalize the simulation file.");
        return false;
    }
    return true;
}

bool SimulationSerializer::loadFromJsonFile(const QString& filePath,
                                            std::vector<MassPoint>& points,
                                            QString* errorMessage)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
    {
        setError(errorMessage,
                 "Could not open the simulation file for reading.");
        return false;
    }

    QJsonParseError parseError{};
    const QJsonDocument document =
        QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError)
    {
        setError(errorMessage,
                 "Malformed JSON: " + parseError.errorString());
        return false;
    }
    if (!document.isObject())
    {
        setError(errorMessage,
                 "Simulation JSON root must be an object.");
        return false;
    }

    return pointsFromJson(document.object(), points, errorMessage);
}
