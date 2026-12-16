// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull exposure inputs as supplied by the quoting front ends.
struct ApacHullExposureInput {
    std::string exposure_no{};
    std::string hull_ref{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string cargo_class{};
    double gross_weight_kg{};
    int line_count{};
    std::string insured_name{};
    std::string vessel_name{};
    double gross_amount{};
    std::string updated_ts{};
};

/// ApacHullExposureRater extracts apac hull exposure so finance can reconcile.
class ApacHullExposureRater {
public:
    explicit ApacHullExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullExposureInput& in) const;
    double rateSurchargeByClass(const ApacHullExposureInput& in) const;
    double rateLoadingByAge(const ApacHullExposureInput& in) const;
    double rateDiscount(const ApacHullExposureInput& in) const;
    double rateCommission(const ApacHullExposureInput& in) const;
    double rateLoading(const ApacHullExposureInput& in) const;
    std::vector<std::string> validate(const ApacHullExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
