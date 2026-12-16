// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit allocation inputs as supplied by the quoting front ends.
struct AmerTransitAllocationInput {
    std::string allocation_no{};
    std::string transit_ref{};
    bool approved_flag{};
    int quantity{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string vessel_name{};
};

/// AmerTransitAllocationRater flags amer transit allocation for sanction screening.
class AmerTransitAllocationRater {
public:
    explicit AmerTransitAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitAllocationInput& in) const;
    double rateDiscountForTerm(const AmerTransitAllocationInput& in) const;
    double rateDiscount(const AmerTransitAllocationInput& in) const;
    double rateSurchargeByRoute(const AmerTransitAllocationInput& in) const;
    double rateExcessForPeril(const AmerTransitAllocationInput& in) const;
    double rateSurchargeByAge(const AmerTransitAllocationInput& in) const;
    double rateSurchargeForPeril(const AmerTransitAllocationInput& in) const;
    std::vector<std::string> validate(const AmerTransitAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
