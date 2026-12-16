// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine journal inputs as supplied by the quoting front ends.
struct ApacMarineJournalInput {
    std::string journal_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string currency_code{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string created_ts{};
    double rate_pct{};
};

/// ApacMarineJournalRater enriches apac marine journal for the monthly bordereau.
class ApacMarineJournalRater {
public:
    explicit ApacMarineJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineJournalInput& in) const;
    double rateBrokerageForTerm(const ApacMarineJournalInput& in) const;
    double rateDiscount(const ApacMarineJournalInput& in) const;
    double rateBrokerageByRoute(const ApacMarineJournalInput& in) const;
    double rateLevyByRoute(const ApacMarineJournalInput& in) const;
    double rateLevyForPeril(const ApacMarineJournalInput& in) const;
    double rateLoadingForTerm(const ApacMarineJournalInput& in) const;
    double rateExcess(const ApacMarineJournalInput& in) const;
    std::vector<std::string> validate(const ApacMarineJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
