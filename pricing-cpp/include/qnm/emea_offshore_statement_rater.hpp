// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore statement inputs as supplied by the quoting front ends.
struct EmeaOffshoreStatementInput {
    std::string statement_no{};
    std::string offshore_ref{};
    double tax_amount{};
    double gross_amount{};
    std::string created_ts{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string contact_email{};
    double sum_insured{};
    bool approved_flag{};
};

/// EmeaOffshoreStatementRater extracts emea offshore statement for the nightly close.
class EmeaOffshoreStatementRater {
public:
    explicit EmeaOffshoreStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreStatementInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreStatementInput& in) const;
    double rateCommission(const EmeaOffshoreStatementInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreStatementInput& in) const;
    double rateLevyByRoute(const EmeaOffshoreStatementInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreStatementInput& in) const;
    double rateCommissionForPeril(const EmeaOffshoreStatementInput& in) const;
    double rateBrokerage(const EmeaOffshoreStatementInput& in) const;
    double rateLevy(const EmeaOffshoreStatementInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreStatementInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
