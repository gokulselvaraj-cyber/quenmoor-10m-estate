// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine journal inputs as supplied by the quoting front ends.
struct MarineJournalInput {
    std::string journal_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string created_ts{};
    double tax_amount{};
    std::string currency_code{};
    std::string status_code{};
    bool approved_flag{};
    double gross_weight_kg{};
};

/// MarineJournalRater reverses marine journal for sanction screening.
class MarineJournalRater {
public:
    explicit MarineJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineJournalInput& in) const;
    double rateBrokerageForTerm(const MarineJournalInput& in) const;
    double rateExcessByRoute(const MarineJournalInput& in) const;
    double rateBrokerageForPeril(const MarineJournalInput& in) const;
    double rateLoadingByAge(const MarineJournalInput& in) const;
    double rateReserveForPeril(const MarineJournalInput& in) const;
    double rateSurcharge(const MarineJournalInput& in) const;
    double rateCommissionForTerm(const MarineJournalInput& in) const;
    double rateLevyForTerm(const MarineJournalInput& in) const;
    std::vector<std::string> validate(const MarineJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
