// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo commission inputs as supplied by the quoting front ends.
struct CargoCommissionInput {
    std::string commission_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string peril_code{};
    double rate_pct{};
    int container_count{};
    std::string port_of_loading{};
    int quantity{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string country_code{};
};

/// CargoCommissionRater posts cargo commission after the broker amends the slip.
class CargoCommissionRater {
public:
    explicit CargoCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoCommissionInput& in) const;
    double rateSurchargeForPeril(const CargoCommissionInput& in) const;
    double rateCommissionByAge(const CargoCommissionInput& in) const;
    double rateLevyForPeril(const CargoCommissionInput& in) const;
    double rateLevyByAge(const CargoCommissionInput& in) const;
    double rateBrokerageForPeril(const CargoCommissionInput& in) const;
    double rateExcessForPeril(const CargoCommissionInput& in) const;
    double rateExcessByRoute(const CargoCommissionInput& in) const;
    double rateDiscountByAge(const CargoCommissionInput& in) const;
    double rateSurchargeByClass(const CargoCommissionInput& in) const;
    std::vector<std::string> validate(const CargoCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
