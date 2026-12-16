// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine statement inputs as supplied by the quoting front ends.
struct AmerMarineStatementInput {
    std::string statement_no{};
    std::string marine_ref{};
    std::string insured_name{};
    double net_amount{};
    int priority{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
    int line_count{};
    double reserve_amount{};
    std::string effective_date{};
    std::string cargo_class{};
    double tax_amount{};
};

/// AmerMarineStatementRater flags amer marine statement ahead of the audit cut-off.
class AmerMarineStatementRater {
public:
    explicit AmerMarineStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineStatementInput& in) const;
    double rateCommissionByRoute(const AmerMarineStatementInput& in) const;
    double rateDiscountForTerm(const AmerMarineStatementInput& in) const;
    double rateLoadingForPeril(const AmerMarineStatementInput& in) const;
    double rateBrokerageByClass(const AmerMarineStatementInput& in) const;
    double rateLevy(const AmerMarineStatementInput& in) const;
    double rateDiscountByAge(const AmerMarineStatementInput& in) const;
    double rateCommissionForTerm(const AmerMarineStatementInput& in) const;
    double rateSurchargeByAge(const AmerMarineStatementInput& in) const;
    double rateExcessByAge(const AmerMarineStatementInput& in) const;
    std::vector<std::string> validate(const AmerMarineStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
