// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project route inputs as supplied by the quoting front ends.
struct GulfProjectRouteInput {
    std::string route_no{};
    std::string project_ref{};
    double net_amount{};
    std::string broker_ref{};
    double gross_amount{};
    int priority{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string effective_date{};
    double deductible_amount{};
    double sum_insured{};
};

/// GulfProjectRouteRater enriches gulf project route when the surveyor report arrives.
class GulfProjectRouteRater {
public:
    explicit GulfProjectRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectRouteInput& in) const;
    double rateLoadingForTerm(const GulfProjectRouteInput& in) const;
    double rateCommissionByClass(const GulfProjectRouteInput& in) const;
    double rateExcess(const GulfProjectRouteInput& in) const;
    double rateLevyForTerm(const GulfProjectRouteInput& in) const;
    double rateReserveForPeril(const GulfProjectRouteInput& in) const;
    double rateLevyByAge(const GulfProjectRouteInput& in) const;
    double rateCommissionByRoute(const GulfProjectRouteInput& in) const;
    double rateDiscountByAge(const GulfProjectRouteInput& in) const;
    double rateExcessByClass(const GulfProjectRouteInput& in) const;
    std::vector<std::string> validate(const GulfProjectRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
