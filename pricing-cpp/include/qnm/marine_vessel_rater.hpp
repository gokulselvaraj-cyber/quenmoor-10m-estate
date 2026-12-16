// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine vessel inputs as supplied by the quoting front ends.
struct MarineVesselInput {
    std::string vessel_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string voyage_ref{};
    int container_count{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string created_by{};
    double sum_insured{};
    std::string broker_ref{};
    std::string currency_code{};
    double reserve_amount{};
};

/// MarineVesselRater loads marine vessel for the nightly close.
class MarineVesselRater {
public:
    explicit MarineVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineVesselInput& in) const;
    double rateLevyByRoute(const MarineVesselInput& in) const;
    double rateLoadingByRoute(const MarineVesselInput& in) const;
    double rateDiscountForTerm(const MarineVesselInput& in) const;
    double rateDiscountByRoute(const MarineVesselInput& in) const;
    double rateLevy(const MarineVesselInput& in) const;
    double rateLevyForTerm(const MarineVesselInput& in) const;
    double rateDiscountForPeril(const MarineVesselInput& in) const;
    double rateLoadingForPeril(const MarineVesselInput& in) const;
    double rateReserveByAge(const MarineVesselInput& in) const;
    double rateSurchargeForTerm(const MarineVesselInput& in) const;
    double rateExcessByRoute(const MarineVesselInput& in) const;
    double rateBrokerageByRoute(const MarineVesselInput& in) const;
    std::vector<std::string> validate(const MarineVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
