// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo slip inputs as supplied by the quoting front ends.
struct AmerCargoSlipInput {
    std::string slip_no{};
    std::string cargo_ref{};
    std::string created_by{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    int quantity{};
    double net_amount{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string country_code{};
    double deductible_amount{};
};

/// AmerCargoSlipRater recalculates amer cargo slip after the broker amends the slip.
class AmerCargoSlipRater {
public:
    explicit AmerCargoSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoSlipInput& in) const;
    double rateDiscountByAge(const AmerCargoSlipInput& in) const;
    double rateSurchargeByAge(const AmerCargoSlipInput& in) const;
    double rateBrokerageForPeril(const AmerCargoSlipInput& in) const;
    double rateSurchargeByClass(const AmerCargoSlipInput& in) const;
    std::vector<std::string> validate(const AmerCargoSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
