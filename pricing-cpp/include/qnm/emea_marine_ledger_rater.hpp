// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine ledger inputs as supplied by the quoting front ends.
struct EmeaMarineLedgerInput {
    std::string ledger_no{};
    std::string marine_ref{};
    std::string created_by{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    double net_amount{};
    double deductible_amount{};
    int container_count{};
    std::string created_ts{};
    std::string expiry_date{};
    double rate_pct{};
    std::string settlement_date{};
    int priority{};
    std::string country_code{};
};

/// EmeaMarineLedgerRater loads emea marine ledger after the broker amends the slip.
class EmeaMarineLedgerRater {
public:
    explicit EmeaMarineLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineLedgerInput& in) const;
    double rateCommissionByClass(const EmeaMarineLedgerInput& in) const;
    double rateDiscountByRoute(const EmeaMarineLedgerInput& in) const;
    double rateExcessByRoute(const EmeaMarineLedgerInput& in) const;
    double rateBrokerageByClass(const EmeaMarineLedgerInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineLedgerInput& in) const;
    double rateDiscountForPeril(const EmeaMarineLedgerInput& in) const;
    double rateExcessByAge(const EmeaMarineLedgerInput& in) const;
    double rateSurchargeByAge(const EmeaMarineLedgerInput& in) const;
    double rateLoadingForPeril(const EmeaMarineLedgerInput& in) const;
    double rateLevyForTerm(const EmeaMarineLedgerInput& in) const;
    double rateReserveByRoute(const EmeaMarineLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaMarineLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
