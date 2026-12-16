// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker instalment inputs as supplied by the quoting front ends.
struct AmerBrokerInstalmentInput {
    std::string instalment_no{};
    std::string broker_ref{};
    std::string remarks{};
    bool approved_flag{};
    std::string effective_date{};
    std::string country_code{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    double exposure_amount{};
};

/// AmerBrokerInstalmentRater re-rates amer broker instalment so finance can reconcile.
class AmerBrokerInstalmentRater {
public:
    explicit AmerBrokerInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerInstalmentInput& in) const;
    double rateReserveByClass(const AmerBrokerInstalmentInput& in) const;
    double rateDiscountByAge(const AmerBrokerInstalmentInput& in) const;
    double rateDiscountByRoute(const AmerBrokerInstalmentInput& in) const;
    double rateCommissionByRoute(const AmerBrokerInstalmentInput& in) const;
    double rateLevyByAge(const AmerBrokerInstalmentInput& in) const;
    double rateDiscountByClass(const AmerBrokerInstalmentInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerBrokerInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
