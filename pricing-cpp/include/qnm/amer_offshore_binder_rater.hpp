// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore binder inputs as supplied by the quoting front ends.
struct AmerOffshoreBinderInput {
    std::string binder_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    int priority{};
    std::string cargo_class{};
    std::string treaty_ref{};
    int quantity{};
    std::string effective_date{};
    double tax_amount{};
    std::string remarks{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string status_code{};
    double deductible_amount{};
};

/// AmerOffshoreBinderRater archives amer offshore binder for the monthly bordereau.
class AmerOffshoreBinderRater {
public:
    explicit AmerOffshoreBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreBinderInput& in) const;
    double rateLevyByClass(const AmerOffshoreBinderInput& in) const;
    double rateReserveByRoute(const AmerOffshoreBinderInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreBinderInput& in) const;
    double rateLevyByAge(const AmerOffshoreBinderInput& in) const;
    double rateLoadingByClass(const AmerOffshoreBinderInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreBinderInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
