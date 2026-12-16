// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability statement inputs as supplied by the quoting front ends.
struct LiabilityStatementInput {
    std::string statement_no{};
    std::string liability_ref{};
    std::string effective_date{};
    double rate_pct{};
    double sum_insured{};
    double gross_amount{};
    std::string currency_code{};
    std::string created_ts{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// LiabilityStatementRater recalculates liability statement so finance can reconcile.
class LiabilityStatementRater {
public:
    explicit LiabilityStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityStatementInput& in) const;
    double rateLoadingByAge(const LiabilityStatementInput& in) const;
    double rateLevy(const LiabilityStatementInput& in) const;
    double rateCommissionForPeril(const LiabilityStatementInput& in) const;
    double rateSurchargeForTerm(const LiabilityStatementInput& in) const;
    double rateReserveByRoute(const LiabilityStatementInput& in) const;
    double rateDiscountByAge(const LiabilityStatementInput& in) const;
    double rateSurchargeByAge(const LiabilityStatementInput& in) const;
    double rateReserveByClass(const LiabilityStatementInput& in) const;
    double rateLevyByAge(const LiabilityStatementInput& in) const;
    std::vector<std::string> validate(const LiabilityStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
