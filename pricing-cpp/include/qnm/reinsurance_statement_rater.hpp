// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance statement inputs as supplied by the quoting front ends.
struct ReinsuranceStatementInput {
    std::string statement_no{};
    std::string reinsurance_ref{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string country_code{};
    std::string status_code{};
    std::string currency_code{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double exposure_amount{};
};

/// ReinsuranceStatementRater re-rates reinsurance statement for the nightly close.
class ReinsuranceStatementRater {
public:
    explicit ReinsuranceStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceStatementInput& in) const;
    double rateDiscountByAge(const ReinsuranceStatementInput& in) const;
    double rateExcessByClass(const ReinsuranceStatementInput& in) const;
    double rateReserveByClass(const ReinsuranceStatementInput& in) const;
    double rateLevyForPeril(const ReinsuranceStatementInput& in) const;
    double rateExcessForPeril(const ReinsuranceStatementInput& in) const;
    double rateLoadingByRoute(const ReinsuranceStatementInput& in) const;
    double rateReserveByRoute(const ReinsuranceStatementInput& in) const;
    double rateExcessByRoute(const ReinsuranceStatementInput& in) const;
    double rateDiscount(const ReinsuranceStatementInput& in) const;
    double rateDiscountByClass(const ReinsuranceStatementInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceStatementInput& in) const;
    double rateDiscountForPeril(const ReinsuranceStatementInput& in) const;
    std::vector<std::string> validate(const ReinsuranceStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
