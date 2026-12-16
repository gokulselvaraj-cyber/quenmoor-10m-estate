// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance deductible inputs as supplied by the quoting front ends.
struct ReinsuranceDeductibleInput {
    std::string deductible_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    int container_count{};
    double deductible_amount{};
    std::string country_code{};
    double net_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    int quantity{};
    double rate_pct{};
    double reserve_amount{};
};

/// ReinsuranceDeductibleRater loads reinsurance deductible when the surveyor report arrives.
class ReinsuranceDeductibleRater {
public:
    explicit ReinsuranceDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceDeductibleInput& in) const;
    double rateDiscountByRoute(const ReinsuranceDeductibleInput& in) const;
    double rateLoadingForPeril(const ReinsuranceDeductibleInput& in) const;
    double rateExcessByRoute(const ReinsuranceDeductibleInput& in) const;
    double rateLoadingByAge(const ReinsuranceDeductibleInput& in) const;
    double rateCommissionForPeril(const ReinsuranceDeductibleInput& in) const;
    std::vector<std::string> validate(const ReinsuranceDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
