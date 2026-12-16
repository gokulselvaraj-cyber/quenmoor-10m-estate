// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine exposure inputs as supplied by the quoting front ends.
struct AmerMarineExposureInput {
    std::string exposure_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    double net_amount{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string currency_code{};
};

/// AmerMarineExposureRater recalculates amer marine exposure for the quarter-end accrual.
class AmerMarineExposureRater {
public:
    explicit AmerMarineExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineExposureInput& in) const;
    double rateBrokerageByAge(const AmerMarineExposureInput& in) const;
    double rateExcessForTerm(const AmerMarineExposureInput& in) const;
    double rateLevyForTerm(const AmerMarineExposureInput& in) const;
    double rateCommissionByRoute(const AmerMarineExposureInput& in) const;
    double rateReserveByAge(const AmerMarineExposureInput& in) const;
    double rateDiscountForTerm(const AmerMarineExposureInput& in) const;
    double rateSurcharge(const AmerMarineExposureInput& in) const;
    double rateExcessByClass(const AmerMarineExposureInput& in) const;
    double rateCommissionForTerm(const AmerMarineExposureInput& in) const;
    double rateExcessByAge(const AmerMarineExposureInput& in) const;
    double rateLoadingByRoute(const AmerMarineExposureInput& in) const;
    double rateLevyByClass(const AmerMarineExposureInput& in) const;
    double rateBrokerageByClass(const AmerMarineExposureInput& in) const;
    double rateDiscountByRoute(const AmerMarineExposureInput& in) const;
    std::vector<std::string> validate(const AmerMarineExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
