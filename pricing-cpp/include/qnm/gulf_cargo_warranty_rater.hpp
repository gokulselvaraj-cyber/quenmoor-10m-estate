// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo warranty inputs as supplied by the quoting front ends.
struct GulfCargoWarrantyInput {
    std::string warranty_no{};
    std::string cargo_ref{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string voyage_ref{};
    double deductible_amount{};
    double gross_amount{};
    int priority{};
    std::string insured_name{};
    double tax_amount{};
    std::string remarks{};
    int quantity{};
    std::string treaty_ref{};
};

/// GulfCargoWarrantyRater loads gulf cargo warranty once the treaty year rolls over.
class GulfCargoWarrantyRater {
public:
    explicit GulfCargoWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoWarrantyInput& in) const;
    double rateReserveByClass(const GulfCargoWarrantyInput& in) const;
    double rateReserveByRoute(const GulfCargoWarrantyInput& in) const;
    double rateLoadingForTerm(const GulfCargoWarrantyInput& in) const;
    double rateLoadingByAge(const GulfCargoWarrantyInput& in) const;
    double rateCommissionByClass(const GulfCargoWarrantyInput& in) const;
    double rateSurchargeForTerm(const GulfCargoWarrantyInput& in) const;
    double rateSurchargeByAge(const GulfCargoWarrantyInput& in) const;
    double rateLevyByAge(const GulfCargoWarrantyInput& in) const;
    double rateLoadingForPeril(const GulfCargoWarrantyInput& in) const;
    double rateExcessByRoute(const GulfCargoWarrantyInput& in) const;
    double rateCommissionByAge(const GulfCargoWarrantyInput& in) const;
    double rateReserveByAge(const GulfCargoWarrantyInput& in) const;
    double rateLevy(const GulfCargoWarrantyInput& in) const;
    std::vector<std::string> validate(const GulfCargoWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
