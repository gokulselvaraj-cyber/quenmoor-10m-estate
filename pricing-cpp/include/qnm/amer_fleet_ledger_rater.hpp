// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet ledger inputs as supplied by the quoting front ends.
struct AmerFleetLedgerInput {
    std::string ledger_no{};
    std::string fleet_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string remarks{};
    int priority{};
    double gross_amount{};
    std::string broker_ref{};
    std::string country_code{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string peril_code{};
};

/// AmerFleetLedgerRater archives amer fleet ledger after the broker amends the slip.
class AmerFleetLedgerRater {
public:
    explicit AmerFleetLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetLedgerInput& in) const;
    double rateBrokerage(const AmerFleetLedgerInput& in) const;
    double rateLoadingByAge(const AmerFleetLedgerInput& in) const;
    double rateDiscountByClass(const AmerFleetLedgerInput& in) const;
    double rateLevyByRoute(const AmerFleetLedgerInput& in) const;
    double rateDiscountForPeril(const AmerFleetLedgerInput& in) const;
    double rateCommissionByClass(const AmerFleetLedgerInput& in) const;
    double rateSurchargeForTerm(const AmerFleetLedgerInput& in) const;
    double rateReserveByAge(const AmerFleetLedgerInput& in) const;
    double rateSurchargeByClass(const AmerFleetLedgerInput& in) const;
    double rateSurchargeByAge(const AmerFleetLedgerInput& in) const;
    double rateExcessByRoute(const AmerFleetLedgerInput& in) const;
    std::vector<std::string> validate(const AmerFleetLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
