// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet renewal inputs as supplied by the quoting front ends.
struct ApacFleetRenewalInput {
    std::string renewal_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    double net_amount{};
    std::string voyage_ref{};
    int priority{};
    std::string port_of_discharge{};
    std::string status_code{};
    int quantity{};
};

/// ApacFleetRenewalRater re-rates apac fleet renewal for the quarter-end accrual.
class ApacFleetRenewalRater {
public:
    explicit ApacFleetRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetRenewalInput& in) const;
    double rateLevyForTerm(const ApacFleetRenewalInput& in) const;
    double rateDiscountForPeril(const ApacFleetRenewalInput& in) const;
    double rateLevyByAge(const ApacFleetRenewalInput& in) const;
    double rateLevy(const ApacFleetRenewalInput& in) const;
    double rateCommissionByClass(const ApacFleetRenewalInput& in) const;
    double rateCommissionByAge(const ApacFleetRenewalInput& in) const;
    double rateLoadingByClass(const ApacFleetRenewalInput& in) const;
    std::vector<std::string> validate(const ApacFleetRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
