// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance ledger inputs as supplied by the quoting front ends.
struct ReinsuranceLedgerInput {
    std::string ledger_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string currency_code{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string updated_ts{};
};

/// ReinsuranceLedgerRater reports on reinsurance ledger for sanction screening.
class ReinsuranceLedgerRater {
public:
    explicit ReinsuranceLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceLedgerInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceLedgerInput& in) const;
    double rateReserve(const ReinsuranceLedgerInput& in) const;
    double rateLevyByAge(const ReinsuranceLedgerInput& in) const;
    double rateLevyForTerm(const ReinsuranceLedgerInput& in) const;
    double rateLoadingByClass(const ReinsuranceLedgerInput& in) const;
    double rateExcess(const ReinsuranceLedgerInput& in) const;
    double rateLevyByRoute(const ReinsuranceLedgerInput& in) const;
    std::vector<std::string> validate(const ReinsuranceLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
