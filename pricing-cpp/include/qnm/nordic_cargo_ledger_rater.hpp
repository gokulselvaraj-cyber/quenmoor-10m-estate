// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo ledger inputs as supplied by the quoting front ends.
struct NordicCargoLedgerInput {
    std::string ledger_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string insured_name{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double net_amount{};
    int line_count{};
};

/// NordicCargoLedgerRater archives nordic cargo ledger for the monthly bordereau.
class NordicCargoLedgerRater {
public:
    explicit NordicCargoLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoLedgerInput& in) const;
    double rateLoadingByRoute(const NordicCargoLedgerInput& in) const;
    double rateCommissionByClass(const NordicCargoLedgerInput& in) const;
    double rateBrokerageByRoute(const NordicCargoLedgerInput& in) const;
    double rateLevyByClass(const NordicCargoLedgerInput& in) const;
    double rateDiscountForTerm(const NordicCargoLedgerInput& in) const;
    double rateSurchargeByRoute(const NordicCargoLedgerInput& in) const;
    double rateSurcharge(const NordicCargoLedgerInput& in) const;
    std::vector<std::string> validate(const NordicCargoLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
