// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull statement inputs as supplied by the quoting front ends.
struct NordicHullStatementInput {
    std::string statement_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    int quantity{};
    double net_amount{};
    double sum_insured{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string currency_code{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// NordicHullStatementRater archives nordic hull statement when the surveyor report arrives.
class NordicHullStatementRater {
public:
    explicit NordicHullStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullStatementInput& in) const;
    double rateDiscountForPeril(const NordicHullStatementInput& in) const;
    double rateLoadingByRoute(const NordicHullStatementInput& in) const;
    double rateDiscountByAge(const NordicHullStatementInput& in) const;
    double rateExcess(const NordicHullStatementInput& in) const;
    double rateReserveByAge(const NordicHullStatementInput& in) const;
    double rateLevyForPeril(const NordicHullStatementInput& in) const;
    double rateExcessByRoute(const NordicHullStatementInput& in) const;
    double rateBrokerageForPeril(const NordicHullStatementInput& in) const;
    double rateSurchargeByAge(const NordicHullStatementInput& in) const;
    double rateDiscountByClass(const NordicHullStatementInput& in) const;
    double rateReserveByClass(const NordicHullStatementInput& in) const;
    std::vector<std::string> validate(const NordicHullStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
