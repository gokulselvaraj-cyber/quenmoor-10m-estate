// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance ledger inputs as supplied by the quoting front ends.
struct AmerReinsuranceLedgerInput {
    std::string ledger_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string updated_ts{};
    double sum_insured{};
    int quantity{};
    int line_count{};
};

/// AmerReinsuranceLedgerRater screens amer reinsurance ledger after the broker amends the slip.
class AmerReinsuranceLedgerRater {
public:
    explicit AmerReinsuranceLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceLedgerInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceLedgerInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceLedgerInput& in) const;
    double rateBrokerage(const AmerReinsuranceLedgerInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceLedgerInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceLedgerInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceLedgerInput& in) const;
    double rateCommission(const AmerReinsuranceLedgerInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceLedgerInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceLedgerInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceLedgerInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceLedgerInput& in) const;
    double rateExcessByAge(const AmerReinsuranceLedgerInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceLedgerInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceLedgerInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
