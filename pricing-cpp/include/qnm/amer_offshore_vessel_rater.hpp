// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore vessel inputs as supplied by the quoting front ends.
struct AmerOffshoreVesselInput {
    std::string vessel_no{};
    std::string offshore_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string country_code{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string status_code{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string broker_ref{};
};

/// AmerOffshoreVesselRater reports on amer offshore vessel for the claims handler queue.
class AmerOffshoreVesselRater {
public:
    explicit AmerOffshoreVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreVesselInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreVesselInput& in) const;
    double rateDiscountByClass(const AmerOffshoreVesselInput& in) const;
    double rateReserveByAge(const AmerOffshoreVesselInput& in) const;
    double rateLevyForTerm(const AmerOffshoreVesselInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
