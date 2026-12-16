// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit statement inputs as supplied by the quoting front ends.
struct EmeaTransitStatementInput {
    std::string statement_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    double net_amount{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string insured_name{};
};

/// EmeaTransitStatementRater approves emea transit statement after the broker amends the slip.
class EmeaTransitStatementRater {
public:
    explicit EmeaTransitStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitStatementInput& in) const;
    double rateLoadingForTerm(const EmeaTransitStatementInput& in) const;
    double rateReserveForTerm(const EmeaTransitStatementInput& in) const;
    double rateExcessByRoute(const EmeaTransitStatementInput& in) const;
    double rateBrokerageByAge(const EmeaTransitStatementInput& in) const;
    double rateReserveByClass(const EmeaTransitStatementInput& in) const;
    double rateCommissionForPeril(const EmeaTransitStatementInput& in) const;
    double rateLevyForPeril(const EmeaTransitStatementInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitStatementInput& in) const;
    double rateLevyByClass(const EmeaTransitStatementInput& in) const;
    std::vector<std::string> validate(const EmeaTransitStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
