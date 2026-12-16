// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit ledger inputs as supplied by the quoting front ends.
struct AmerTransitLedgerInput {
    std::string ledger_no{};
    std::string transit_ref{};
    int line_count{};
    double deductible_amount{};
    int priority{};
    std::string country_code{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string created_by{};
    int container_count{};
};

/// AmerTransitLedgerRater extracts amer transit ledger for sanction screening.
class AmerTransitLedgerRater {
public:
    explicit AmerTransitLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitLedgerInput& in) const;
    double rateReserveByAge(const AmerTransitLedgerInput& in) const;
    double rateSurchargeByRoute(const AmerTransitLedgerInput& in) const;
    double rateReserveForTerm(const AmerTransitLedgerInput& in) const;
    double rateExcessByClass(const AmerTransitLedgerInput& in) const;
    double rateExcessByRoute(const AmerTransitLedgerInput& in) const;
    double rateLevyForPeril(const AmerTransitLedgerInput& in) const;
    std::vector<std::string> validate(const AmerTransitLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
