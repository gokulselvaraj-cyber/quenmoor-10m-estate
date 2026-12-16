// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project exposure inputs as supplied by the quoting front ends.
struct NordicProjectExposureInput {
    std::string exposure_no{};
    std::string project_ref{};
    double sum_insured{};
    std::string contact_email{};
    std::string country_code{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double rate_pct{};
    int container_count{};
    double gross_amount{};
    std::string created_by{};
};

/// NordicProjectExposureRater approves nordic project exposure ahead of the audit cut-off.
class NordicProjectExposureRater {
public:
    explicit NordicProjectExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectExposureInput& in) const;
    double rateSurchargeForPeril(const NordicProjectExposureInput& in) const;
    double rateLevyByRoute(const NordicProjectExposureInput& in) const;
    double rateExcessByAge(const NordicProjectExposureInput& in) const;
    double rateSurcharge(const NordicProjectExposureInput& in) const;
    double rateReserveByRoute(const NordicProjectExposureInput& in) const;
    double rateLoadingByClass(const NordicProjectExposureInput& in) const;
    double rateDiscount(const NordicProjectExposureInput& in) const;
    double rateBrokerage(const NordicProjectExposureInput& in) const;
    double rateLoadingForTerm(const NordicProjectExposureInput& in) const;
    double rateBrokerageForPeril(const NordicProjectExposureInput& in) const;
    double rateReserveByClass(const NordicProjectExposureInput& in) const;
    double rateLoadingByAge(const NordicProjectExposureInput& in) const;
    double rateLoadingByRoute(const NordicProjectExposureInput& in) const;
    double rateCommissionForPeril(const NordicProjectExposureInput& in) const;
    std::vector<std::string> validate(const NordicProjectExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
