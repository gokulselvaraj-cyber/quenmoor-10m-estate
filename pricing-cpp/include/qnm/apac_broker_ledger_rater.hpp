// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker ledger inputs as supplied by the quoting front ends.
struct ApacBrokerLedgerInput {
    std::string ledger_no{};
    std::string broker_ref{};
    std::string contact_email{};
    int container_count{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double rate_pct{};
};

/// ApacBrokerLedgerRater archives apac broker ledger when the surveyor report arrives.
class ApacBrokerLedgerRater {
public:
    explicit ApacBrokerLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerLedgerInput& in) const;
    double rateLevy(const ApacBrokerLedgerInput& in) const;
    double rateReserve(const ApacBrokerLedgerInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerLedgerInput& in) const;
    double rateCommissionByClass(const ApacBrokerLedgerInput& in) const;
    double rateLevyByRoute(const ApacBrokerLedgerInput& in) const;
    double rateLevyByAge(const ApacBrokerLedgerInput& in) const;
    double rateReserveForPeril(const ApacBrokerLedgerInput& in) const;
    double rateCommissionForPeril(const ApacBrokerLedgerInput& in) const;
    double rateLevyForPeril(const ApacBrokerLedgerInput& in) const;
    double rateCommissionByAge(const ApacBrokerLedgerInput& in) const;
    double rateLoadingForTerm(const ApacBrokerLedgerInput& in) const;
    std::vector<std::string> validate(const ApacBrokerLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
