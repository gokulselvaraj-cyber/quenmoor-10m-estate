// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability clause inputs as supplied by the quoting front ends.
struct EmeaLiabilityClauseInput {
    std::string clause_no{};
    std::string liability_ref{};
    double sum_insured{};
    std::string currency_code{};
    double gross_amount{};
    double tax_amount{};
    std::string created_ts{};
    std::string status_code{};
    bool lien_flag{};
    double net_amount{};
    double deductible_amount{};
};

/// EmeaLiabilityClauseRater flags emea liability clause once the treaty year rolls over.
class EmeaLiabilityClauseRater {
public:
    explicit EmeaLiabilityClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityClauseInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityClauseInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityClauseInput& in) const;
    double rateExcessByRoute(const EmeaLiabilityClauseInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityClauseInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
