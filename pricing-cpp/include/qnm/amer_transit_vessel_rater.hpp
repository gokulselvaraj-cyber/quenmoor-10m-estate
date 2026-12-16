// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit vessel inputs as supplied by the quoting front ends.
struct AmerTransitVesselInput {
    std::string vessel_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string created_ts{};
    int priority{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
};

/// AmerTransitVesselRater reports on amer transit vessel so finance can reconcile.
class AmerTransitVesselRater {
public:
    explicit AmerTransitVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitVesselInput& in) const;
    double rateDiscountByRoute(const AmerTransitVesselInput& in) const;
    double rateBrokerage(const AmerTransitVesselInput& in) const;
    double rateBrokerageForPeril(const AmerTransitVesselInput& in) const;
    double rateSurchargeByAge(const AmerTransitVesselInput& in) const;
    double rateReserve(const AmerTransitVesselInput& in) const;
    std::vector<std::string> validate(const AmerTransitVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
