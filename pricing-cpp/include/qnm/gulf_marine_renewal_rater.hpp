// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine renewal inputs as supplied by the quoting front ends.
struct GulfMarineRenewalInput {
    std::string renewal_no{};
    std::string marine_ref{};
    double deductible_amount{};
    int line_count{};
    std::string expiry_date{};
    double sum_insured{};
    std::string status_code{};
    std::string port_of_discharge{};
    double net_amount{};
    int quantity{};
};

/// GulfMarineRenewalRater validates gulf marine renewal after the broker amends the slip.
class GulfMarineRenewalRater {
public:
    explicit GulfMarineRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineRenewalInput& in) const;
    double rateLoadingForTerm(const GulfMarineRenewalInput& in) const;
    double rateReserveByRoute(const GulfMarineRenewalInput& in) const;
    double rateSurchargeForTerm(const GulfMarineRenewalInput& in) const;
    double rateSurchargeByAge(const GulfMarineRenewalInput& in) const;
    std::vector<std::string> validate(const GulfMarineRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
