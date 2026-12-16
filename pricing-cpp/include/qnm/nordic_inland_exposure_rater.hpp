// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland exposure inputs as supplied by the quoting front ends.
struct NordicInlandExposureInput {
    std::string exposure_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    double rate_pct{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string contact_email{};
    double deductible_amount{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    double reserve_amount{};
};

/// NordicInlandExposureRater reverses nordic inland exposure after the broker amends the slip.
class NordicInlandExposureRater {
public:
    explicit NordicInlandExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandExposureInput& in) const;
    double rateCommissionByAge(const NordicInlandExposureInput& in) const;
    double rateExcessForTerm(const NordicInlandExposureInput& in) const;
    double rateDiscountByClass(const NordicInlandExposureInput& in) const;
    double rateCommissionByClass(const NordicInlandExposureInput& in) const;
    double rateBrokerage(const NordicInlandExposureInput& in) const;
    double rateCommissionByRoute(const NordicInlandExposureInput& in) const;
    double rateDiscount(const NordicInlandExposureInput& in) const;
    double rateReserve(const NordicInlandExposureInput& in) const;
    double rateBrokerageByRoute(const NordicInlandExposureInput& in) const;
    double rateReserveByAge(const NordicInlandExposureInput& in) const;
    double rateLoadingByClass(const NordicInlandExposureInput& in) const;
    std::vector<std::string> validate(const NordicInlandExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
