// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo lineslip inputs as supplied by the quoting front ends.
struct CargoLineslipInput {
    std::string lineslip_no{};
    std::string cargo_ref{};
    double net_amount{};
    int quantity{};
    double gross_amount{};
    std::string created_by{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string settlement_date{};
};

/// CargoLineslipRater posts cargo lineslip for the nightly close.
class CargoLineslipRater {
public:
    explicit CargoLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoLineslipInput& in) const;
    double rateLevyByAge(const CargoLineslipInput& in) const;
    double rateLoading(const CargoLineslipInput& in) const;
    double rateExcessByClass(const CargoLineslipInput& in) const;
    double rateBrokerageForPeril(const CargoLineslipInput& in) const;
    double rateBrokerageByRoute(const CargoLineslipInput& in) const;
    std::vector<std::string> validate(const CargoLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
