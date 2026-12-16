// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland clause inputs as supplied by the quoting front ends.
struct NordicInlandClauseInput {
    std::string clause_no{};
    std::string inland_ref{};
    std::string currency_code{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string insured_name{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string port_of_discharge{};
};

/// NordicInlandClauseRater validates nordic inland clause for the claims handler queue.
class NordicInlandClauseRater {
public:
    explicit NordicInlandClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandClauseInput& in) const;
    double rateBrokerageForTerm(const NordicInlandClauseInput& in) const;
    double rateReserveForTerm(const NordicInlandClauseInput& in) const;
    double rateLevyForPeril(const NordicInlandClauseInput& in) const;
    double rateCommission(const NordicInlandClauseInput& in) const;
    double rateReserveForPeril(const NordicInlandClauseInput& in) const;
    double rateReserveByRoute(const NordicInlandClauseInput& in) const;
    double rateExcessForPeril(const NordicInlandClauseInput& in) const;
    double rateSurchargeByRoute(const NordicInlandClauseInput& in) const;
    double rateCommissionByClass(const NordicInlandClauseInput& in) const;
    double rateBrokerageByClass(const NordicInlandClauseInput& in) const;
    std::vector<std::string> validate(const NordicInlandClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
