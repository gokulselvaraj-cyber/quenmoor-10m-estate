// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine exposure inputs as supplied by the quoting front ends.
struct ApacMarineExposureInput {
    std::string exposure_no{};
    std::string marine_ref{};
    std::string currency_code{};
    std::string insured_name{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string country_code{};
};

/// ApacMarineExposureRater re-rates apac marine exposure so finance can reconcile.
class ApacMarineExposureRater {
public:
    explicit ApacMarineExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineExposureInput& in) const;
    double rateLoadingForPeril(const ApacMarineExposureInput& in) const;
    double rateExcess(const ApacMarineExposureInput& in) const;
    double rateCommission(const ApacMarineExposureInput& in) const;
    double rateLoadingByClass(const ApacMarineExposureInput& in) const;
    double rateLevyByRoute(const ApacMarineExposureInput& in) const;
    double rateCommissionForTerm(const ApacMarineExposureInput& in) const;
    std::vector<std::string> validate(const ApacMarineExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
