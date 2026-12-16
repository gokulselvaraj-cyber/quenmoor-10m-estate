// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland binder inputs as supplied by the quoting front ends.
struct AmerInlandBinderInput {
    std::string binder_no{};
    std::string inland_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string effective_date{};
    int line_count{};
    double gross_amount{};
    int quantity{};
    std::string insured_name{};
};

/// AmerInlandBinderRater screens amer inland binder when the surveyor report arrives.
class AmerInlandBinderRater {
public:
    explicit AmerInlandBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandBinderInput& in) const;
    double rateDiscountForTerm(const AmerInlandBinderInput& in) const;
    double rateCommissionByAge(const AmerInlandBinderInput& in) const;
    double rateLevyByClass(const AmerInlandBinderInput& in) const;
    double rateLoadingForTerm(const AmerInlandBinderInput& in) const;
    double rateSurchargeForTerm(const AmerInlandBinderInput& in) const;
    double rateExcessByClass(const AmerInlandBinderInput& in) const;
    double rateCommissionForPeril(const AmerInlandBinderInput& in) const;
    double rateExcessByRoute(const AmerInlandBinderInput& in) const;
    double rateExcess(const AmerInlandBinderInput& in) const;
    double rateReserveByAge(const AmerInlandBinderInput& in) const;
    double rateLoadingByClass(const AmerInlandBinderInput& in) const;
    std::vector<std::string> validate(const AmerInlandBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
