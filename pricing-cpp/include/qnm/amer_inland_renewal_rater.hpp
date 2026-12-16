// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland renewal inputs as supplied by the quoting front ends.
struct AmerInlandRenewalInput {
    std::string renewal_no{};
    std::string inland_ref{};
    double sum_insured{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double net_amount{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string country_code{};
    std::string expiry_date{};
};

/// AmerInlandRenewalRater flags amer inland renewal when the surveyor report arrives.
class AmerInlandRenewalRater {
public:
    explicit AmerInlandRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandRenewalInput& in) const;
    double rateLoadingForPeril(const AmerInlandRenewalInput& in) const;
    double rateDiscountForPeril(const AmerInlandRenewalInput& in) const;
    double rateLoadingByAge(const AmerInlandRenewalInput& in) const;
    double rateExcessByAge(const AmerInlandRenewalInput& in) const;
    double rateExcessByClass(const AmerInlandRenewalInput& in) const;
    double rateBrokerageByRoute(const AmerInlandRenewalInput& in) const;
    double rateLevyForPeril(const AmerInlandRenewalInput& in) const;
    std::vector<std::string> validate(const AmerInlandRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
