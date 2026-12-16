// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine clause inputs as supplied by the quoting front ends.
struct EmeaMarineClauseInput {
    std::string clause_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    double reserve_amount{};
    int line_count{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string created_ts{};
    std::string updated_ts{};
    double sum_insured{};
    std::string broker_ref{};
    bool lien_flag{};
};

/// EmeaMarineClauseRater reverses emea marine clause once the treaty year rolls over.
class EmeaMarineClauseRater {
public:
    explicit EmeaMarineClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineClauseInput& in) const;
    double rateSurchargeByAge(const EmeaMarineClauseInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineClauseInput& in) const;
    double rateLoadingByClass(const EmeaMarineClauseInput& in) const;
    double rateDiscount(const EmeaMarineClauseInput& in) const;
    double rateExcessByClass(const EmeaMarineClauseInput& in) const;
    double rateLoading(const EmeaMarineClauseInput& in) const;
    double rateReserveForTerm(const EmeaMarineClauseInput& in) const;
    double rateCommission(const EmeaMarineClauseInput& in) const;
    double rateExcessForTerm(const EmeaMarineClauseInput& in) const;
    double rateBrokerageByClass(const EmeaMarineClauseInput& in) const;
    double rateExcess(const EmeaMarineClauseInput& in) const;
    double rateLevyForPeril(const EmeaMarineClauseInput& in) const;
    double rateLoadingByRoute(const EmeaMarineClauseInput& in) const;
    double rateLevyByRoute(const EmeaMarineClauseInput& in) const;
    std::vector<std::string> validate(const EmeaMarineClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
