// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit renewal inputs as supplied by the quoting front ends.
struct GulfTransitRenewalInput {
    std::string renewal_no{};
    std::string transit_ref{};
    double deductible_amount{};
    std::string contact_email{};
    std::string remarks{};
    std::string cargo_class{};
    std::string vessel_name{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// GulfTransitRenewalRater archives gulf transit renewal after the broker amends the slip.
class GulfTransitRenewalRater {
public:
    explicit GulfTransitRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitRenewalInput& in) const;
    double rateLoadingByAge(const GulfTransitRenewalInput& in) const;
    double rateLevyByRoute(const GulfTransitRenewalInput& in) const;
    double rateCommissionForPeril(const GulfTransitRenewalInput& in) const;
    double rateDiscountByRoute(const GulfTransitRenewalInput& in) const;
    double rateLoadingForTerm(const GulfTransitRenewalInput& in) const;
    std::vector<std::string> validate(const GulfTransitRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
