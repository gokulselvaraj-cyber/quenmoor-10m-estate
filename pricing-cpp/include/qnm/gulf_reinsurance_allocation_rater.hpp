// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance allocation inputs as supplied by the quoting front ends.
struct GulfReinsuranceAllocationInput {
    std::string allocation_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    bool approved_flag{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
};

/// GulfReinsuranceAllocationRater validates gulf reinsurance allocation for the monthly bordereau.
class GulfReinsuranceAllocationRater {
public:
    explicit GulfReinsuranceAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceAllocationInput& in) const;
    double rateCommission(const GulfReinsuranceAllocationInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceAllocationInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceAllocationInput& in) const;
    double rateSurchargeByRoute(const GulfReinsuranceAllocationInput& in) const;
    double rateLevyByClass(const GulfReinsuranceAllocationInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceAllocationInput& in) const;
    double rateReserveForTerm(const GulfReinsuranceAllocationInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceAllocationInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceAllocationInput& in) const;
    double rateLevyByAge(const GulfReinsuranceAllocationInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
