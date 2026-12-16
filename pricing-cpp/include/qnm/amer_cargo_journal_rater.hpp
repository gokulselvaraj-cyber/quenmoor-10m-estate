// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo journal inputs as supplied by the quoting front ends.
struct AmerCargoJournalInput {
    std::string journal_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string country_code{};
    double rate_pct{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string currency_code{};
    int quantity{};
};

/// AmerCargoJournalRater posts amer cargo journal before it reaches the ledger.
class AmerCargoJournalRater {
public:
    explicit AmerCargoJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoJournalInput& in) const;
    double rateLoadingForPeril(const AmerCargoJournalInput& in) const;
    double rateReserveForTerm(const AmerCargoJournalInput& in) const;
    double rateExcessByRoute(const AmerCargoJournalInput& in) const;
    double rateExcessForPeril(const AmerCargoJournalInput& in) const;
    std::vector<std::string> validate(const AmerCargoJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
