// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit statement inputs as supplied by the quoting front ends.
struct IberiaTransitStatementInput {
    std::string statement_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
    int line_count{};
    double gross_weight_kg{};
    std::string created_ts{};
};

/// IberiaTransitStatementRater extracts iberia transit statement so finance can reconcile.
class IberiaTransitStatementRater {
public:
    explicit IberiaTransitStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitStatementInput& in) const;
    double rateCommissionByAge(const IberiaTransitStatementInput& in) const;
    double rateLevyForPeril(const IberiaTransitStatementInput& in) const;
    double rateBrokerageByAge(const IberiaTransitStatementInput& in) const;
    double rateLevyForTerm(const IberiaTransitStatementInput& in) const;
    double rateExcessByAge(const IberiaTransitStatementInput& in) const;
    double rateLoadingByClass(const IberiaTransitStatementInput& in) const;
    double rateLoadingByRoute(const IberiaTransitStatementInput& in) const;
    double rateLoading(const IberiaTransitStatementInput& in) const;
    double rateLevy(const IberiaTransitStatementInput& in) const;
    double rateSurcharge(const IberiaTransitStatementInput& in) const;
    double rateCommissionForPeril(const IberiaTransitStatementInput& in) const;
    double rateDiscountForTerm(const IberiaTransitStatementInput& in) const;
    std::vector<std::string> validate(const IberiaTransitStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
