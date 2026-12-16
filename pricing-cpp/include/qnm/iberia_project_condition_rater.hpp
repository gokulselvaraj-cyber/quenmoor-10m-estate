// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project condition inputs as supplied by the quoting front ends.
struct IberiaProjectConditionInput {
    std::string condition_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string currency_code{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string settlement_date{};
    int priority{};
};

/// IberiaProjectConditionRater extracts iberia project condition ahead of the audit cut-off.
class IberiaProjectConditionRater {
public:
    explicit IberiaProjectConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectConditionInput& in) const;
    double rateLevyByRoute(const IberiaProjectConditionInput& in) const;
    double rateReserveForTerm(const IberiaProjectConditionInput& in) const;
    double rateExcessByAge(const IberiaProjectConditionInput& in) const;
    double rateDiscountForPeril(const IberiaProjectConditionInput& in) const;
    double rateReserveByRoute(const IberiaProjectConditionInput& in) const;
    double rateLoading(const IberiaProjectConditionInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectConditionInput& in) const;
    double rateExcessByClass(const IberiaProjectConditionInput& in) const;
    double rateLoadingByAge(const IberiaProjectConditionInput& in) const;
    double rateExcessForTerm(const IberiaProjectConditionInput& in) const;
    double rateCommissionByClass(const IberiaProjectConditionInput& in) const;
    double rateLevyForTerm(const IberiaProjectConditionInput& in) const;
    double rateCommission(const IberiaProjectConditionInput& in) const;
    double rateLevyByClass(const IberiaProjectConditionInput& in) const;
    std::vector<std::string> validate(const IberiaProjectConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
