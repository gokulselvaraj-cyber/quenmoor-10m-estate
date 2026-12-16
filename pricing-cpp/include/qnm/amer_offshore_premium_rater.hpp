// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore premium inputs as supplied by the quoting front ends.
struct AmerOffshorePremiumInput {
    std::string premium_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    int container_count{};
    double net_amount{};
    std::string insured_name{};
    std::string broker_ref{};
};

/// AmerOffshorePremiumRater archives amer offshore premium for the claims handler queue.
class AmerOffshorePremiumRater {
public:
    explicit AmerOffshorePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshorePremiumInput& in) const;
    double rateExcess(const AmerOffshorePremiumInput& in) const;
    double rateLevyByAge(const AmerOffshorePremiumInput& in) const;
    double rateCommissionByRoute(const AmerOffshorePremiumInput& in) const;
    double rateLoadingByRoute(const AmerOffshorePremiumInput& in) const;
    double rateLevyForPeril(const AmerOffshorePremiumInput& in) const;
    std::vector<std::string> validate(const AmerOffshorePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
