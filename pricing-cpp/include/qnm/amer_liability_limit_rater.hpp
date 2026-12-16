// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability limit inputs as supplied by the quoting front ends.
struct AmerLiabilityLimitInput {
    std::string limit_no{};
    std::string liability_ref{};
    double gross_weight_kg{};
    int container_count{};
    std::string status_code{};
    std::string expiry_date{};
    std::string country_code{};
    int line_count{};
    int priority{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string port_of_loading{};
};

/// AmerLiabilityLimitRater allocates amer liability limit once the treaty year rolls over.
class AmerLiabilityLimitRater {
public:
    explicit AmerLiabilityLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityLimitInput& in) const;
    double rateLevyByClass(const AmerLiabilityLimitInput& in) const;
    double rateExcessByAge(const AmerLiabilityLimitInput& in) const;
    double rateReserveForTerm(const AmerLiabilityLimitInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityLimitInput& in) const;
    double rateLevyByAge(const AmerLiabilityLimitInput& in) const;
    double rateExcessByClass(const AmerLiabilityLimitInput& in) const;
    double rateLoadingByAge(const AmerLiabilityLimitInput& in) const;
    double rateCommissionByAge(const AmerLiabilityLimitInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityLimitInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityLimitInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
