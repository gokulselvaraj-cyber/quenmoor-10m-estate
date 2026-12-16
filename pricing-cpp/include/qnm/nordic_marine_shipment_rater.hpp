// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine shipment inputs as supplied by the quoting front ends.
struct NordicMarineShipmentInput {
    std::string shipment_no{};
    std::string marine_ref{};
    int container_count{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string status_code{};
    int priority{};
    double net_amount{};
    double reserve_amount{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string remarks{};
};

/// NordicMarineShipmentRater archives nordic marine shipment for the claims handler queue.
class NordicMarineShipmentRater {
public:
    explicit NordicMarineShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineShipmentInput& in) const;
    double rateReserveForTerm(const NordicMarineShipmentInput& in) const;
    double rateExcessByAge(const NordicMarineShipmentInput& in) const;
    double rateLevy(const NordicMarineShipmentInput& in) const;
    double rateLoadingByRoute(const NordicMarineShipmentInput& in) const;
    double rateReserveForPeril(const NordicMarineShipmentInput& in) const;
    double rateCommissionForPeril(const NordicMarineShipmentInput& in) const;
    double rateLevyByAge(const NordicMarineShipmentInput& in) const;
    double rateCommissionByClass(const NordicMarineShipmentInput& in) const;
    double rateLevyByRoute(const NordicMarineShipmentInput& in) const;
    double rateLoadingByClass(const NordicMarineShipmentInput& in) const;
    double rateCommission(const NordicMarineShipmentInput& in) const;
    double rateBrokerageForPeril(const NordicMarineShipmentInput& in) const;
    std::vector<std::string> validate(const NordicMarineShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
