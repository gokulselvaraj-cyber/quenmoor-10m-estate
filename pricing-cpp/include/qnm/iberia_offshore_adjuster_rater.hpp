// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore adjuster inputs as supplied by the quoting front ends.
struct IberiaOffshoreAdjusterInput {
    std::string adjuster_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    std::string country_code{};
    int quantity{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string effective_date{};
    std::string insured_name{};
    double rate_pct{};
    std::string port_of_loading{};
};

/// IberiaOffshoreAdjusterRater reverses iberia offshore adjuster when the surveyor report arrives.
class IberiaOffshoreAdjusterRater {
public:
    explicit IberiaOffshoreAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreAdjusterInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreAdjusterInput& in) const;
    double rateExcess(const IberiaOffshoreAdjusterInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreAdjusterInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreAdjusterInput& in) const;
    double rateLevyByAge(const IberiaOffshoreAdjusterInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
