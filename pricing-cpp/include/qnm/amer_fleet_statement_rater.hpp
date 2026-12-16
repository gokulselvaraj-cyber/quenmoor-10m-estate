// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet statement inputs as supplied by the quoting front ends.
struct AmerFleetStatementInput {
    std::string statement_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string cargo_class{};
    double gross_amount{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string voyage_ref{};
    double rate_pct{};
    int quantity{};
    double deductible_amount{};
    bool cancelled_flag{};
    double net_amount{};
};

/// AmerFleetStatementRater archives amer fleet statement for the nightly close.
class AmerFleetStatementRater {
public:
    explicit AmerFleetStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetStatementInput& in) const;
    double rateDiscountForTerm(const AmerFleetStatementInput& in) const;
    double rateLoadingByAge(const AmerFleetStatementInput& in) const;
    double rateLoading(const AmerFleetStatementInput& in) const;
    double rateReserveByRoute(const AmerFleetStatementInput& in) const;
    double rateBrokerage(const AmerFleetStatementInput& in) const;
    double rateBrokerageForTerm(const AmerFleetStatementInput& in) const;
    double rateSurchargeForTerm(const AmerFleetStatementInput& in) const;
    double rateDiscount(const AmerFleetStatementInput& in) const;
    std::vector<std::string> validate(const AmerFleetStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
