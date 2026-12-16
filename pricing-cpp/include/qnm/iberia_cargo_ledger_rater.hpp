// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo ledger inputs as supplied by the quoting front ends.
struct IberiaCargoLedgerInput {
    std::string ledger_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string updated_ts{};
    double gross_amount{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string expiry_date{};
    double rate_pct{};
    std::string treaty_ref{};
    int priority{};
};

/// IberiaCargoLedgerRater allocates iberia cargo ledger when the vessel changes flag.
class IberiaCargoLedgerRater {
public:
    explicit IberiaCargoLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoLedgerInput& in) const;
    double rateCommission(const IberiaCargoLedgerInput& in) const;
    double rateExcessForPeril(const IberiaCargoLedgerInput& in) const;
    double rateBrokerageByClass(const IberiaCargoLedgerInput& in) const;
    double rateLoading(const IberiaCargoLedgerInput& in) const;
    double rateCommissionByAge(const IberiaCargoLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaCargoLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
