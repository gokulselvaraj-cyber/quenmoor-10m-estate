// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit allocation inputs as supplied by the quoting front ends.
struct TransitAllocationInput {
    std::string allocation_no{};
    std::string transit_ref{};
    std::string insured_name{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string country_code{};
};

/// TransitAllocationRater reverses transit allocation before it reaches the ledger.
class TransitAllocationRater {
public:
    explicit TransitAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitAllocationInput& in) const;
    double rateBrokerageByClass(const TransitAllocationInput& in) const;
    double rateCommission(const TransitAllocationInput& in) const;
    double rateLoading(const TransitAllocationInput& in) const;
    double rateLevyByClass(const TransitAllocationInput& in) const;
    double rateSurchargeByClass(const TransitAllocationInput& in) const;
    std::vector<std::string> validate(const TransitAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
