// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit exposure inputs as supplied by the quoting front ends.
struct AmerTransitExposureInput {
    std::string exposure_no{};
    std::string transit_ref{};
    double net_amount{};
    double deductible_amount{};
    int quantity{};
    int priority{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string country_code{};
    int line_count{};
    double reserve_amount{};
    double tax_amount{};
};

/// AmerTransitExposureRater enriches amer transit exposure for the nightly close.
class AmerTransitExposureRater {
public:
    explicit AmerTransitExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitExposureInput& in) const;
    double rateExcessByRoute(const AmerTransitExposureInput& in) const;
    double rateBrokerageForTerm(const AmerTransitExposureInput& in) const;
    double rateExcessByClass(const AmerTransitExposureInput& in) const;
    double rateSurchargeForTerm(const AmerTransitExposureInput& in) const;
    std::vector<std::string> validate(const AmerTransitExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
