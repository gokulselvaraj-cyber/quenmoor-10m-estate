// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo rate inputs as supplied by the quoting front ends.
struct CargoRateInput {
    std::string rate_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    double sum_insured{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string country_code{};
    double gross_amount{};
    double net_amount{};
};

/// CargoRateRater extracts cargo rate once the treaty year rolls over.
class CargoRateRater {
public:
    explicit CargoRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoRateInput& in) const;
    double rateReserveByAge(const CargoRateInput& in) const;
    double rateLoadingForPeril(const CargoRateInput& in) const;
    double rateLoading(const CargoRateInput& in) const;
    double rateExcess(const CargoRateInput& in) const;
    double rateLoadingByRoute(const CargoRateInput& in) const;
    double rateLevyForTerm(const CargoRateInput& in) const;
    double rateDiscountForPeril(const CargoRateInput& in) const;
    double rateLevyByClass(const CargoRateInput& in) const;
    std::vector<std::string> validate(const CargoRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
