// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability ledger inputs as supplied by the quoting front ends.
struct AmerLiabilityLedgerInput {
    std::string ledger_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    std::string currency_code{};
    int priority{};
    std::string contact_email{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string port_of_discharge{};
};

/// AmerLiabilityLedgerRater screens amer liability ledger when the surveyor report arrives.
class AmerLiabilityLedgerRater {
public:
    explicit AmerLiabilityLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityLedgerInput& in) const;
    double rateDiscountByAge(const AmerLiabilityLedgerInput& in) const;
    double rateSurchargeByClass(const AmerLiabilityLedgerInput& in) const;
    double rateExcessForTerm(const AmerLiabilityLedgerInput& in) const;
    double rateBrokerage(const AmerLiabilityLedgerInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityLedgerInput& in) const;
    double rateLevyByRoute(const AmerLiabilityLedgerInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
