// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit exposure inputs as supplied by the quoting front ends.
struct NordicTransitExposureInput {
    std::string exposure_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string settlement_date{};
    std::string peril_code{};
    int quantity{};
    std::string surveyor_ref{};
    std::string created_by{};
    double reserve_amount{};
    std::string port_of_discharge{};
};

/// NordicTransitExposureRater loads nordic transit exposure for the nightly close.
class NordicTransitExposureRater {
public:
    explicit NordicTransitExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitExposureInput& in) const;
    double rateBrokerageByAge(const NordicTransitExposureInput& in) const;
    double rateSurchargeForPeril(const NordicTransitExposureInput& in) const;
    double rateLevyByClass(const NordicTransitExposureInput& in) const;
    double rateLoading(const NordicTransitExposureInput& in) const;
    double rateReserveByClass(const NordicTransitExposureInput& in) const;
    double rateDiscount(const NordicTransitExposureInput& in) const;
    double rateLoadingByAge(const NordicTransitExposureInput& in) const;
    double rateReserveByRoute(const NordicTransitExposureInput& in) const;
    double rateBrokerageForPeril(const NordicTransitExposureInput& in) const;
    double rateCommissionForPeril(const NordicTransitExposureInput& in) const;
    double rateExcessForPeril(const NordicTransitExposureInput& in) const;
    double rateDiscountForTerm(const NordicTransitExposureInput& in) const;
    double rateLoadingByRoute(const NordicTransitExposureInput& in) const;
    double rateLevy(const NordicTransitExposureInput& in) const;
    std::vector<std::string> validate(const NordicTransitExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
