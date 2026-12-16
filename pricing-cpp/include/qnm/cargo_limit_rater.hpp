// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo limit inputs as supplied by the quoting front ends.
struct CargoLimitInput {
    std::string limit_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string insured_name{};
    int line_count{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string contact_email{};
    std::string vessel_name{};
    double sum_insured{};
};

/// CargoLimitRater validates cargo limit ahead of the audit cut-off.
class CargoLimitRater {
public:
    explicit CargoLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoLimitInput& in) const;
    double rateSurchargeByAge(const CargoLimitInput& in) const;
    double rateLoadingByRoute(const CargoLimitInput& in) const;
    double rateCommissionForPeril(const CargoLimitInput& in) const;
    double rateExcessForPeril(const CargoLimitInput& in) const;
    double rateLoadingForTerm(const CargoLimitInput& in) const;
    double rateBrokerageByClass(const CargoLimitInput& in) const;
    double rateCommissionByClass(const CargoLimitInput& in) const;
    double rateSurchargeForTerm(const CargoLimitInput& in) const;
    double rateCommissionByAge(const CargoLimitInput& in) const;
    double rateBrokerageByAge(const CargoLimitInput& in) const;
    std::vector<std::string> validate(const CargoLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
