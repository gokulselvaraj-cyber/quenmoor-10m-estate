// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine journal inputs as supplied by the quoting front ends.
struct AmerMarineJournalInput {
    std::string journal_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    bool lien_flag{};
    std::string country_code{};
    std::string cargo_class{};
    int line_count{};
    double rate_pct{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string currency_code{};
    int quantity{};
    std::string updated_ts{};
};

/// AmerMarineJournalRater flags amer marine journal once the treaty year rolls over.
class AmerMarineJournalRater {
public:
    explicit AmerMarineJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineJournalInput& in) const;
    double rateCommissionByAge(const AmerMarineJournalInput& in) const;
    double rateLevy(const AmerMarineJournalInput& in) const;
    double rateLoadingByClass(const AmerMarineJournalInput& in) const;
    double rateLoadingByAge(const AmerMarineJournalInput& in) const;
    double rateBrokerageByClass(const AmerMarineJournalInput& in) const;
    double rateDiscountByClass(const AmerMarineJournalInput& in) const;
    double rateLoading(const AmerMarineJournalInput& in) const;
    double rateExcessForPeril(const AmerMarineJournalInput& in) const;
    double rateLevyForTerm(const AmerMarineJournalInput& in) const;
    double rateSurchargeByClass(const AmerMarineJournalInput& in) const;
    double rateExcessByRoute(const AmerMarineJournalInput& in) const;
    double rateBrokerage(const AmerMarineJournalInput& in) const;
    double rateLevyByClass(const AmerMarineJournalInput& in) const;
    double rateExcessByAge(const AmerMarineJournalInput& in) const;
    std::vector<std::string> validate(const AmerMarineJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
