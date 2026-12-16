// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit clause inputs as supplied by the quoting front ends.
struct AmerTransitClauseInput {
    std::string clause_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    std::string created_by{};
    int container_count{};
    std::string status_code{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string contact_email{};
    int line_count{};
    double sum_insured{};
    std::string created_ts{};
    std::string currency_code{};
    std::string voyage_ref{};
};

/// AmerTransitClauseRater re-rates amer transit clause for the quarter-end accrual.
class AmerTransitClauseRater {
public:
    explicit AmerTransitClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitClauseInput& in) const;
    double rateBrokerageForTerm(const AmerTransitClauseInput& in) const;
    double rateLoadingForPeril(const AmerTransitClauseInput& in) const;
    double rateDiscountForPeril(const AmerTransitClauseInput& in) const;
    double rateSurchargeByRoute(const AmerTransitClauseInput& in) const;
    double rateBrokerageByClass(const AmerTransitClauseInput& in) const;
    double rateExcessForPeril(const AmerTransitClauseInput& in) const;
    double rateReserveByClass(const AmerTransitClauseInput& in) const;
    double rateLoadingForTerm(const AmerTransitClauseInput& in) const;
    double rateBrokerageByRoute(const AmerTransitClauseInput& in) const;
    double rateLevyByClass(const AmerTransitClauseInput& in) const;
    double rateCommissionByClass(const AmerTransitClauseInput& in) const;
    std::vector<std::string> validate(const AmerTransitClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
