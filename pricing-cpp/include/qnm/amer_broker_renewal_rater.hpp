// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker renewal inputs as supplied by the quoting front ends.
struct AmerBrokerRenewalInput {
    std::string renewal_no{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    double net_amount{};
    std::string currency_code{};
};

/// AmerBrokerRenewalRater screens amer broker renewal after the broker amends the slip.
class AmerBrokerRenewalRater {
public:
    explicit AmerBrokerRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerRenewalInput& in) const;
    double rateDiscountForTerm(const AmerBrokerRenewalInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerRenewalInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerRenewalInput& in) const;
    double rateReserveByRoute(const AmerBrokerRenewalInput& in) const;
    double rateDiscountByAge(const AmerBrokerRenewalInput& in) const;
    double rateLevyByAge(const AmerBrokerRenewalInput& in) const;
    double rateLoadingForPeril(const AmerBrokerRenewalInput& in) const;
    double rateLevy(const AmerBrokerRenewalInput& in) const;
    std::vector<std::string> validate(const AmerBrokerRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
