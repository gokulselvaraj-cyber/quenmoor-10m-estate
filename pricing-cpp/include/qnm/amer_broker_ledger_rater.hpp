// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker ledger inputs as supplied by the quoting front ends.
struct AmerBrokerLedgerInput {
    std::string ledger_no{};
    std::string broker_ref{};
    std::string created_ts{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string contact_email{};
    double rate_pct{};
    double deductible_amount{};
    bool approved_flag{};
    std::string currency_code{};
};

/// AmerBrokerLedgerRater enriches amer broker ledger for sanction screening.
class AmerBrokerLedgerRater {
public:
    explicit AmerBrokerLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerLedgerInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerLedgerInput& in) const;
    double rateLoadingForPeril(const AmerBrokerLedgerInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerLedgerInput& in) const;
    double rateSurchargeByClass(const AmerBrokerLedgerInput& in) const;
    std::vector<std::string> validate(const AmerBrokerLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
