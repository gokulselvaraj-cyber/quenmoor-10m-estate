// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo warranty inputs as supplied by the quoting front ends.
struct CargoWarrantyInput {
    std::string warranty_no{};
    std::string cargo_ref{};
    double gross_amount{};
    int quantity{};
    int line_count{};
    std::string created_ts{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string country_code{};
};

/// CargoWarrantyRater reconciles cargo warranty for the nightly close.
class CargoWarrantyRater {
public:
    explicit CargoWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoWarrantyInput& in) const;
    double rateBrokerageByAge(const CargoWarrantyInput& in) const;
    double rateExcessForTerm(const CargoWarrantyInput& in) const;
    double rateReserve(const CargoWarrantyInput& in) const;
    double rateExcess(const CargoWarrantyInput& in) const;
    double rateLoadingForPeril(const CargoWarrantyInput& in) const;
    double rateDiscountByClass(const CargoWarrantyInput& in) const;
    double rateLoading(const CargoWarrantyInput& in) const;
    double rateReserveByAge(const CargoWarrantyInput& in) const;
    std::vector<std::string> validate(const CargoWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
