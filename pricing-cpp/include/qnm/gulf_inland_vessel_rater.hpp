// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland vessel inputs as supplied by the quoting front ends.
struct GulfInlandVesselInput {
    std::string vessel_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string updated_ts{};
    double sum_insured{};
    std::string expiry_date{};
    std::string port_of_loading{};
};

/// GulfInlandVesselRater validates gulf inland vessel before it reaches the ledger.
class GulfInlandVesselRater {
public:
    explicit GulfInlandVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandVesselInput& in) const;
    double rateLevyByClass(const GulfInlandVesselInput& in) const;
    double rateLoadingByRoute(const GulfInlandVesselInput& in) const;
    double rateDiscountForPeril(const GulfInlandVesselInput& in) const;
    double rateLevyForPeril(const GulfInlandVesselInput& in) const;
    double rateReserveByClass(const GulfInlandVesselInput& in) const;
    double rateBrokerageByClass(const GulfInlandVesselInput& in) const;
    double rateBrokerageForPeril(const GulfInlandVesselInput& in) const;
    double rateExcessForTerm(const GulfInlandVesselInput& in) const;
    std::vector<std::string> validate(const GulfInlandVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
