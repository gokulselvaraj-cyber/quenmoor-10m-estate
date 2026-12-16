// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker ledger inputs as supplied by the quoting front ends.
struct EmeaBrokerLedgerInput {
    std::string ledger_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string treaty_ref{};
    double deductible_amount{};
    int line_count{};
    double net_amount{};
    int container_count{};
    int quantity{};
    std::string country_code{};
};

/// EmeaBrokerLedgerRater approves emea broker ledger before it reaches the ledger.
class EmeaBrokerLedgerRater {
public:
    explicit EmeaBrokerLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerLedgerInput& in) const;
    double rateReserveByRoute(const EmeaBrokerLedgerInput& in) const;
    double rateReserveByClass(const EmeaBrokerLedgerInput& in) const;
    double rateLoading(const EmeaBrokerLedgerInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerLedgerInput& in) const;
    double rateExcessForPeril(const EmeaBrokerLedgerInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerLedgerInput& in) const;
    double rateLevyByRoute(const EmeaBrokerLedgerInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerLedgerInput& in) const;
    double rateDiscount(const EmeaBrokerLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
