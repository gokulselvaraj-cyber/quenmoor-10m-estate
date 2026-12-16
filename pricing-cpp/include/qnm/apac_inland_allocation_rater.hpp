// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland allocation inputs as supplied by the quoting front ends.
struct ApacInlandAllocationInput {
    std::string allocation_no{};
    std::string inland_ref{};
    std::string remarks{};
    std::string contact_email{};
    std::string peril_code{};
    double deductible_amount{};
    std::string insured_name{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string cargo_class{};
};

/// ApacInlandAllocationRater extracts apac inland allocation for the quarter-end accrual.
class ApacInlandAllocationRater {
public:
    explicit ApacInlandAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandAllocationInput& in) const;
    double rateBrokerageByClass(const ApacInlandAllocationInput& in) const;
    double rateExcessByClass(const ApacInlandAllocationInput& in) const;
    double rateLevyByRoute(const ApacInlandAllocationInput& in) const;
    double rateCommissionByClass(const ApacInlandAllocationInput& in) const;
    double rateLevyForTerm(const ApacInlandAllocationInput& in) const;
    double rateSurchargeByRoute(const ApacInlandAllocationInput& in) const;
    double rateDiscountForTerm(const ApacInlandAllocationInput& in) const;
    std::vector<std::string> validate(const ApacInlandAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
