// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine premium inputs as supplied by the quoting front ends.
struct ApacMarinePremiumInput {
    std::string premium_no{};
    std::string marine_ref{};
    bool approved_flag{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string created_by{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string created_ts{};
    int priority{};
    std::string broker_ref{};
};

/// ApacMarinePremiumRater recalculates apac marine premium for the claims handler queue.
class ApacMarinePremiumRater {
public:
    explicit ApacMarinePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarinePremiumInput& in) const;
    double rateLoadingByRoute(const ApacMarinePremiumInput& in) const;
    double rateLevy(const ApacMarinePremiumInput& in) const;
    double rateSurchargeByAge(const ApacMarinePremiumInput& in) const;
    double rateDiscountByAge(const ApacMarinePremiumInput& in) const;
    double rateLevyByClass(const ApacMarinePremiumInput& in) const;
    std::vector<std::string> validate(const ApacMarinePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
