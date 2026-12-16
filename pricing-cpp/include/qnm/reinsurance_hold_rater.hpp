// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance hold inputs as supplied by the quoting front ends.
struct ReinsuranceHoldInput {
    std::string hold_no{};
    std::string reinsurance_ref{};
    std::string cargo_class{};
    std::string country_code{};
    double gross_amount{};
    int priority{};
    std::string status_code{};
    std::string broker_ref{};
    double rate_pct{};
    double reserve_amount{};
};

/// ReinsuranceHoldRater reverses reinsurance hold when the vessel changes flag.
class ReinsuranceHoldRater {
public:
    explicit ReinsuranceHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceHoldInput& in) const;
    double rateLevyByRoute(const ReinsuranceHoldInput& in) const;
    double rateCommissionByAge(const ReinsuranceHoldInput& in) const;
    double rateCommissionForTerm(const ReinsuranceHoldInput& in) const;
    double rateReserveForPeril(const ReinsuranceHoldInput& in) const;
    std::vector<std::string> validate(const ReinsuranceHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
