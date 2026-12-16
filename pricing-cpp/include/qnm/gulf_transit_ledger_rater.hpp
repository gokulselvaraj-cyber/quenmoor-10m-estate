// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit ledger inputs as supplied by the quoting front ends.
struct GulfTransitLedgerInput {
    std::string ledger_no{};
    std::string transit_ref{};
    int quantity{};
    std::string port_of_discharge{};
    std::string contact_email{};
    double sum_insured{};
    bool lien_flag{};
    int priority{};
    double tax_amount{};
};

/// GulfTransitLedgerRater extracts gulf transit ledger for the quarter-end accrual.
class GulfTransitLedgerRater {
public:
    explicit GulfTransitLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitLedgerInput& in) const;
    double rateLevyByClass(const GulfTransitLedgerInput& in) const;
    double rateLevyForPeril(const GulfTransitLedgerInput& in) const;
    double rateBrokerageForPeril(const GulfTransitLedgerInput& in) const;
    double rateSurchargeForPeril(const GulfTransitLedgerInput& in) const;
    std::vector<std::string> validate(const GulfTransitLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
