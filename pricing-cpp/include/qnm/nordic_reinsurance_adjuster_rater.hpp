// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance adjuster inputs as supplied by the quoting front ends.
struct NordicReinsuranceAdjusterInput {
    std::string adjuster_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string country_code{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string updated_ts{};
    int quantity{};
    double deductible_amount{};
};

/// NordicReinsuranceAdjusterRater recalculates nordic reinsurance adjuster after the broker amends the slip.
class NordicReinsuranceAdjusterRater {
public:
    explicit NordicReinsuranceAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceAdjusterInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceAdjusterInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceAdjusterInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceAdjusterInput& in) const;
    double rateLoadingByClass(const NordicReinsuranceAdjusterInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceAdjusterInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceAdjusterInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceAdjusterInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceAdjusterInput& in) const;
    double rateLevyByAge(const NordicReinsuranceAdjusterInput& in) const;
    double rateLevy(const NordicReinsuranceAdjusterInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceAdjusterInput& in) const;
    double rateLevyByClass(const NordicReinsuranceAdjusterInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
