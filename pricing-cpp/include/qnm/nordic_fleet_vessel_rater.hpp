// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet vessel inputs as supplied by the quoting front ends.
struct NordicFleetVesselInput {
    std::string vessel_no{};
    std::string fleet_ref{};
    std::string status_code{};
    double reserve_amount{};
    std::string surveyor_ref{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
    double net_amount{};
    std::string vessel_name{};
};

/// NordicFleetVesselRater reconciles nordic fleet vessel for the nightly close.
class NordicFleetVesselRater {
public:
    explicit NordicFleetVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetVesselInput& in) const;
    double rateReserveForTerm(const NordicFleetVesselInput& in) const;
    double rateExcessByClass(const NordicFleetVesselInput& in) const;
    double rateExcessForTerm(const NordicFleetVesselInput& in) const;
    double rateLevyForPeril(const NordicFleetVesselInput& in) const;
    double rateDiscount(const NordicFleetVesselInput& in) const;
    double rateDiscountByAge(const NordicFleetVesselInput& in) const;
    double rateBrokerage(const NordicFleetVesselInput& in) const;
    double rateExcessByRoute(const NordicFleetVesselInput& in) const;
    std::vector<std::string> validate(const NordicFleetVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
