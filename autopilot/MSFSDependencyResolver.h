#ifndef MSFS_CONTROLLER_MSFSDEPENDENCYRESOLVER_H
#define MSFS_CONTROLLER_MSFSDEPENDENCYRESOLVER_H
#include "DependencyResolver.h"
#include "rw/MSFSAutopilotReader.h"
#include "rw/MSFSAutopilotWriter.h"
#include "../aircrafts/AutopilotWriter737.h"
#include "../aircrafts/VisionJetWriter.h"
#include "../aircrafts/AirbusWriter.h"
#include "../aircrafts/Airbus320Writer.h"
#include "rw/MSFSInputEventsProvider.h"

class MSFSDependencyResolver : public DependencyResolver {
    GameClient* nameConnection = nullptr;
    GameClient* autopilotConnection = nullptr;

public:

    MSFSDependencyResolver() {
        reconnect();
    }

    void reconnect() override {
        // delete nameConnection;
        // delete autopilotConnection;
        nameConnection = new GameClient();
        autopilotConnection = new GameClient();
    }

    AutopilotWriter* resolveAutopilotWriter(
        const std::string& aircraftName,
        std::unordered_map<std::string, unsigned long long> inputEvents,
        AutopilotReader* autopilotReader) override {
        if (aircraftName.contains("737") || aircraftName.contains("747")) {
            return new AutopilotWriter737(autopilotConnection->getConnection(), inputEvents);
        }
        if (aircraftName.contains("Vision Jet")) {
            return new VisionJetWriter(autopilotConnection->getConnection(), inputEvents);
        }

        if (aircraftName.contains("A320")) {
            return new Airbus320Writer(autopilotConnection->getConnection(), inputEvents, autopilotReader);
        }

        if (aircraftName.contains("A320") || aircraftName.contains("A330")) {
            return new AirbusWriter(autopilotConnection->getConnection(), inputEvents, autopilotReader);
        }

        return new MSFSAutopilotWriter(autopilotConnection->getConnection(), inputEvents);
    }

    AutopilotReader* resolveAutopilotReader(const std::string& aircraftName) override {
        return new MSFSAutopilotReader(autopilotConnection->getConnection());
    }


    AircractNameProvider* resolveAircraftNameProvider() override {
        return new MSFSAircraftNameProvider(nameConnection->getConnection());
    }

    InputEventsProvider* resolveInputEventsProvider() override {
        return new MSFSInputEventsProvider(nameConnection->getConnection());
    }
};

#endif //MSFS_CONTROLLER_MSFSDEPENDENCYRESOLVER_H