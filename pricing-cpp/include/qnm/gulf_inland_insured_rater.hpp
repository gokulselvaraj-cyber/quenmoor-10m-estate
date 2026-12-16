// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland insured inputs as supplied by the quoting front ends.
struct GulfInlandInsuredInput {
    std::string insured_no{};
    std::string inland_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string effective_date{};
    double net_amount{};
    std::string broker_ref{};
};

/// GulfInlandInsuredRater loads gulf inland insured after the broker amends the slip.
class GulfInlandInsuredRater {
public:
    explicit GulfInlandInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandInsuredInput& in) const;
    double rateLoadingByClass(const GulfInlandInsuredInput& in) const;
    double rateLevy(const GulfInlandInsuredInput& in) const;
    double rateSurchargeForTerm(const GulfInlandInsuredInput& in) const;
    double rateBrokerageForPeril(const GulfInlandInsuredInput& in) const;
    double rateLevyByAge(const GulfInlandInsuredInput& in) const;
    std::vector<std::string> validate(const GulfInlandInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
