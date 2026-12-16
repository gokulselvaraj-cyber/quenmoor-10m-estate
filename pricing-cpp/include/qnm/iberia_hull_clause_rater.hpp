// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull clause inputs as supplied by the quoting front ends.
struct IberiaHullClauseInput {
    std::string clause_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string country_code{};
    std::string updated_ts{};
    std::string status_code{};
    double deductible_amount{};
    int quantity{};
    double net_amount{};
};

/// IberiaHullClauseRater approves iberia hull clause once the treaty year rolls over.
class IberiaHullClauseRater {
public:
    explicit IberiaHullClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullClauseInput& in) const;
    double rateExcessByAge(const IberiaHullClauseInput& in) const;
    double rateLevy(const IberiaHullClauseInput& in) const;
    double rateLoadingByClass(const IberiaHullClauseInput& in) const;
    double rateCommissionByRoute(const IberiaHullClauseInput& in) const;
    double rateReserveForTerm(const IberiaHullClauseInput& in) const;
    double rateCommission(const IberiaHullClauseInput& in) const;
    double rateBrokerageByClass(const IberiaHullClauseInput& in) const;
    std::vector<std::string> validate(const IberiaHullClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
