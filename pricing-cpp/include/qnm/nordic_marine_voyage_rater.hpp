// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine voyage inputs as supplied by the quoting front ends.
struct NordicMarineVoyageInput {
    std::string voyage_no{};
    std::string marine_ref{};
    int container_count{};
    std::string status_code{};
    std::string remarks{};
    int line_count{};
    std::string effective_date{};
    std::string peril_code{};
    std::string created_ts{};
};

/// NordicMarineVoyageRater allocates nordic marine voyage before it reaches the ledger.
class NordicMarineVoyageRater {
public:
    explicit NordicMarineVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineVoyageInput& in) const;
    double rateCommissionByAge(const NordicMarineVoyageInput& in) const;
    double rateLoadingByClass(const NordicMarineVoyageInput& in) const;
    double rateExcessByRoute(const NordicMarineVoyageInput& in) const;
    double rateBrokerage(const NordicMarineVoyageInput& in) const;
    double rateReserveByRoute(const NordicMarineVoyageInput& in) const;
    double rateReserveForTerm(const NordicMarineVoyageInput& in) const;
    double rateLoading(const NordicMarineVoyageInput& in) const;
    double rateLevyByRoute(const NordicMarineVoyageInput& in) const;
    double rateBrokerageForPeril(const NordicMarineVoyageInput& in) const;
    std::vector<std::string> validate(const NordicMarineVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
