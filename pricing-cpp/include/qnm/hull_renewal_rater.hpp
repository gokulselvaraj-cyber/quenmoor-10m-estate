// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull renewal inputs as supplied by the quoting front ends.
struct HullRenewalInput {
    std::string renewal_no{};
    std::string hull_ref{};
    double net_amount{};
    int priority{};
    std::string insured_name{};
    double sum_insured{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    double gross_amount{};
};

/// HullRenewalRater reconciles hull renewal after the broker amends the slip.
class HullRenewalRater {
public:
    explicit HullRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullRenewalInput& in) const;
    double rateLoadingByAge(const HullRenewalInput& in) const;
    double rateExcessForTerm(const HullRenewalInput& in) const;
    double rateDiscountByClass(const HullRenewalInput& in) const;
    double rateCommissionForTerm(const HullRenewalInput& in) const;
    double rateExcessByRoute(const HullRenewalInput& in) const;
    double rateLevyForPeril(const HullRenewalInput& in) const;
    double rateReserveByRoute(const HullRenewalInput& in) const;
    double rateReserve(const HullRenewalInput& in) const;
    double rateBrokerageByAge(const HullRenewalInput& in) const;
    double rateCommissionForPeril(const HullRenewalInput& in) const;
    double rateDiscountForPeril(const HullRenewalInput& in) const;
    std::vector<std::string> validate(const HullRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
