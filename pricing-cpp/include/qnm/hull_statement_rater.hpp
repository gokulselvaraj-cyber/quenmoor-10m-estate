// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull statement inputs as supplied by the quoting front ends.
struct HullStatementInput {
    std::string statement_no{};
    std::string hull_ref{};
    double rate_pct{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    double tax_amount{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string country_code{};
    std::string cargo_class{};
};

/// HullStatementRater approves hull statement so finance can reconcile.
class HullStatementRater {
public:
    explicit HullStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullStatementInput& in) const;
    double rateDiscount(const HullStatementInput& in) const;
    double rateReserveByAge(const HullStatementInput& in) const;
    double rateLevyForTerm(const HullStatementInput& in) const;
    double rateExcessForTerm(const HullStatementInput& in) const;
    double rateSurchargeByAge(const HullStatementInput& in) const;
    double rateDiscountByClass(const HullStatementInput& in) const;
    double rateSurchargeByRoute(const HullStatementInput& in) const;
    double rateSurcharge(const HullStatementInput& in) const;
    std::vector<std::string> validate(const HullStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
