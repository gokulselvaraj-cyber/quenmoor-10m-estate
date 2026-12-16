// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet clause inputs as supplied by the quoting front ends.
struct NordicFleetClauseInput {
    std::string clause_no{};
    std::string fleet_ref{};
    int quantity{};
    std::string insured_name{};
    double sum_insured{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string remarks{};
    int line_count{};
    double net_amount{};
};

/// NordicFleetClauseRater reconciles nordic fleet clause before it reaches the ledger.
class NordicFleetClauseRater {
public:
    explicit NordicFleetClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetClauseInput& in) const;
    double rateBrokerage(const NordicFleetClauseInput& in) const;
    double rateLoading(const NordicFleetClauseInput& in) const;
    double rateExcessForTerm(const NordicFleetClauseInput& in) const;
    double rateBrokerageByRoute(const NordicFleetClauseInput& in) const;
    double rateDiscountByClass(const NordicFleetClauseInput& in) const;
    double rateSurchargeByClass(const NordicFleetClauseInput& in) const;
    double rateReserveForTerm(const NordicFleetClauseInput& in) const;
    double rateReserveForPeril(const NordicFleetClauseInput& in) const;
    double rateLoadingByAge(const NordicFleetClauseInput& in) const;
    double rateLoadingByRoute(const NordicFleetClauseInput& in) const;
    double rateDiscountByAge(const NordicFleetClauseInput& in) const;
    double rateExcessByAge(const NordicFleetClauseInput& in) const;
    std::vector<std::string> validate(const NordicFleetClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
