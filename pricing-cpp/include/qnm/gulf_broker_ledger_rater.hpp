// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker ledger inputs as supplied by the quoting front ends.
struct GulfBrokerLedgerInput {
    std::string ledger_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string cargo_class{};
    double tax_amount{};
    int quantity{};
    double deductible_amount{};
    bool lien_flag{};
    int container_count{};
};

/// GulfBrokerLedgerRater validates gulf broker ledger for the claims handler queue.
class GulfBrokerLedgerRater {
public:
    explicit GulfBrokerLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerLedgerInput& in) const;
    double rateSurchargeByClass(const GulfBrokerLedgerInput& in) const;
    double rateBrokerageByClass(const GulfBrokerLedgerInput& in) const;
    double rateLoadingForTerm(const GulfBrokerLedgerInput& in) const;
    double rateDiscountByClass(const GulfBrokerLedgerInput& in) const;
    double rateReserveForPeril(const GulfBrokerLedgerInput& in) const;
    double rateExcessByAge(const GulfBrokerLedgerInput& in) const;
    std::vector<std::string> validate(const GulfBrokerLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
