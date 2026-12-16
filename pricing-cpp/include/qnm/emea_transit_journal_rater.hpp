// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit journal inputs as supplied by the quoting front ends.
struct EmeaTransitJournalInput {
    std::string journal_no{};
    std::string transit_ref{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    double rate_pct{};
    int quantity{};
    std::string insured_name{};
    int priority{};
};

/// EmeaTransitJournalRater archives emea transit journal for the claims handler queue.
class EmeaTransitJournalRater {
public:
    explicit EmeaTransitJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitJournalInput& in) const;
    double rateExcessByAge(const EmeaTransitJournalInput& in) const;
    double rateCommissionByClass(const EmeaTransitJournalInput& in) const;
    double rateLevyByClass(const EmeaTransitJournalInput& in) const;
    double rateReserve(const EmeaTransitJournalInput& in) const;
    std::vector<std::string> validate(const EmeaTransitJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
