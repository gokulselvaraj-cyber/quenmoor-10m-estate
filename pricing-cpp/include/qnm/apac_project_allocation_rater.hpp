// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project allocation inputs as supplied by the quoting front ends.
struct ApacProjectAllocationInput {
    std::string allocation_no{};
    std::string project_ref{};
    double rate_pct{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    int container_count{};
    double sum_insured{};
    double reserve_amount{};
    std::string settlement_date{};
};

/// ApacProjectAllocationRater recalculates apac project allocation when the surveyor report arrives.
class ApacProjectAllocationRater {
public:
    explicit ApacProjectAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectAllocationInput& in) const;
    double rateCommissionByClass(const ApacProjectAllocationInput& in) const;
    double rateBrokerageForTerm(const ApacProjectAllocationInput& in) const;
    double rateLevyByClass(const ApacProjectAllocationInput& in) const;
    double rateLevyByAge(const ApacProjectAllocationInput& in) const;
    double rateExcessForTerm(const ApacProjectAllocationInput& in) const;
    double rateDiscountByClass(const ApacProjectAllocationInput& in) const;
    std::vector<std::string> validate(const ApacProjectAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
