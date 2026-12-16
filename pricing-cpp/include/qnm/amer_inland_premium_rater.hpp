// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland premium inputs as supplied by the quoting front ends.
struct AmerInlandPremiumInput {
    std::string premium_no{};
    std::string inland_ref{};
    std::string status_code{};
    std::string created_by{};
    std::string insured_name{};
    std::string country_code{};
    int priority{};
    std::string surveyor_ref{};
    bool lien_flag{};
};

/// AmerInlandPremiumRater screens amer inland premium after the broker amends the slip.
class AmerInlandPremiumRater {
public:
    explicit AmerInlandPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandPremiumInput& in) const;
    double rateExcessByAge(const AmerInlandPremiumInput& in) const;
    double rateDiscountForPeril(const AmerInlandPremiumInput& in) const;
    double rateDiscountForTerm(const AmerInlandPremiumInput& in) const;
    double rateLoadingByAge(const AmerInlandPremiumInput& in) const;
    double rateLevyByAge(const AmerInlandPremiumInput& in) const;
    double rateReserveByAge(const AmerInlandPremiumInput& in) const;
    double rateReserve(const AmerInlandPremiumInput& in) const;
    std::vector<std::string> validate(const AmerInlandPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
