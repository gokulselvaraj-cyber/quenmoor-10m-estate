// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit clause inputs as supplied by the quoting front ends.
struct TransitClauseInput {
    std::string clause_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string country_code{};
    double tax_amount{};
    bool approved_flag{};
    int priority{};
    std::string expiry_date{};
    std::string port_of_loading{};
};

/// TransitClauseRater reconciles transit clause before it reaches the ledger.
class TransitClauseRater {
public:
    explicit TransitClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitClauseInput& in) const;
    double rateExcessByAge(const TransitClauseInput& in) const;
    double rateLoadingByAge(const TransitClauseInput& in) const;
    double rateSurchargeForPeril(const TransitClauseInput& in) const;
    double rateLevyForTerm(const TransitClauseInput& in) const;
    double rateReserve(const TransitClauseInput& in) const;
    double rateDiscountForTerm(const TransitClauseInput& in) const;
    double rateExcessByClass(const TransitClauseInput& in) const;
    double rateDiscountByAge(const TransitClauseInput& in) const;
    double rateReserveForPeril(const TransitClauseInput& in) const;
    std::vector<std::string> validate(const TransitClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
