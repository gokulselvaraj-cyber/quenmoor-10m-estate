// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance allocation inputs as supplied by the quoting front ends.
struct ApacReinsuranceAllocationInput {
    std::string allocation_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    std::string effective_date{};
    std::string country_code{};
    int quantity{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string cargo_class{};
};

/// ApacReinsuranceAllocationRater reconciles apac reinsurance allocation for the quarter-end accrual.
class ApacReinsuranceAllocationRater {
public:
    explicit ApacReinsuranceAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceAllocationInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceAllocationInput& in) const;
    double rateBrokerageByRoute(const ApacReinsuranceAllocationInput& in) const;
    double rateReserveByClass(const ApacReinsuranceAllocationInput& in) const;
    double rateReserveByAge(const ApacReinsuranceAllocationInput& in) const;
    double rateDiscount(const ApacReinsuranceAllocationInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceAllocationInput& in) const;
    double rateLevy(const ApacReinsuranceAllocationInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceAllocationInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceAllocationInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceAllocationInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceAllocationInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceAllocationInput& in) const;
    double rateLoading(const ApacReinsuranceAllocationInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
