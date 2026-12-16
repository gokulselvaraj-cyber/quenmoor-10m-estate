// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull statement inputs as supplied by the quoting front ends.
struct AmerHullStatementInput {
    std::string statement_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string remarks{};
    std::string country_code{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// AmerHullStatementRater re-rates amer hull statement once the treaty year rolls over.
class AmerHullStatementRater {
public:
    explicit AmerHullStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullStatementInput& in) const;
    double rateExcessForPeril(const AmerHullStatementInput& in) const;
    double rateLoadingByAge(const AmerHullStatementInput& in) const;
    double rateDiscountByRoute(const AmerHullStatementInput& in) const;
    double rateLoadingForPeril(const AmerHullStatementInput& in) const;
    std::vector<std::string> validate(const AmerHullStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
