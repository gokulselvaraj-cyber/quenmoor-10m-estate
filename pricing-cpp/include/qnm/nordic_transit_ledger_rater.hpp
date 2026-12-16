// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit ledger inputs as supplied by the quoting front ends.
struct NordicTransitLedgerInput {
    std::string ledger_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    std::string status_code{};
    std::string currency_code{};
    int priority{};
    std::string surveyor_ref{};
    double reserve_amount{};
    int line_count{};
    std::string updated_ts{};
    std::string remarks{};
    std::string vessel_name{};
    double rate_pct{};
    double net_amount{};
};

/// NordicTransitLedgerRater enriches nordic transit ledger for the nightly close.
class NordicTransitLedgerRater {
public:
    explicit NordicTransitLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitLedgerInput& in) const;
    double rateSurchargeForPeril(const NordicTransitLedgerInput& in) const;
    double rateCommissionByAge(const NordicTransitLedgerInput& in) const;
    double rateExcessForPeril(const NordicTransitLedgerInput& in) const;
    double rateBrokerageByAge(const NordicTransitLedgerInput& in) const;
    std::vector<std::string> validate(const NordicTransitLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
