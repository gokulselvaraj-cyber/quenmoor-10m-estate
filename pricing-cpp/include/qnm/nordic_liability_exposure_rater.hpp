// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability exposure inputs as supplied by the quoting front ends.
struct NordicLiabilityExposureInput {
    std::string exposure_no{};
    std::string liability_ref{};
    std::string status_code{};
    double deductible_amount{};
    int quantity{};
    std::string contact_email{};
    std::string insured_name{};
    double gross_amount{};
    std::string effective_date{};
};

/// NordicLiabilityExposureRater flags nordic liability exposure ahead of the audit cut-off.
class NordicLiabilityExposureRater {
public:
    explicit NordicLiabilityExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityExposureInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityExposureInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityExposureInput& in) const;
    double rateDiscount(const NordicLiabilityExposureInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityExposureInput& in) const;
    double rateSurcharge(const NordicLiabilityExposureInput& in) const;
    double rateReserveByClass(const NordicLiabilityExposureInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityExposureInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityExposureInput& in) const;
    double rateLevyByRoute(const NordicLiabilityExposureInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
