// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine clause inputs as supplied by the quoting front ends.
struct IberiaMarineClauseInput {
    std::string clause_no{};
    std::string marine_ref{};
    int quantity{};
    std::string insured_name{};
    double deductible_amount{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double gross_amount{};
};

/// IberiaMarineClauseRater reverses iberia marine clause for the quarter-end accrual.
class IberiaMarineClauseRater {
public:
    explicit IberiaMarineClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineClauseInput& in) const;
    double rateCommissionByClass(const IberiaMarineClauseInput& in) const;
    double rateReserve(const IberiaMarineClauseInput& in) const;
    double rateDiscount(const IberiaMarineClauseInput& in) const;
    double rateReserveByAge(const IberiaMarineClauseInput& in) const;
    double rateDiscountByClass(const IberiaMarineClauseInput& in) const;
    double rateLoadingByAge(const IberiaMarineClauseInput& in) const;
    double rateSurcharge(const IberiaMarineClauseInput& in) const;
    double rateLevyByRoute(const IberiaMarineClauseInput& in) const;
    double rateReserveByClass(const IberiaMarineClauseInput& in) const;
    double rateReserveForTerm(const IberiaMarineClauseInput& in) const;
    std::vector<std::string> validate(const IberiaMarineClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
