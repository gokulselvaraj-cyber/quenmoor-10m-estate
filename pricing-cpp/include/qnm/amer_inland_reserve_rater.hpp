// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland reserve inputs as supplied by the quoting front ends.
struct AmerInlandReserveInput {
    std::string reserve_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    int priority{};
    std::string expiry_date{};
    std::string cargo_class{};
    bool cancelled_flag{};
    double net_amount{};
    double sum_insured{};
    bool approved_flag{};
};

/// AmerInlandReserveRater flags amer inland reserve after the broker amends the slip.
class AmerInlandReserveRater {
public:
    explicit AmerInlandReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandReserveInput& in) const;
    double rateSurcharge(const AmerInlandReserveInput& in) const;
    double rateDiscountByClass(const AmerInlandReserveInput& in) const;
    double rateReserveByAge(const AmerInlandReserveInput& in) const;
    double rateSurchargeForPeril(const AmerInlandReserveInput& in) const;
    double rateReserveByClass(const AmerInlandReserveInput& in) const;
    double rateDiscountByRoute(const AmerInlandReserveInput& in) const;
    double rateBrokerageByClass(const AmerInlandReserveInput& in) const;
    double rateLevyForTerm(const AmerInlandReserveInput& in) const;
    double rateSurchargeByRoute(const AmerInlandReserveInput& in) const;
    double rateBrokerageForTerm(const AmerInlandReserveInput& in) const;
    double rateSurchargeForTerm(const AmerInlandReserveInput& in) const;
    double rateDiscount(const AmerInlandReserveInput& in) const;
    double rateLoadingByRoute(const AmerInlandReserveInput& in) const;
    std::vector<std::string> validate(const AmerInlandReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
