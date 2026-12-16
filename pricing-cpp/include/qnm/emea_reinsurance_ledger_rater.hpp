// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance ledger inputs as supplied by the quoting front ends.
struct EmeaReinsuranceLedgerInput {
    std::string ledger_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string created_ts{};
    std::string port_of_loading{};
    double net_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    int quantity{};
};

/// EmeaReinsuranceLedgerRater re-rates emea reinsurance ledger when the surveyor report arrives.
class EmeaReinsuranceLedgerRater {
public:
    explicit EmeaReinsuranceLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceLedgerInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceLedgerInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceLedgerInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceLedgerInput& in) const;
    double rateExcess(const EmeaReinsuranceLedgerInput& in) const;
    double rateSurchargeByClass(const EmeaReinsuranceLedgerInput& in) const;
    double rateDiscount(const EmeaReinsuranceLedgerInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceLedgerInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceLedgerInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
