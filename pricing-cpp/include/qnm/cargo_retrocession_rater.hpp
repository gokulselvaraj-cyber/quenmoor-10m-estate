// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo retrocession inputs as supplied by the quoting front ends.
struct CargoRetrocessionInput {
    std::string retrocession_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string created_by{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string cargo_class{};
    double exposure_amount{};
};

/// CargoRetrocessionRater flags cargo retrocession so finance can reconcile.
class CargoRetrocessionRater {
public:
    explicit CargoRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoRetrocessionInput& in) const;
    double rateBrokerageByClass(const CargoRetrocessionInput& in) const;
    double rateDiscountByAge(const CargoRetrocessionInput& in) const;
    double rateLevyByAge(const CargoRetrocessionInput& in) const;
    double rateExcessByClass(const CargoRetrocessionInput& in) const;
    double rateReserve(const CargoRetrocessionInput& in) const;
    std::vector<std::string> validate(const CargoRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
