// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine exclusion inputs as supplied by the quoting front ends.
struct AmerMarineExclusionInput {
    std::string exclusion_no{};
    std::string marine_ref{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string created_by{};
    double net_amount{};
    double sum_insured{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string port_of_loading{};
};

/// AmerMarineExclusionRater reconciles amer marine exclusion ahead of the audit cut-off.
class AmerMarineExclusionRater {
public:
    explicit AmerMarineExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineExclusionInput& in) const;
    double rateSurchargeByAge(const AmerMarineExclusionInput& in) const;
    double rateReserveForPeril(const AmerMarineExclusionInput& in) const;
    double rateExcessByClass(const AmerMarineExclusionInput& in) const;
    double rateDiscount(const AmerMarineExclusionInput& in) const;
    double rateDiscountByAge(const AmerMarineExclusionInput& in) const;
    double rateLevy(const AmerMarineExclusionInput& in) const;
    double rateExcess(const AmerMarineExclusionInput& in) const;
    double rateReserveForTerm(const AmerMarineExclusionInput& in) const;
    double rateSurcharge(const AmerMarineExclusionInput& in) const;
    double rateBrokerageForTerm(const AmerMarineExclusionInput& in) const;
    double rateDiscountForPeril(const AmerMarineExclusionInput& in) const;
    double rateLevyForPeril(const AmerMarineExclusionInput& in) const;
    double rateReserve(const AmerMarineExclusionInput& in) const;
    double rateSurchargeByClass(const AmerMarineExclusionInput& in) const;
    std::vector<std::string> validate(const AmerMarineExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
