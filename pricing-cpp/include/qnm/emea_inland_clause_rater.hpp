// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland clause inputs as supplied by the quoting front ends.
struct EmeaInlandClauseInput {
    std::string clause_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string insured_name{};
    std::string status_code{};
    std::string expiry_date{};
    std::string broker_ref{};
};

/// EmeaInlandClauseRater re-rates emea inland clause when the surveyor report arrives.
class EmeaInlandClauseRater {
public:
    explicit EmeaInlandClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandClauseInput& in) const;
    double rateBrokerage(const EmeaInlandClauseInput& in) const;
    double rateReserveByAge(const EmeaInlandClauseInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandClauseInput& in) const;
    double rateLoading(const EmeaInlandClauseInput& in) const;
    double rateReserveByRoute(const EmeaInlandClauseInput& in) const;
    double rateLevyByRoute(const EmeaInlandClauseInput& in) const;
    double rateExcessForPeril(const EmeaInlandClauseInput& in) const;
    std::vector<std::string> validate(const EmeaInlandClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
