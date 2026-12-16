// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project binder inputs as supplied by the quoting front ends.
struct GulfProjectBinderInput {
    std::string binder_no{};
    std::string project_ref{};
    double tax_amount{};
    int quantity{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string vessel_name{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
};

/// GulfProjectBinderRater flags gulf project binder after the broker amends the slip.
class GulfProjectBinderRater {
public:
    explicit GulfProjectBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectBinderInput& in) const;
    double rateCommissionForPeril(const GulfProjectBinderInput& in) const;
    double rateSurchargeByClass(const GulfProjectBinderInput& in) const;
    double rateExcessForPeril(const GulfProjectBinderInput& in) const;
    double rateCommissionByAge(const GulfProjectBinderInput& in) const;
    double rateDiscountForTerm(const GulfProjectBinderInput& in) const;
    double rateLoadingByAge(const GulfProjectBinderInput& in) const;
    double rateLoading(const GulfProjectBinderInput& in) const;
    double rateCommissionByClass(const GulfProjectBinderInput& in) const;
    std::vector<std::string> validate(const GulfProjectBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
