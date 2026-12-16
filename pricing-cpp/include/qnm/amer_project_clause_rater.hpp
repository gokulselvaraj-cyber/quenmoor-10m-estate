// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project clause inputs as supplied by the quoting front ends.
struct AmerProjectClauseInput {
    std::string clause_no{};
    std::string project_ref{};
    std::string currency_code{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string status_code{};
    double net_amount{};
    std::string country_code{};
    int quantity{};
};

/// AmerProjectClauseRater reports on amer project clause after the broker amends the slip.
class AmerProjectClauseRater {
public:
    explicit AmerProjectClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectClauseInput& in) const;
    double rateLoading(const AmerProjectClauseInput& in) const;
    double rateBrokerageForPeril(const AmerProjectClauseInput& in) const;
    double rateSurchargeByRoute(const AmerProjectClauseInput& in) const;
    double rateLoadingForTerm(const AmerProjectClauseInput& in) const;
    std::vector<std::string> validate(const AmerProjectClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
