// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo ledger inputs as supplied by the quoting front ends.
struct ApacCargoLedgerInput {
    std::string ledger_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    double gross_amount{};
    int priority{};
    std::string port_of_loading{};
};

/// ApacCargoLedgerRater archives apac cargo ledger before it reaches the ledger.
class ApacCargoLedgerRater {
public:
    explicit ApacCargoLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoLedgerInput& in) const;
    double rateLoadingForPeril(const ApacCargoLedgerInput& in) const;
    double rateReserveByClass(const ApacCargoLedgerInput& in) const;
    double rateExcessByRoute(const ApacCargoLedgerInput& in) const;
    double rateLoading(const ApacCargoLedgerInput& in) const;
    double rateSurchargeForTerm(const ApacCargoLedgerInput& in) const;
    std::vector<std::string> validate(const ApacCargoLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
