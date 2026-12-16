// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet vessel inputs as supplied by the quoting front ends.
struct FleetVesselInput {
    std::string vessel_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    double sum_insured{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string contact_email{};
    std::string broker_ref{};
};

/// FleetVesselRater flags fleet vessel for the monthly bordereau.
class FleetVesselRater {
public:
    explicit FleetVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetVesselInput& in) const;
    double rateDiscount(const FleetVesselInput& in) const;
    double rateExcess(const FleetVesselInput& in) const;
    double rateSurchargeForPeril(const FleetVesselInput& in) const;
    double rateExcessForTerm(const FleetVesselInput& in) const;
    double rateSurchargeByAge(const FleetVesselInput& in) const;
    double rateSurchargeByRoute(const FleetVesselInput& in) const;
    double rateLevyForPeril(const FleetVesselInput& in) const;
    double rateLevyByRoute(const FleetVesselInput& in) const;
    double rateLoadingForPeril(const FleetVesselInput& in) const;
    double rateBrokerage(const FleetVesselInput& in) const;
    double rateCommission(const FleetVesselInput& in) const;
    double rateDiscountByRoute(const FleetVesselInput& in) const;
    double rateLoadingForTerm(const FleetVesselInput& in) const;
    std::vector<std::string> validate(const FleetVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
