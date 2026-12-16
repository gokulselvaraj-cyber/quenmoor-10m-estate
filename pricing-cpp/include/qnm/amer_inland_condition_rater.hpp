// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland condition inputs as supplied by the quoting front ends.
struct AmerInlandConditionInput {
    std::string condition_no{};
    std::string inland_ref{};
    std::string peril_code{};
    int priority{};
    double sum_insured{};
    double tax_amount{};
    std::string contact_email{};
    int line_count{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// AmerInlandConditionRater loads amer inland condition for the monthly bordereau.
class AmerInlandConditionRater {
public:
    explicit AmerInlandConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandConditionInput& in) const;
    double rateDiscountForTerm(const AmerInlandConditionInput& in) const;
    double rateSurcharge(const AmerInlandConditionInput& in) const;
    double rateSurchargeForPeril(const AmerInlandConditionInput& in) const;
    double rateDiscount(const AmerInlandConditionInput& in) const;
    double rateLoadingByClass(const AmerInlandConditionInput& in) const;
    double rateLoadingForPeril(const AmerInlandConditionInput& in) const;
    double rateCommissionForTerm(const AmerInlandConditionInput& in) const;
    double rateSurchargeForTerm(const AmerInlandConditionInput& in) const;
    double rateLevyByAge(const AmerInlandConditionInput& in) const;
    double rateReserveForPeril(const AmerInlandConditionInput& in) const;
    double rateLevyByRoute(const AmerInlandConditionInput& in) const;
    double rateBrokerageByAge(const AmerInlandConditionInput& in) const;
    double rateReserveByRoute(const AmerInlandConditionInput& in) const;
    double rateBrokerage(const AmerInlandConditionInput& in) const;
    std::vector<std::string> validate(const AmerInlandConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
