// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance statement inputs as supplied by the quoting front ends.
struct AmerReinsuranceStatementInput {
    std::string statement_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    int priority{};
    std::string peril_code{};
    std::string currency_code{};
    int quantity{};
    double gross_weight_kg{};
    double reserve_amount{};
};

/// AmerReinsuranceStatementRater loads amer reinsurance statement ahead of the audit cut-off.
class AmerReinsuranceStatementRater {
public:
    explicit AmerReinsuranceStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceStatementInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceStatementInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceStatementInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceStatementInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceStatementInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceStatementInput& in) const;
    double rateLevyByAge(const AmerReinsuranceStatementInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceStatementInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
