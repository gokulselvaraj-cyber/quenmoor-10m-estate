// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland accumulation inputs as supplied by the quoting front ends.
struct AmerInlandAccumulationInput {
    std::string accumulation_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string effective_date{};
    double sum_insured{};
    std::string settlement_date{};
    int priority{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string broker_ref{};
};

/// AmerInlandAccumulationRater enriches amer inland accumulation when the vessel changes flag.
class AmerInlandAccumulationRater {
public:
    explicit AmerInlandAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandAccumulationInput& in) const;
    double rateBrokerageByRoute(const AmerInlandAccumulationInput& in) const;
    double rateLoadingByClass(const AmerInlandAccumulationInput& in) const;
    double rateCommissionByAge(const AmerInlandAccumulationInput& in) const;
    double rateExcessForTerm(const AmerInlandAccumulationInput& in) const;
    double rateReserveByAge(const AmerInlandAccumulationInput& in) const;
    double rateLoadingByAge(const AmerInlandAccumulationInput& in) const;
    double rateSurchargeForTerm(const AmerInlandAccumulationInput& in) const;
    double rateDiscountByClass(const AmerInlandAccumulationInput& in) const;
    double rateDiscountForPeril(const AmerInlandAccumulationInput& in) const;
    double rateBrokerageByClass(const AmerInlandAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerInlandAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
