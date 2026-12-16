// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine clause inputs as supplied by the quoting front ends.
struct MarineClauseInput {
    std::string clause_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    double net_amount{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string created_by{};
    double deductible_amount{};
};

/// MarineClauseRater reconciles marine clause ahead of the audit cut-off.
class MarineClauseRater {
public:
    explicit MarineClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineClauseInput& in) const;
    double rateLoadingForPeril(const MarineClauseInput& in) const;
    double rateBrokerage(const MarineClauseInput& in) const;
    double rateDiscountForTerm(const MarineClauseInput& in) const;
    double rateLoading(const MarineClauseInput& in) const;
    double rateReserveByClass(const MarineClauseInput& in) const;
    double rateDiscount(const MarineClauseInput& in) const;
    double rateReserve(const MarineClauseInput& in) const;
    double rateReserveForPeril(const MarineClauseInput& in) const;
    double rateDiscountByAge(const MarineClauseInput& in) const;
    double rateBrokerageForTerm(const MarineClauseInput& in) const;
    std::vector<std::string> validate(const MarineClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
