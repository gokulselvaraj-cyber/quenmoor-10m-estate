// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project exposure inputs as supplied by the quoting front ends.
struct GulfProjectExposureInput {
    std::string exposure_no{};
    std::string project_ref{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    int quantity{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string insured_name{};
    double tax_amount{};
    double net_amount{};
};

/// GulfProjectExposureRater allocates gulf project exposure for the claims handler queue.
class GulfProjectExposureRater {
public:
    explicit GulfProjectExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectExposureInput& in) const;
    double rateDiscountByAge(const GulfProjectExposureInput& in) const;
    double rateLoadingByClass(const GulfProjectExposureInput& in) const;
    double rateBrokerageByAge(const GulfProjectExposureInput& in) const;
    double rateBrokerageForTerm(const GulfProjectExposureInput& in) const;
    double rateSurchargeByRoute(const GulfProjectExposureInput& in) const;
    double rateExcessByRoute(const GulfProjectExposureInput& in) const;
    std::vector<std::string> validate(const GulfProjectExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
