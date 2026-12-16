// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker ledger inputs as supplied by the quoting front ends.
struct IberiaBrokerLedgerInput {
    std::string ledger_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string remarks{};
    std::string vessel_name{};
    int container_count{};
};

/// IberiaBrokerLedgerRater re-rates iberia broker ledger so finance can reconcile.
class IberiaBrokerLedgerRater {
public:
    explicit IberiaBrokerLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerLedgerInput& in) const;
    double rateReserveByAge(const IberiaBrokerLedgerInput& in) const;
    double rateExcessByAge(const IberiaBrokerLedgerInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerLedgerInput& in) const;
    double rateLevyByAge(const IberiaBrokerLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
