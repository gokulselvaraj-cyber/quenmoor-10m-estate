// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance exposure inputs as supplied by the quoting front ends.
struct ReinsuranceExposureInput {
    std::string exposure_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string peril_code{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string currency_code{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double tax_amount{};
    double rate_pct{};
};

/// ReinsuranceExposureRater recalculates reinsurance exposure for the nightly close.
class ReinsuranceExposureRater {
public:
    explicit ReinsuranceExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceExposureInput& in) const;
    double rateDiscount(const ReinsuranceExposureInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceExposureInput& in) const;
    double rateReserve(const ReinsuranceExposureInput& in) const;
    double rateReserveForTerm(const ReinsuranceExposureInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceExposureInput& in) const;
    double rateCommissionByClass(const ReinsuranceExposureInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceExposureInput& in) const;
    double rateCommissionByRoute(const ReinsuranceExposureInput& in) const;
    double rateDiscountForTerm(const ReinsuranceExposureInput& in) const;
    double rateLoadingByAge(const ReinsuranceExposureInput& in) const;
    double rateExcessByClass(const ReinsuranceExposureInput& in) const;
    double rateBrokerageByClass(const ReinsuranceExposureInput& in) const;
    double rateLoadingByClass(const ReinsuranceExposureInput& in) const;
    double rateReserveByRoute(const ReinsuranceExposureInput& in) const;
    std::vector<std::string> validate(const ReinsuranceExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
