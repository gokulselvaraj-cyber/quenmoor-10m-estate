// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance exposure inputs as supplied by the quoting front ends.
struct NordicReinsuranceExposureInput {
    std::string exposure_no{};
    std::string reinsurance_ref{};
    int priority{};
    std::string cargo_class{};
    std::string created_by{};
    std::string expiry_date{};
    int line_count{};
    double sum_insured{};
    std::string country_code{};
};

/// NordicReinsuranceExposureRater loads nordic reinsurance exposure for the nightly close.
class NordicReinsuranceExposureRater {
public:
    explicit NordicReinsuranceExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceExposureInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceExposureInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceExposureInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceExposureInput& in) const;
    double rateExcessByClass(const NordicReinsuranceExposureInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
