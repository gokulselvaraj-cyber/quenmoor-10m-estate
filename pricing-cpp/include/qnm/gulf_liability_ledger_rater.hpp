// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability ledger inputs as supplied by the quoting front ends.
struct GulfLiabilityLedgerInput {
    std::string ledger_no{};
    std::string liability_ref{};
    int priority{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string broker_ref{};
    double net_amount{};
};

/// GulfLiabilityLedgerRater allocates gulf liability ledger when the surveyor report arrives.
class GulfLiabilityLedgerRater {
public:
    explicit GulfLiabilityLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityLedgerInput& in) const;
    double rateLevyForTerm(const GulfLiabilityLedgerInput& in) const;
    double rateBrokerageByClass(const GulfLiabilityLedgerInput& in) const;
    double rateCommissionByAge(const GulfLiabilityLedgerInput& in) const;
    double rateReserveByAge(const GulfLiabilityLedgerInput& in) const;
    double rateLoadingByClass(const GulfLiabilityLedgerInput& in) const;
    double rateLoading(const GulfLiabilityLedgerInput& in) const;
    double rateExcessByAge(const GulfLiabilityLedgerInput& in) const;
    double rateLevyByAge(const GulfLiabilityLedgerInput& in) const;
    double rateSurchargeByAge(const GulfLiabilityLedgerInput& in) const;
    double rateBrokerageByAge(const GulfLiabilityLedgerInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityLedgerInput& in) const;
    double rateExcessByClass(const GulfLiabilityLedgerInput& in) const;
    double rateLoadingForPeril(const GulfLiabilityLedgerInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
