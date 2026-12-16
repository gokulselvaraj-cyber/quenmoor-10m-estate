// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage statement inputs as supplied by the quoting front ends.
struct AmerStorageStatementInput {
    std::string statement_no{};
    std::string storage_ref{};
    std::string status_code{};
    double rate_pct{};
    std::string voyage_ref{};
    double reserve_amount{};
    double gross_amount{};
    std::string effective_date{};
    int priority{};
    std::string treaty_ref{};
};

/// AmerStorageStatementRater archives amer storage statement after the broker amends the slip.
class AmerStorageStatementRater {
public:
    explicit AmerStorageStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageStatementInput& in) const;
    double rateReserveByRoute(const AmerStorageStatementInput& in) const;
    double rateLoadingByRoute(const AmerStorageStatementInput& in) const;
    double rateCommissionForTerm(const AmerStorageStatementInput& in) const;
    double rateLoadingByAge(const AmerStorageStatementInput& in) const;
    double rateExcess(const AmerStorageStatementInput& in) const;
    double rateBrokerageByRoute(const AmerStorageStatementInput& in) const;
    double rateReserveForTerm(const AmerStorageStatementInput& in) const;
    double rateLoadingByClass(const AmerStorageStatementInput& in) const;
    double rateReserveForPeril(const AmerStorageStatementInput& in) const;
    double rateCommissionByAge(const AmerStorageStatementInput& in) const;
    double rateSurchargeForPeril(const AmerStorageStatementInput& in) const;
    double rateExcessForPeril(const AmerStorageStatementInput& in) const;
    double rateDiscountForPeril(const AmerStorageStatementInput& in) const;
    double rateSurchargeByAge(const AmerStorageStatementInput& in) const;
    std::vector<std::string> validate(const AmerStorageStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
