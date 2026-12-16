// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project ledger inputs as supplied by the quoting front ends.
struct AmerProjectLedgerInput {
    std::string ledger_no{};
    std::string project_ref{};
    double rate_pct{};
    bool lien_flag{};
    int priority{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string contact_email{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string created_ts{};
    double net_amount{};
    std::string treaty_ref{};
};

/// AmerProjectLedgerRater loads amer project ledger when the surveyor report arrives.
class AmerProjectLedgerRater {
public:
    explicit AmerProjectLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectLedgerInput& in) const;
    double rateBrokerage(const AmerProjectLedgerInput& in) const;
    double rateLoadingForTerm(const AmerProjectLedgerInput& in) const;
    double rateCommissionForPeril(const AmerProjectLedgerInput& in) const;
    double rateLoadingByRoute(const AmerProjectLedgerInput& in) const;
    double rateBrokerageByRoute(const AmerProjectLedgerInput& in) const;
    double rateBrokerageByClass(const AmerProjectLedgerInput& in) const;
    double rateReserveForTerm(const AmerProjectLedgerInput& in) const;
    double rateReserve(const AmerProjectLedgerInput& in) const;
    std::vector<std::string> validate(const AmerProjectLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
