// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland clause inputs as supplied by the quoting front ends.
struct ApacInlandClauseInput {
    std::string clause_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    std::string country_code{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double tax_amount{};
    int quantity{};
    std::string cargo_class{};
};

/// ApacInlandClauseRater re-rates apac inland clause for the quarter-end accrual.
class ApacInlandClauseRater {
public:
    explicit ApacInlandClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandClauseInput& in) const;
    double rateLoadingByAge(const ApacInlandClauseInput& in) const;
    double rateExcessByRoute(const ApacInlandClauseInput& in) const;
    double rateBrokerage(const ApacInlandClauseInput& in) const;
    double rateReserveForPeril(const ApacInlandClauseInput& in) const;
    double rateSurchargeForPeril(const ApacInlandClauseInput& in) const;
    std::vector<std::string> validate(const ApacInlandClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
