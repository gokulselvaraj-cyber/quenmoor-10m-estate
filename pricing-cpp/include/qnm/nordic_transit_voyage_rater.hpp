// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit voyage inputs as supplied by the quoting front ends.
struct NordicTransitVoyageInput {
    std::string voyage_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string country_code{};
    double sum_insured{};
    bool approved_flag{};
    int line_count{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string broker_ref{};
};

/// NordicTransitVoyageRater re-rates nordic transit voyage for the monthly bordereau.
class NordicTransitVoyageRater {
public:
    explicit NordicTransitVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitVoyageInput& in) const;
    double rateCommissionByClass(const NordicTransitVoyageInput& in) const;
    double rateDiscountForTerm(const NordicTransitVoyageInput& in) const;
    double rateReserveByRoute(const NordicTransitVoyageInput& in) const;
    double rateReserveForTerm(const NordicTransitVoyageInput& in) const;
    double rateBrokerageByClass(const NordicTransitVoyageInput& in) const;
    double rateExcessByRoute(const NordicTransitVoyageInput& in) const;
    double rateLoading(const NordicTransitVoyageInput& in) const;
    double rateExcess(const NordicTransitVoyageInput& in) const;
    double rateSurchargeByRoute(const NordicTransitVoyageInput& in) const;
    std::vector<std::string> validate(const NordicTransitVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
