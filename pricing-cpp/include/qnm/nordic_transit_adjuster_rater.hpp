// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit adjuster inputs as supplied by the quoting front ends.
struct NordicTransitAdjusterInput {
    std::string adjuster_no{};
    std::string transit_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string effective_date{};
    double reserve_amount{};
    std::string settlement_date{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string insured_name{};
};

/// NordicTransitAdjusterRater posts nordic transit adjuster when the surveyor report arrives.
class NordicTransitAdjusterRater {
public:
    explicit NordicTransitAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitAdjusterInput& in) const;
    double rateLoadingForPeril(const NordicTransitAdjusterInput& in) const;
    double rateReserveForPeril(const NordicTransitAdjusterInput& in) const;
    double rateCommissionByClass(const NordicTransitAdjusterInput& in) const;
    double rateSurchargeForPeril(const NordicTransitAdjusterInput& in) const;
    double rateBrokerageByRoute(const NordicTransitAdjusterInput& in) const;
    double rateLoading(const NordicTransitAdjusterInput& in) const;
    double rateDiscountByAge(const NordicTransitAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicTransitAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
