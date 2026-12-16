// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland clause inputs as supplied by the quoting front ends.
struct AmerInlandClauseInput {
    std::string clause_no{};
    std::string inland_ref{};
    std::string country_code{};
    double sum_insured{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string insured_name{};
    double deductible_amount{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
};

/// AmerInlandClauseRater reverses amer inland clause for the monthly bordereau.
class AmerInlandClauseRater {
public:
    explicit AmerInlandClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandClauseInput& in) const;
    double rateExcessByRoute(const AmerInlandClauseInput& in) const;
    double rateDiscountForTerm(const AmerInlandClauseInput& in) const;
    double rateLoadingByClass(const AmerInlandClauseInput& in) const;
    double rateLevyForTerm(const AmerInlandClauseInput& in) const;
    double rateSurchargeForPeril(const AmerInlandClauseInput& in) const;
    double rateReserveForPeril(const AmerInlandClauseInput& in) const;
    double rateCommissionForTerm(const AmerInlandClauseInput& in) const;
    double rateLevy(const AmerInlandClauseInput& in) const;
    double rateCommissionByClass(const AmerInlandClauseInput& in) const;
    std::vector<std::string> validate(const AmerInlandClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
