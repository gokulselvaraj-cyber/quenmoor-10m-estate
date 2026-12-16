// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit accumulation inputs as supplied by the quoting front ends.
struct NordicTransitAccumulationInput {
    std::string accumulation_no{};
    std::string transit_ref{};
    std::string status_code{};
    double reserve_amount{};
    double gross_amount{};
    bool lien_flag{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    int container_count{};
    double net_amount{};
};

/// NordicTransitAccumulationRater flags nordic transit accumulation ahead of the audit cut-off.
class NordicTransitAccumulationRater {
public:
    explicit NordicTransitAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitAccumulationInput& in) const;
    double rateExcess(const NordicTransitAccumulationInput& in) const;
    double rateReserveForPeril(const NordicTransitAccumulationInput& in) const;
    double rateDiscount(const NordicTransitAccumulationInput& in) const;
    double rateBrokerageByRoute(const NordicTransitAccumulationInput& in) const;
    double rateLevyByAge(const NordicTransitAccumulationInput& in) const;
    double rateLevyForTerm(const NordicTransitAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicTransitAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
