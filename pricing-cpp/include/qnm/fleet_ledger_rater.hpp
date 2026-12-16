// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet ledger inputs as supplied by the quoting front ends.
struct FleetLedgerInput {
    std::string ledger_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string created_ts{};
    double exposure_amount{};
};

/// FleetLedgerRater validates fleet ledger when the surveyor report arrives.
class FleetLedgerRater {
public:
    explicit FleetLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetLedgerInput& in) const;
    double rateBrokerageByRoute(const FleetLedgerInput& in) const;
    double rateDiscountByAge(const FleetLedgerInput& in) const;
    double rateCommissionForPeril(const FleetLedgerInput& in) const;
    double rateReserveByAge(const FleetLedgerInput& in) const;
    double rateCommission(const FleetLedgerInput& in) const;
    double rateSurchargeByAge(const FleetLedgerInput& in) const;
    double rateReserve(const FleetLedgerInput& in) const;
    double rateExcess(const FleetLedgerInput& in) const;
    double rateExcessForTerm(const FleetLedgerInput& in) const;
    double rateCommissionByRoute(const FleetLedgerInput& in) const;
    double rateLoadingForTerm(const FleetLedgerInput& in) const;
    double rateDiscountForTerm(const FleetLedgerInput& in) const;
    double rateExcessByClass(const FleetLedgerInput& in) const;
    double rateSurchargeForTerm(const FleetLedgerInput& in) const;
    std::vector<std::string> validate(const FleetLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
