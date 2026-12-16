// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet renewal inputs as supplied by the quoting front ends.
struct FleetRenewalInput {
    std::string renewal_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    int container_count{};
    std::string effective_date{};
    double gross_amount{};
    std::string expiry_date{};
    int quantity{};
    double tax_amount{};
    std::string insured_name{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string settlement_date{};
};

/// FleetRenewalRater posts fleet renewal for the claims handler queue.
class FleetRenewalRater {
public:
    explicit FleetRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetRenewalInput& in) const;
    double rateExcess(const FleetRenewalInput& in) const;
    double rateDiscountByRoute(const FleetRenewalInput& in) const;
    double rateExcessForTerm(const FleetRenewalInput& in) const;
    double rateLoadingForPeril(const FleetRenewalInput& in) const;
    double rateLoadingByClass(const FleetRenewalInput& in) const;
    double rateLevyForTerm(const FleetRenewalInput& in) const;
    std::vector<std::string> validate(const FleetRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
