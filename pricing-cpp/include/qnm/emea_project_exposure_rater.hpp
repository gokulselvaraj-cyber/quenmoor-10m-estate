// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project exposure inputs as supplied by the quoting front ends.
struct EmeaProjectExposureInput {
    std::string exposure_no{};
    std::string project_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string country_code{};
    std::string settlement_date{};
    std::string status_code{};
    int container_count{};
    bool lien_flag{};
    std::string expiry_date{};
    double gross_amount{};
};

/// EmeaProjectExposureRater recalculates emea project exposure for the nightly close.
class EmeaProjectExposureRater {
public:
    explicit EmeaProjectExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectExposureInput& in) const;
    double rateCommissionByAge(const EmeaProjectExposureInput& in) const;
    double rateReserveByClass(const EmeaProjectExposureInput& in) const;
    double rateLoadingByRoute(const EmeaProjectExposureInput& in) const;
    double rateLoading(const EmeaProjectExposureInput& in) const;
    double rateReserveByRoute(const EmeaProjectExposureInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectExposureInput& in) const;
    double rateExcessForTerm(const EmeaProjectExposureInput& in) const;
    double rateExcessForPeril(const EmeaProjectExposureInput& in) const;
    double rateDiscountForPeril(const EmeaProjectExposureInput& in) const;
    double rateCommissionByClass(const EmeaProjectExposureInput& in) const;
    double rateLoadingByClass(const EmeaProjectExposureInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectExposureInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectExposureInput& in) const;
    std::vector<std::string> validate(const EmeaProjectExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
