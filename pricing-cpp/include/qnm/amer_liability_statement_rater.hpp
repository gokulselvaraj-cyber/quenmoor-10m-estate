// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability statement inputs as supplied by the quoting front ends.
struct AmerLiabilityStatementInput {
    std::string statement_no{};
    std::string liability_ref{};
    double sum_insured{};
    double gross_amount{};
    bool cancelled_flag{};
    double reserve_amount{};
    double tax_amount{};
    std::string expiry_date{};
    std::string status_code{};
    std::string peril_code{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string port_of_discharge{};
};

/// AmerLiabilityStatementRater reverses amer liability statement when the vessel changes flag.
class AmerLiabilityStatementRater {
public:
    explicit AmerLiabilityStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityStatementInput& in) const;
    double rateExcessForTerm(const AmerLiabilityStatementInput& in) const;
    double rateReserveByAge(const AmerLiabilityStatementInput& in) const;
    double rateLevyByRoute(const AmerLiabilityStatementInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityStatementInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
