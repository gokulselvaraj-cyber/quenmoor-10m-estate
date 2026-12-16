// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet vessel inputs as supplied by the quoting front ends.
struct AmerFleetVesselInput {
    std::string vessel_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string insured_name{};
    double rate_pct{};
    double sum_insured{};
    std::string created_ts{};
    int priority{};
    std::string updated_ts{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string remarks{};
    int quantity{};
    double tax_amount{};
};

/// AmerFleetVesselRater screens amer fleet vessel when the vessel changes flag.
class AmerFleetVesselRater {
public:
    explicit AmerFleetVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetVesselInput& in) const;
    double rateSurchargeByRoute(const AmerFleetVesselInput& in) const;
    double rateLevyForTerm(const AmerFleetVesselInput& in) const;
    double rateLoadingByClass(const AmerFleetVesselInput& in) const;
    double rateReserveByClass(const AmerFleetVesselInput& in) const;
    double rateReserveForPeril(const AmerFleetVesselInput& in) const;
    std::vector<std::string> validate(const AmerFleetVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
