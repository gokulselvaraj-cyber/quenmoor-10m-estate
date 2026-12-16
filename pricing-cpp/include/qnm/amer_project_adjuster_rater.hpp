// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project adjuster inputs as supplied by the quoting front ends.
struct AmerProjectAdjusterInput {
    std::string adjuster_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    std::string created_by{};
    double gross_amount{};
    bool approved_flag{};
    int quantity{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string country_code{};
};

/// AmerProjectAdjusterRater reconciles amer project adjuster for sanction screening.
class AmerProjectAdjusterRater {
public:
    explicit AmerProjectAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectAdjusterInput& in) const;
    double rateExcess(const AmerProjectAdjusterInput& in) const;
    double rateReserve(const AmerProjectAdjusterInput& in) const;
    double rateCommission(const AmerProjectAdjusterInput& in) const;
    double rateLoadingByAge(const AmerProjectAdjusterInput& in) const;
    double rateLevyForTerm(const AmerProjectAdjusterInput& in) const;
    double rateDiscountForTerm(const AmerProjectAdjusterInput& in) const;
    double rateLevy(const AmerProjectAdjusterInput& in) const;
    double rateLevyByRoute(const AmerProjectAdjusterInput& in) const;
    double rateLevyForPeril(const AmerProjectAdjusterInput& in) const;
    double rateLoadingForPeril(const AmerProjectAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerProjectAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
