// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine adjuster inputs as supplied by the quoting front ends.
struct MarineAdjusterInput {
    std::string adjuster_no{};
    std::string marine_ref{};
    int container_count{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double reserve_amount{};
    double rate_pct{};
    int priority{};
};

/// MarineAdjusterRater validates marine adjuster for the claims handler queue.
class MarineAdjusterRater {
public:
    explicit MarineAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineAdjusterInput& in) const;
    double rateDiscountByRoute(const MarineAdjusterInput& in) const;
    double rateReserveByAge(const MarineAdjusterInput& in) const;
    double rateLevyForPeril(const MarineAdjusterInput& in) const;
    double rateBrokerageByRoute(const MarineAdjusterInput& in) const;
    double rateLoading(const MarineAdjusterInput& in) const;
    double rateSurchargeByClass(const MarineAdjusterInput& in) const;
    double rateSurchargeByRoute(const MarineAdjusterInput& in) const;
    double rateReserveForTerm(const MarineAdjusterInput& in) const;
    std::vector<std::string> validate(const MarineAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
