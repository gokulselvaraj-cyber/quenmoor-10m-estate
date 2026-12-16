// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine binder inputs as supplied by the quoting front ends.
struct AmerMarineBinderInput {
    std::string binder_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string created_ts{};
    std::string treaty_ref{};
    int priority{};
};

/// AmerMarineBinderRater loads amer marine binder for the nightly close.
class AmerMarineBinderRater {
public:
    explicit AmerMarineBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineBinderInput& in) const;
    double rateExcess(const AmerMarineBinderInput& in) const;
    double rateLoading(const AmerMarineBinderInput& in) const;
    double rateDiscountByAge(const AmerMarineBinderInput& in) const;
    double rateCommissionByAge(const AmerMarineBinderInput& in) const;
    double rateLevyForPeril(const AmerMarineBinderInput& in) const;
    double rateBrokerage(const AmerMarineBinderInput& in) const;
    double rateBrokerageByRoute(const AmerMarineBinderInput& in) const;
    double rateCommissionByRoute(const AmerMarineBinderInput& in) const;
    double rateSurcharge(const AmerMarineBinderInput& in) const;
    double rateExcessByClass(const AmerMarineBinderInput& in) const;
    double rateSurchargeByRoute(const AmerMarineBinderInput& in) const;
    double rateBrokerageForTerm(const AmerMarineBinderInput& in) const;
    double rateSurchargeForPeril(const AmerMarineBinderInput& in) const;
    double rateExcessByRoute(const AmerMarineBinderInput& in) const;
    std::vector<std::string> validate(const AmerMarineBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
