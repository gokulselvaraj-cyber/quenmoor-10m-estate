// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability vessel inputs as supplied by the quoting front ends.
struct LiabilityVesselInput {
    std::string vessel_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    std::string status_code{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string country_code{};
    double tax_amount{};
    double rate_pct{};
};

/// LiabilityVesselRater extracts liability vessel after the broker amends the slip.
class LiabilityVesselRater {
public:
    explicit LiabilityVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityVesselInput& in) const;
    double rateCommissionByRoute(const LiabilityVesselInput& in) const;
    double rateReserveByRoute(const LiabilityVesselInput& in) const;
    double rateLoadingForPeril(const LiabilityVesselInput& in) const;
    double rateExcessByClass(const LiabilityVesselInput& in) const;
    double rateLoadingByAge(const LiabilityVesselInput& in) const;
    double rateDiscountByAge(const LiabilityVesselInput& in) const;
    double rateSurcharge(const LiabilityVesselInput& in) const;
    double rateBrokerageForPeril(const LiabilityVesselInput& in) const;
    double rateDiscount(const LiabilityVesselInput& in) const;
    double rateReserve(const LiabilityVesselInput& in) const;
    double rateExcessByRoute(const LiabilityVesselInput& in) const;
    double rateSurchargeByRoute(const LiabilityVesselInput& in) const;
    std::vector<std::string> validate(const LiabilityVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
