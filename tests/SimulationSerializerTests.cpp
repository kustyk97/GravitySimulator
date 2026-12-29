#include "SimulationSerializer.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QTemporaryFile>

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
void require(bool condition, const std::string& message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

QJsonObject validPointJson()
{
    QJsonObject position;
    position["x"] = 1.25;
    position["y"] = -8.0;
    QJsonObject velocity;
    velocity["x"] = -0.75;
    velocity["y"] = 2.5;

    QJsonObject point;
    point["name"] = "Alpha";
    point["mass"] = 12.5;
    point["position"] = position;
    point["velocity"] = velocity;
    return point;
}

void requireSamePoint(const MassPoint& actual, const MassPoint& expected)
{
    require(actual.name == expected.name, "Mass-point name should be preserved.");
    require(actual.mass == expected.mass, "Mass-point mass should be preserved.");
    require(actual.position.x == expected.position.x &&
                actual.position.y == expected.position.y,
            "Mass-point position should be preserved.");
    require(actual.velocity.x == expected.velocity.x &&
                actual.velocity.y == expected.velocity.y,
            "Mass-point velocity should be preserved.");
}

void testMassPointJsonRoundTrip()
{
    const MassPoint original{12.5, {1.25, -8.0}, {-0.75, 2.5}, "Alpha"};
    QJsonObject object;
    QString error;
    require(SimulationSerializer::massPointToJson(original, object, &error),
            "A valid mass point should serialize.");

    require(object["name"].toString() == original.name &&
                object["mass"].toDouble() == original.mass &&
                object["position"].toObject()["x"].toDouble() ==
                    original.position.x &&
                object["position"].toObject()["y"].toDouble() ==
                    original.position.y &&
                object["velocity"].toObject()["x"].toDouble() ==
                    original.velocity.x &&
                object["velocity"].toObject()["y"].toDouble() ==
                    original.velocity.y,
            "JSON should contain every MassPoint field.");

    MassPoint restored{};
    require(SimulationSerializer::massPointFromJson(object, restored, &error),
            "A valid MassPoint JSON object should deserialize.");
    requireSamePoint(restored, original);
}

void testPointArrayFileRoundTrip()
{
    const std::vector<MassPoint> original{
        {2.0, {3.0, 4.0}, {5.0, 6.0}, "First"},
        {7.5, {-1.0, -2.0}, {0.25, -0.5}, "Second"},
    };

    QJsonObject object;
    QString error;
    require(SimulationSerializer::pointsToJson(original, object, &error),
            "A valid array of mass points should serialize.");
    require(object["points"].isArray() &&
                object["points"].toArray().size() == 2,
            "JSON should contain the complete points array.");

    QTemporaryFile file;
    require(file.open(), "A temporary JSON file should be creatable.");
    const QString fileName = file.fileName();
    file.close();

    require(SimulationSerializer::saveToJsonFile(original, fileName, &error),
            "Saving a valid points file should succeed.");
    std::vector<MassPoint> restored;
    require(SimulationSerializer::loadFromJsonFile(fileName, restored, &error),
            "Loading a valid points file should succeed.");
    require(restored.size() == original.size(),
            "The point count should survive a file round trip.");
    for (std::size_t index = 0; index < original.size(); ++index)
    {
        requireSamePoint(restored[index], original[index]);
    }
}

void testInvalidPointValuesAndMalformedObjects()
{
    QString error;
    MassPoint point{9.0, {9.0, 9.0}, {9.0, 9.0}, "Unchanged"};

    QJsonObject invalidMass = validPointJson();
    invalidMass["mass"] = 0.0;
    require(!SimulationSerializer::massPointFromJson(invalidMass, point, &error),
            "A non-positive mass should be rejected.");
    require(point.name == "Unchanged" && point.mass == 9.0,
            "Failed deserialization should not modify its output.");

    QJsonObject missingCoordinate = validPointJson();
    QJsonObject position = missingCoordinate["position"].toObject();
    position.remove("y");
    missingCoordinate["position"] = position;
    require(!SimulationSerializer::massPointFromJson(
                missingCoordinate, point, &error),
            "A missing position coordinate should be rejected.");

    QJsonObject invalidVelocity = validPointJson();
    QJsonObject velocity = invalidVelocity["velocity"].toObject();
    velocity["x"] = QJsonValue(QJsonValue::Null);
    invalidVelocity["velocity"] = velocity;
    require(!SimulationSerializer::massPointFromJson(
                invalidVelocity, point, &error),
            "A non-numeric velocity component should be rejected.");

    QJsonObject invalidName = validPointJson();
    invalidName["name"] = 42;
    require(!SimulationSerializer::massPointFromJson(invalidName, point, &error),
            "A non-string name should be rejected.");

    const MassPoint invalidPoint{0.0, {0.0, 0.0}, {0.0, 0.0}, "Invalid"};
    QJsonObject unchangedObject;
    unchangedObject["sentinel"] = true;
    require(!SimulationSerializer::massPointToJson(
                invalidPoint, unchangedObject, &error),
            "An invalid in-memory point should not serialize.");
    require(unchangedObject.contains("sentinel"),
            "Failed serialization should not modify its output.");
}

void testInvalidCollectionsAndMalformedFile()
{
    QString error;
    std::vector<MassPoint> points{
        {1.0, {1.0, 2.0}, {3.0, 4.0}, "Existing"},
    };

    QJsonObject missingArray;
    require(!SimulationSerializer::pointsFromJson(
                missingArray, points, &error),
            "A missing points array should be rejected.");
    require(points.size() == 1 && points.front().name == "Existing",
            "Failed collection deserialization should preserve its output.");

    QJsonObject nonObjectPoint;
    QJsonArray array;
    array.append(7);
    nonObjectPoint["points"] = array;
    require(!SimulationSerializer::pointsFromJson(
                nonObjectPoint, points, &error),
            "A non-object points array entry should be rejected.");

    QTemporaryFile file;
    require(file.open(), "A temporary malformed JSON file should be creatable.");
    require(file.write("{\"points\":") > 0,
            "Malformed JSON should be written to the test file.");
    file.close();
    require(!SimulationSerializer::loadFromJsonFile(
                file.fileName(), points, &error),
            "Malformed JSON should be rejected.");
    require(points.size() == 1 && points.front().name == "Existing",
            "A failed file load should preserve the existing collection.");
}
}

int main()
{
    try
    {
        testMassPointJsonRoundTrip();
        testPointArrayFileRoundTrip();
        testInvalidPointValuesAndMalformedObjects();
        testInvalidCollectionsAndMalformedFile();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Serializer test failed: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All serializer tests passed.\n";
    return 0;
}
