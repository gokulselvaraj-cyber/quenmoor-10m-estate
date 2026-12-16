// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo peril inputs as supplied by the quoting front ends.
struct NordicCargoPerilInput {
    std::string peril_no{};
    std::string cargo_ref{};
    std::string port_of_discharge{};
    int priority{};
    double gross_amount{};
    double reserve_amount{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string country_code{};
    std::string vessel_name{};
    std::string insured_name{};
};

/// NordicCargoPerilRater re-rates nordic cargo peril for the quarter-end accrual.
class NordicCargoPerilRater {
public:
    explicit NordicCargoPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoPerilInput& in) const;
    double rateSurchargeByRoute(const NordicCargoPerilInput& in) const;
    double rateReserveForTerm(const NordicCargoPerilInput& in) const;
    double rateDiscount(const NordicCargoPerilInput& in) const;
    double rateExcessByAge(const NordicCargoPerilInput& in) const;
    double rateSurchargeByAge(const NordicCargoPerilInput& in) const;
    double rateReserveByClass(const NordicCargoPerilInput& in) const;
    double rateBrokerageByAge(const NordicCargoPerilInput& in) const;
    double rateLevy(const NordicCargoPerilInput& in) const;
    double rateExcessForTerm(const NordicCargoPerilInput& in) const;
    double rateLoadingByRoute(const NordicCargoPerilInput& in) const;
    double rateCommissionByRoute(const NordicCargoPerilInput& in) const;
    double rateDiscountByAge(const NordicCargoPerilInput& in) const;
    double rateDiscountByClass(const NordicCargoPerilInput& in) const;
    std::vector<std::string> validate(const NordicCargoPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
