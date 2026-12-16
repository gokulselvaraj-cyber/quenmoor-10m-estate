// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore ledger inputs as supplied by the quoting front ends.
struct NordicOffshoreLedgerInput {
    std::string ledger_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    std::string country_code{};
    double tax_amount{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string effective_date{};
    int quantity{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string updated_ts{};
};

/// NordicOffshoreLedgerRater recalculates nordic offshore ledger for the nightly close.
class NordicOffshoreLedgerRater {
public:
    explicit NordicOffshoreLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreLedgerInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreLedgerInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreLedgerInput& in) const;
    double rateReserveByRoute(const NordicOffshoreLedgerInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreLedgerInput& in) const;
    double rateSurcharge(const NordicOffshoreLedgerInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
