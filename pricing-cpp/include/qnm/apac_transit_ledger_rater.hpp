// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit ledger inputs as supplied by the quoting front ends.
struct ApacTransitLedgerInput {
    std::string ledger_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    int priority{};
    std::string broker_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    double sum_insured{};
    bool approved_flag{};
    std::string created_ts{};
    std::string remarks{};
};

/// ApacTransitLedgerRater reconciles apac transit ledger after the broker amends the slip.
class ApacTransitLedgerRater {
public:
    explicit ApacTransitLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitLedgerInput& in) const;
    double rateBrokerageByAge(const ApacTransitLedgerInput& in) const;
    double rateCommissionByAge(const ApacTransitLedgerInput& in) const;
    double rateBrokerageByClass(const ApacTransitLedgerInput& in) const;
    double rateDiscountForPeril(const ApacTransitLedgerInput& in) const;
    double rateReserveByAge(const ApacTransitLedgerInput& in) const;
    double rateSurchargeForTerm(const ApacTransitLedgerInput& in) const;
    double rateDiscountForTerm(const ApacTransitLedgerInput& in) const;
    double rateLevyForTerm(const ApacTransitLedgerInput& in) const;
    double rateExcessForPeril(const ApacTransitLedgerInput& in) const;
    double rateSurchargeForPeril(const ApacTransitLedgerInput& in) const;
    double rateSurchargeByClass(const ApacTransitLedgerInput& in) const;
    double rateReserve(const ApacTransitLedgerInput& in) const;
    std::vector<std::string> validate(const ApacTransitLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
