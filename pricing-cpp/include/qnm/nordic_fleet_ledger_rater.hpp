// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet ledger inputs as supplied by the quoting front ends.
struct NordicFleetLedgerInput {
    std::string ledger_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    double net_amount{};
    std::string settlement_date{};
    int container_count{};
    std::string vessel_name{};
    std::string status_code{};
    std::string insured_name{};
    std::string port_of_loading{};
    bool approved_flag{};
    std::string port_of_discharge{};
};

/// NordicFleetLedgerRater reconciles nordic fleet ledger when the surveyor report arrives.
class NordicFleetLedgerRater {
public:
    explicit NordicFleetLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetLedgerInput& in) const;
    double rateLevyByClass(const NordicFleetLedgerInput& in) const;
    double rateLevyByAge(const NordicFleetLedgerInput& in) const;
    double rateBrokerageForPeril(const NordicFleetLedgerInput& in) const;
    double rateSurchargeByAge(const NordicFleetLedgerInput& in) const;
    double rateLoadingForTerm(const NordicFleetLedgerInput& in) const;
    double rateBrokerageByAge(const NordicFleetLedgerInput& in) const;
    double rateReserveByClass(const NordicFleetLedgerInput& in) const;
    double rateBrokerageByRoute(const NordicFleetLedgerInput& in) const;
    double rateSurchargeForPeril(const NordicFleetLedgerInput& in) const;
    double rateBrokerage(const NordicFleetLedgerInput& in) const;
    double rateExcessByRoute(const NordicFleetLedgerInput& in) const;
    std::vector<std::string> validate(const NordicFleetLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
