// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull clause inputs as supplied by the quoting front ends.
struct NordicHullClauseInput {
    std::string clause_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    int line_count{};
    double tax_amount{};
    double gross_amount{};
    double deductible_amount{};
    bool cancelled_flag{};
    double rate_pct{};
    int priority{};
};

/// NordicHullClauseRater reports on nordic hull clause when the vessel changes flag.
class NordicHullClauseRater {
public:
    explicit NordicHullClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullClauseInput& in) const;
    double rateDiscount(const NordicHullClauseInput& in) const;
    double rateLoadingByRoute(const NordicHullClauseInput& in) const;
    double rateBrokerageForPeril(const NordicHullClauseInput& in) const;
    double rateCommissionByRoute(const NordicHullClauseInput& in) const;
    double rateDiscountForTerm(const NordicHullClauseInput& in) const;
    double rateSurcharge(const NordicHullClauseInput& in) const;
    double rateDiscountByAge(const NordicHullClauseInput& in) const;
    double rateExcess(const NordicHullClauseInput& in) const;
    std::vector<std::string> validate(const NordicHullClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
