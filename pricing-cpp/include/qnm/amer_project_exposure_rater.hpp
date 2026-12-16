// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project exposure inputs as supplied by the quoting front ends.
struct AmerProjectExposureInput {
    std::string exposure_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string status_code{};
    std::string created_by{};
    double net_amount{};
    std::string vessel_name{};
    std::string peril_code{};
    int priority{};
    bool cancelled_flag{};
};

/// AmerProjectExposureRater approves amer project exposure for sanction screening.
class AmerProjectExposureRater {
public:
    explicit AmerProjectExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectExposureInput& in) const;
    double rateDiscountForPeril(const AmerProjectExposureInput& in) const;
    double rateDiscount(const AmerProjectExposureInput& in) const;
    double rateSurchargeForTerm(const AmerProjectExposureInput& in) const;
    double rateExcessByRoute(const AmerProjectExposureInput& in) const;
    double rateLevyByClass(const AmerProjectExposureInput& in) const;
    double rateLoadingForTerm(const AmerProjectExposureInput& in) const;
    double rateBrokerageByRoute(const AmerProjectExposureInput& in) const;
    std::vector<std::string> validate(const AmerProjectExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
