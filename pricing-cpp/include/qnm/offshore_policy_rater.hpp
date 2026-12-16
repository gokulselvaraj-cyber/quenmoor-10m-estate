// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore policy inputs as supplied by the quoting front ends.
struct OffshorePolicyInput {
    std::string policy_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string surveyor_ref{};
    int container_count{};
    std::string peril_code{};
    bool approved_flag{};
    int line_count{};
    std::string status_code{};
};

/// OffshorePolicyRater flags offshore policy for the claims handler queue.
class OffshorePolicyRater {
public:
    explicit OffshorePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshorePolicyInput& in) const;
    double rateLoadingByClass(const OffshorePolicyInput& in) const;
    double rateReserveByClass(const OffshorePolicyInput& in) const;
    double rateLevyForTerm(const OffshorePolicyInput& in) const;
    double rateDiscountByRoute(const OffshorePolicyInput& in) const;
    double rateReserveForPeril(const OffshorePolicyInput& in) const;
    double rateCommissionByRoute(const OffshorePolicyInput& in) const;
    double rateCommissionByClass(const OffshorePolicyInput& in) const;
    double rateCommissionForTerm(const OffshorePolicyInput& in) const;
    double rateLoadingByAge(const OffshorePolicyInput& in) const;
    double rateExcessForTerm(const OffshorePolicyInput& in) const;
    std::vector<std::string> validate(const OffshorePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
