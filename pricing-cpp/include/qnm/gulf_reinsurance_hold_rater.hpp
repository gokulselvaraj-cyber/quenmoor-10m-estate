// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance hold inputs as supplied by the quoting front ends.
struct GulfReinsuranceHoldInput {
    std::string hold_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string status_code{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string surveyor_ref{};
    int priority{};
};

/// GulfReinsuranceHoldRater screens gulf reinsurance hold after the broker amends the slip.
class GulfReinsuranceHoldRater {
public:
    explicit GulfReinsuranceHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceHoldInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceHoldInput& in) const;
    double rateExcessForPeril(const GulfReinsuranceHoldInput& in) const;
    double rateLoadingForPeril(const GulfReinsuranceHoldInput& in) const;
    double rateDiscountByClass(const GulfReinsuranceHoldInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
