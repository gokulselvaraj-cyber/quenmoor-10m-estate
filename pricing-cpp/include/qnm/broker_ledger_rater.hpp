// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker ledger inputs as supplied by the quoting front ends.
struct BrokerLedgerInput {
    std::string ledger_no{};
    std::string broker_ref{};
    double net_amount{};
    int quantity{};
    std::string expiry_date{};
    std::string vessel_name{};
    bool lien_flag{};
    int priority{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// BrokerLedgerRater screens broker ledger for the nightly close.
class BrokerLedgerRater {
public:
    explicit BrokerLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerLedgerInput& in) const;
    double rateBrokerage(const BrokerLedgerInput& in) const;
    double rateLoadingForTerm(const BrokerLedgerInput& in) const;
    double rateReserveByAge(const BrokerLedgerInput& in) const;
    double rateLevyForPeril(const BrokerLedgerInput& in) const;
    double rateLoadingByClass(const BrokerLedgerInput& in) const;
    std::vector<std::string> validate(const BrokerLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
