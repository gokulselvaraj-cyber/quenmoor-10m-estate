// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit clause inputs as supplied by the quoting front ends.
struct NordicTransitClauseInput {
    std::string clause_no{};
    std::string transit_ref{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    int container_count{};
    std::string vessel_name{};
    bool lien_flag{};
    double rate_pct{};
    std::string peril_code{};
    std::string insured_name{};
};

/// NordicTransitClauseRater allocates nordic transit clause when the vessel changes flag.
class NordicTransitClauseRater {
public:
    explicit NordicTransitClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitClauseInput& in) const;
    double rateLoadingByAge(const NordicTransitClauseInput& in) const;
    double rateSurchargeByAge(const NordicTransitClauseInput& in) const;
    double rateReserveByRoute(const NordicTransitClauseInput& in) const;
    double rateExcessByRoute(const NordicTransitClauseInput& in) const;
    std::vector<std::string> validate(const NordicTransitClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
