// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit cession inputs as supplied by the quoting front ends.
struct NordicTransitCessionInput {
    std::string cession_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    double gross_amount{};
    int line_count{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double reserve_amount{};
};

/// NordicTransitCessionRater re-rates nordic transit cession for the nightly close.
class NordicTransitCessionRater {
public:
    explicit NordicTransitCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitCessionInput& in) const;
    double rateBrokerageByAge(const NordicTransitCessionInput& in) const;
    double rateReserveForTerm(const NordicTransitCessionInput& in) const;
    double rateLevyByAge(const NordicTransitCessionInput& in) const;
    double rateReserve(const NordicTransitCessionInput& in) const;
    double rateExcessByClass(const NordicTransitCessionInput& in) const;
    double rateLevyForPeril(const NordicTransitCessionInput& in) const;
    double rateLevyForTerm(const NordicTransitCessionInput& in) const;
    double rateCommissionForPeril(const NordicTransitCessionInput& in) const;
    double rateCommissionByRoute(const NordicTransitCessionInput& in) const;
    double rateDiscountForPeril(const NordicTransitCessionInput& in) const;
    std::vector<std::string> validate(const NordicTransitCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
