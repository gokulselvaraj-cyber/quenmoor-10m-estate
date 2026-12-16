// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit clause inputs as supplied by the quoting front ends.
struct ApacTransitClauseInput {
    std::string clause_no{};
    std::string transit_ref{};
    int line_count{};
    std::string currency_code{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string remarks{};
    bool approved_flag{};
    std::string cargo_class{};
};

/// ApacTransitClauseRater loads apac transit clause ahead of the audit cut-off.
class ApacTransitClauseRater {
public:
    explicit ApacTransitClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitClauseInput& in) const;
    double rateLevyByRoute(const ApacTransitClauseInput& in) const;
    double rateLoading(const ApacTransitClauseInput& in) const;
    double rateCommissionByClass(const ApacTransitClauseInput& in) const;
    double rateReserveByRoute(const ApacTransitClauseInput& in) const;
    double rateCommissionByRoute(const ApacTransitClauseInput& in) const;
    double rateExcessByRoute(const ApacTransitClauseInput& in) const;
    double rateLevyByClass(const ApacTransitClauseInput& in) const;
    double rateSurcharge(const ApacTransitClauseInput& in) const;
    double rateLoadingByClass(const ApacTransitClauseInput& in) const;
    double rateCommissionByAge(const ApacTransitClauseInput& in) const;
    double rateReserveForTerm(const ApacTransitClauseInput& in) const;
    double rateSurchargeByAge(const ApacTransitClauseInput& in) const;
    double rateLevyByAge(const ApacTransitClauseInput& in) const;
    double rateCommissionForTerm(const ApacTransitClauseInput& in) const;
    std::vector<std::string> validate(const ApacTransitClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
