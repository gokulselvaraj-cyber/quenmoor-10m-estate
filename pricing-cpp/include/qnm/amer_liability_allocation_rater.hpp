// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability allocation inputs as supplied by the quoting front ends.
struct AmerLiabilityAllocationInput {
    std::string allocation_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string status_code{};
    std::string surveyor_ref{};
    int quantity{};
    std::string port_of_loading{};
    std::string country_code{};
    bool approved_flag{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string settlement_date{};
};

/// AmerLiabilityAllocationRater reports on amer liability allocation when the surveyor report arrives.
class AmerLiabilityAllocationRater {
public:
    explicit AmerLiabilityAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityAllocationInput& in) const;
    double rateDiscountByClass(const AmerLiabilityAllocationInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityAllocationInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityAllocationInput& in) const;
    double rateCommissionByClass(const AmerLiabilityAllocationInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityAllocationInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityAllocationInput& in) const;
    double rateLevyByClass(const AmerLiabilityAllocationInput& in) const;
    double rateLoading(const AmerLiabilityAllocationInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
