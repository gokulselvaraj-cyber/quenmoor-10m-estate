// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore statement inputs as supplied by the quoting front ends.
struct AmerOffshoreStatementInput {
    std::string statement_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    int line_count{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string country_code{};
};

/// AmerOffshoreStatementRater enriches amer offshore statement when the surveyor report arrives.
class AmerOffshoreStatementRater {
public:
    explicit AmerOffshoreStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreStatementInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreStatementInput& in) const;
    double rateReserveForTerm(const AmerOffshoreStatementInput& in) const;
    double rateCommissionByAge(const AmerOffshoreStatementInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreStatementInput& in) const;
    double rateLevyForPeril(const AmerOffshoreStatementInput& in) const;
    double rateExcess(const AmerOffshoreStatementInput& in) const;
    double rateDiscount(const AmerOffshoreStatementInput& in) const;
    double rateDiscountByAge(const AmerOffshoreStatementInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreStatementInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
