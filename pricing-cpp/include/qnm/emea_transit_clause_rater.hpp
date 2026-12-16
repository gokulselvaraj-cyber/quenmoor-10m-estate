// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit clause inputs as supplied by the quoting front ends.
struct EmeaTransitClauseInput {
    std::string clause_no{};
    std::string transit_ref{};
    std::string peril_code{};
    std::string currency_code{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string voyage_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string broker_ref{};
};

/// EmeaTransitClauseRater approves emea transit clause for the quarter-end accrual.
class EmeaTransitClauseRater {
public:
    explicit EmeaTransitClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitClauseInput& in) const;
    double rateCommission(const EmeaTransitClauseInput& in) const;
    double rateExcessForTerm(const EmeaTransitClauseInput& in) const;
    double rateCommissionByClass(const EmeaTransitClauseInput& in) const;
    double rateBrokerageForPeril(const EmeaTransitClauseInput& in) const;
    double rateExcessByAge(const EmeaTransitClauseInput& in) const;
    double rateExcessByClass(const EmeaTransitClauseInput& in) const;
    std::vector<std::string> validate(const EmeaTransitClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
