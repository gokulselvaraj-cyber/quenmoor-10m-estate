// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet ledger inputs as supplied by the quoting front ends.
struct ApacFleetLedgerInput {
    std::string ledger_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string country_code{};
    double gross_amount{};
    std::string broker_ref{};
    double tax_amount{};
    std::string settlement_date{};
    std::string contact_email{};
};

/// ApacFleetLedgerRater reconciles apac fleet ledger after the broker amends the slip.
class ApacFleetLedgerRater {
public:
    explicit ApacFleetLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetLedgerInput& in) const;
    double rateLoadingByAge(const ApacFleetLedgerInput& in) const;
    double rateCommissionForTerm(const ApacFleetLedgerInput& in) const;
    double rateSurchargeByClass(const ApacFleetLedgerInput& in) const;
    double rateCommission(const ApacFleetLedgerInput& in) const;
    std::vector<std::string> validate(const ApacFleetLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
