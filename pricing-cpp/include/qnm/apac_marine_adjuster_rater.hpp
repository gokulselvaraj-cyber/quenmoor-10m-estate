// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine adjuster inputs as supplied by the quoting front ends.
struct ApacMarineAdjusterInput {
    std::string adjuster_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    std::string port_of_loading{};
    double gross_amount{};
    double tax_amount{};
    int priority{};
    std::string broker_ref{};
    double gross_weight_kg{};
};

/// ApacMarineAdjusterRater re-rates apac marine adjuster before it reaches the ledger.
class ApacMarineAdjusterRater {
public:
    explicit ApacMarineAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineAdjusterInput& in) const;
    double rateLevy(const ApacMarineAdjusterInput& in) const;
    double rateLoadingForTerm(const ApacMarineAdjusterInput& in) const;
    double rateExcessByClass(const ApacMarineAdjusterInput& in) const;
    double rateExcessByRoute(const ApacMarineAdjusterInput& in) const;
    double rateLoadingForPeril(const ApacMarineAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacMarineAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
