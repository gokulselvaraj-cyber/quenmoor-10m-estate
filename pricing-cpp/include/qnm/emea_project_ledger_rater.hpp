// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project ledger inputs as supplied by the quoting front ends.
struct EmeaProjectLedgerInput {
    std::string ledger_no{};
    std::string project_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string created_by{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string expiry_date{};
};

/// EmeaProjectLedgerRater validates emea project ledger so finance can reconcile.
class EmeaProjectLedgerRater {
public:
    explicit EmeaProjectLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectLedgerInput& in) const;
    double rateCommissionByClass(const EmeaProjectLedgerInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectLedgerInput& in) const;
    double rateExcess(const EmeaProjectLedgerInput& in) const;
    double rateBrokerageByAge(const EmeaProjectLedgerInput& in) const;
    double rateDiscountForPeril(const EmeaProjectLedgerInput& in) const;
    double rateReserveByClass(const EmeaProjectLedgerInput& in) const;
    double rateBrokerageByClass(const EmeaProjectLedgerInput& in) const;
    double rateDiscountByAge(const EmeaProjectLedgerInput& in) const;
    double rateLevyByRoute(const EmeaProjectLedgerInput& in) const;
    double rateExcessForTerm(const EmeaProjectLedgerInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectLedgerInput& in) const;
    double rateLoadingForPeril(const EmeaProjectLedgerInput& in) const;
    double rateExcessByAge(const EmeaProjectLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaProjectLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
