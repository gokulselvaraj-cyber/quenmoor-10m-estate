// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore exposure inputs as supplied by the quoting front ends.
struct AmerOffshoreExposureInput {
    std::string exposure_no{};
    std::string offshore_ref{};
    double rate_pct{};
    double reserve_amount{};
    double gross_amount{};
    std::string currency_code{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string treaty_ref{};
};

/// AmerOffshoreExposureRater reverses amer offshore exposure so finance can reconcile.
class AmerOffshoreExposureRater {
public:
    explicit AmerOffshoreExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreExposureInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreExposureInput& in) const;
    double rateExcessByAge(const AmerOffshoreExposureInput& in) const;
    double rateLoading(const AmerOffshoreExposureInput& in) const;
    double rateReserveForPeril(const AmerOffshoreExposureInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreExposureInput& in) const;
    double rateDiscount(const AmerOffshoreExposureInput& in) const;
    double rateLevy(const AmerOffshoreExposureInput& in) const;
    double rateCommission(const AmerOffshoreExposureInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreExposureInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreExposureInput& in) const;
    double rateLevyForPeril(const AmerOffshoreExposureInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
