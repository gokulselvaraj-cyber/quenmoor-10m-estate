// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet commission inputs as supplied by the quoting front ends.
struct NordicFleetCommissionInput {
    std::string commission_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string status_code{};
    std::string country_code{};
    std::string effective_date{};
    double net_amount{};
};

/// NordicFleetCommissionRater approves nordic fleet commission for the monthly bordereau.
class NordicFleetCommissionRater {
public:
    explicit NordicFleetCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetCommissionInput& in) const;
    double rateLevyByAge(const NordicFleetCommissionInput& in) const;
    double rateExcessByClass(const NordicFleetCommissionInput& in) const;
    double rateSurchargeByAge(const NordicFleetCommissionInput& in) const;
    double rateExcessByAge(const NordicFleetCommissionInput& in) const;
    double rateLevy(const NordicFleetCommissionInput& in) const;
    double rateDiscountForPeril(const NordicFleetCommissionInput& in) const;
    std::vector<std::string> validate(const NordicFleetCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
