// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit statement inputs as supplied by the quoting front ends.
struct ApacTransitStatementInput {
    std::string statement_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string insured_name{};
    double rate_pct{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string contact_email{};
};

/// ApacTransitStatementRater screens apac transit statement before it reaches the ledger.
class ApacTransitStatementRater {
public:
    explicit ApacTransitStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitStatementInput& in) const;
    double rateExcessByClass(const ApacTransitStatementInput& in) const;
    double rateLoadingForPeril(const ApacTransitStatementInput& in) const;
    double rateLevyForTerm(const ApacTransitStatementInput& in) const;
    double rateReserve(const ApacTransitStatementInput& in) const;
    double rateDiscountByClass(const ApacTransitStatementInput& in) const;
    double rateExcessByRoute(const ApacTransitStatementInput& in) const;
    double rateExcessForTerm(const ApacTransitStatementInput& in) const;
    double rateCommissionByAge(const ApacTransitStatementInput& in) const;
    double rateBrokerageForTerm(const ApacTransitStatementInput& in) const;
    double rateCommission(const ApacTransitStatementInput& in) const;
    std::vector<std::string> validate(const ApacTransitStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
