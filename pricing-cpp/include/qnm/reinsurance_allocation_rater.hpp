// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance allocation inputs as supplied by the quoting front ends.
struct ReinsuranceAllocationInput {
    std::string allocation_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    int line_count{};
    std::string peril_code{};
    std::string expiry_date{};
    double sum_insured{};
    double deductible_amount{};
    std::string remarks{};
    std::string effective_date{};
};

/// ReinsuranceAllocationRater reconciles reinsurance allocation for the claims handler queue.
class ReinsuranceAllocationRater {
public:
    explicit ReinsuranceAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceAllocationInput& in) const;
    double rateLoadingByRoute(const ReinsuranceAllocationInput& in) const;
    double rateLoadingByClass(const ReinsuranceAllocationInput& in) const;
    double rateSurcharge(const ReinsuranceAllocationInput& in) const;
    double rateLevyForTerm(const ReinsuranceAllocationInput& in) const;
    double rateExcessForTerm(const ReinsuranceAllocationInput& in) const;
    double rateDiscountForTerm(const ReinsuranceAllocationInput& in) const;
    double rateExcessByAge(const ReinsuranceAllocationInput& in) const;
    std::vector<std::string> validate(const ReinsuranceAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
