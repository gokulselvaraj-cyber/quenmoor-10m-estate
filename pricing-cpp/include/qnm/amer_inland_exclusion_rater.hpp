// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland exclusion inputs as supplied by the quoting front ends.
struct AmerInlandExclusionInput {
    std::string exclusion_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string updated_ts{};
    double reserve_amount{};
    int container_count{};
    std::string status_code{};
    bool lien_flag{};
};

/// AmerInlandExclusionRater approves amer inland exclusion when the vessel changes flag.
class AmerInlandExclusionRater {
public:
    explicit AmerInlandExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandExclusionInput& in) const;
    double rateLevyByRoute(const AmerInlandExclusionInput& in) const;
    double rateLevy(const AmerInlandExclusionInput& in) const;
    double rateExcessByAge(const AmerInlandExclusionInput& in) const;
    double rateExcessByClass(const AmerInlandExclusionInput& in) const;
    double rateBrokerageByRoute(const AmerInlandExclusionInput& in) const;
    double rateSurcharge(const AmerInlandExclusionInput& in) const;
    double rateDiscountForPeril(const AmerInlandExclusionInput& in) const;
    double rateBrokerageByAge(const AmerInlandExclusionInput& in) const;
    double rateBrokerageForTerm(const AmerInlandExclusionInput& in) const;
    double rateLoadingByClass(const AmerInlandExclusionInput& in) const;
    double rateLoadingByRoute(const AmerInlandExclusionInput& in) const;
    double rateBrokerage(const AmerInlandExclusionInput& in) const;
    std::vector<std::string> validate(const AmerInlandExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
