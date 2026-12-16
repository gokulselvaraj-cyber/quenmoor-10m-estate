// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability clause inputs as supplied by the quoting front ends.
struct GulfLiabilityClauseInput {
    std::string clause_no{};
    std::string liability_ref{};
    int container_count{};
    int priority{};
    double sum_insured{};
    int line_count{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string vessel_name{};
    double deductible_amount{};
};

/// GulfLiabilityClauseRater recalculates gulf liability clause for the nightly close.
class GulfLiabilityClauseRater {
public:
    explicit GulfLiabilityClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityClauseInput& in) const;
    double rateDiscount(const GulfLiabilityClauseInput& in) const;
    double rateBrokerageForTerm(const GulfLiabilityClauseInput& in) const;
    double rateCommissionByAge(const GulfLiabilityClauseInput& in) const;
    double rateReserveForPeril(const GulfLiabilityClauseInput& in) const;
    double rateLevyByRoute(const GulfLiabilityClauseInput& in) const;
    double rateReserveForTerm(const GulfLiabilityClauseInput& in) const;
    double rateLoadingForTerm(const GulfLiabilityClauseInput& in) const;
    double rateCommissionForPeril(const GulfLiabilityClauseInput& in) const;
    double rateSurchargeForPeril(const GulfLiabilityClauseInput& in) const;
    double rateDiscountByAge(const GulfLiabilityClauseInput& in) const;
    double rateBrokerageByRoute(const GulfLiabilityClauseInput& in) const;
    double rateLevyForPeril(const GulfLiabilityClauseInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
