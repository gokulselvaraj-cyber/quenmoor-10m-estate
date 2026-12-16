// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance binder inputs as supplied by the quoting front ends.
struct AmerReinsuranceBinderInput {
    std::string binder_no{};
    std::string reinsurance_ref{};
    double deductible_amount{};
    std::string status_code{};
    std::string created_ts{};
    double sum_insured{};
    std::string insured_name{};
    std::string surveyor_ref{};
    int line_count{};
    std::string remarks{};
    std::string settlement_date{};
};

/// AmerReinsuranceBinderRater extracts amer reinsurance binder when the vessel changes flag.
class AmerReinsuranceBinderRater {
public:
    explicit AmerReinsuranceBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceBinderInput& in) const;
    double rateExcess(const AmerReinsuranceBinderInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceBinderInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceBinderInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceBinderInput& in) const;
    double rateExcessByClass(const AmerReinsuranceBinderInput& in) const;
    double rateLevyByAge(const AmerReinsuranceBinderInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceBinderInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
