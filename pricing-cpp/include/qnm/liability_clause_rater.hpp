// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability clause inputs as supplied by the quoting front ends.
struct LiabilityClauseInput {
    std::string clause_no{};
    std::string liability_ref{};
    double sum_insured{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string currency_code{};
    std::string insured_name{};
    std::string status_code{};
    double rate_pct{};
};

/// LiabilityClauseRater allocates liability clause before it reaches the ledger.
class LiabilityClauseRater {
public:
    explicit LiabilityClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityClauseInput& in) const;
    double rateExcessForPeril(const LiabilityClauseInput& in) const;
    double rateDiscountByAge(const LiabilityClauseInput& in) const;
    double rateBrokerageByRoute(const LiabilityClauseInput& in) const;
    double rateExcessForTerm(const LiabilityClauseInput& in) const;
    double rateSurcharge(const LiabilityClauseInput& in) const;
    double rateBrokerage(const LiabilityClauseInput& in) const;
    double rateLoadingForPeril(const LiabilityClauseInput& in) const;
    double rateBrokerageForTerm(const LiabilityClauseInput& in) const;
    double rateLevyByRoute(const LiabilityClauseInput& in) const;
    double rateCommissionForPeril(const LiabilityClauseInput& in) const;
    double rateLevyForTerm(const LiabilityClauseInput& in) const;
    double rateSurchargeByClass(const LiabilityClauseInput& in) const;
    std::vector<std::string> validate(const LiabilityClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
