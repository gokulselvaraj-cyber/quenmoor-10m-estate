// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project ledger inputs as supplied by the quoting front ends.
struct NordicProjectLedgerInput {
    std::string ledger_no{};
    std::string project_ref{};
    std::string contact_email{};
    std::string remarks{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string created_ts{};
    double gross_amount{};
    std::string port_of_loading{};
};

/// NordicProjectLedgerRater reconciles nordic project ledger after the broker amends the slip.
class NordicProjectLedgerRater {
public:
    explicit NordicProjectLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectLedgerInput& in) const;
    double rateSurchargeForPeril(const NordicProjectLedgerInput& in) const;
    double rateReserveForTerm(const NordicProjectLedgerInput& in) const;
    double rateLevyByRoute(const NordicProjectLedgerInput& in) const;
    double rateSurchargeForTerm(const NordicProjectLedgerInput& in) const;
    double rateLoadingByRoute(const NordicProjectLedgerInput& in) const;
    double rateReserve(const NordicProjectLedgerInput& in) const;
    double rateLevyForTerm(const NordicProjectLedgerInput& in) const;
    std::vector<std::string> validate(const NordicProjectLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
