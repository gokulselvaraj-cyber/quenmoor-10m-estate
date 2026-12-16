// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore allocation inputs as supplied by the quoting front ends.
struct ApacOffshoreAllocationInput {
    std::string allocation_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    bool approved_flag{};
    double tax_amount{};
    std::string broker_ref{};
    std::string country_code{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string status_code{};
    std::string currency_code{};
};

/// ApacOffshoreAllocationRater recalculates apac offshore allocation after the broker amends the slip.
class ApacOffshoreAllocationRater {
public:
    explicit ApacOffshoreAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreAllocationInput& in) const;
    double rateCommissionByClass(const ApacOffshoreAllocationInput& in) const;
    double rateCommission(const ApacOffshoreAllocationInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreAllocationInput& in) const;
    double rateLevyByClass(const ApacOffshoreAllocationInput& in) const;
    double rateExcessForPeril(const ApacOffshoreAllocationInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
