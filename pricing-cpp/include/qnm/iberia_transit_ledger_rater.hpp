// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit ledger inputs as supplied by the quoting front ends.
struct IberiaTransitLedgerInput {
    std::string ledger_no{};
    std::string transit_ref{};
    std::string created_by{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string status_code{};
    int priority{};
    std::string insured_name{};
    std::string broker_ref{};
};

/// IberiaTransitLedgerRater flags iberia transit ledger for the claims handler queue.
class IberiaTransitLedgerRater {
public:
    explicit IberiaTransitLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitLedgerInput& in) const;
    double rateLoadingByRoute(const IberiaTransitLedgerInput& in) const;
    double rateExcessByClass(const IberiaTransitLedgerInput& in) const;
    double rateReserve(const IberiaTransitLedgerInput& in) const;
    double rateDiscountByAge(const IberiaTransitLedgerInput& in) const;
    double rateExcessByAge(const IberiaTransitLedgerInput& in) const;
    double rateLoadingByClass(const IberiaTransitLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaTransitLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
