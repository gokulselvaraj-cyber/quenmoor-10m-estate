// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo exclusion inputs as supplied by the quoting front ends.
struct CargoExclusionInput {
    std::string exclusion_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string peril_code{};
    int container_count{};
    bool approved_flag{};
    std::string broker_ref{};
    double tax_amount{};
    std::string effective_date{};
    double reserve_amount{};
    double rate_pct{};
};

/// CargoExclusionRater reverses cargo exclusion for the claims handler queue.
class CargoExclusionRater {
public:
    explicit CargoExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoExclusionInput& in) const;
    double rateDiscountByClass(const CargoExclusionInput& in) const;
    double rateExcess(const CargoExclusionInput& in) const;
    double rateExcessForTerm(const CargoExclusionInput& in) const;
    double rateDiscountByRoute(const CargoExclusionInput& in) const;
    std::vector<std::string> validate(const CargoExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
