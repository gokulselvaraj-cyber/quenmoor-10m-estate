// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore exposure inputs as supplied by the quoting front ends.
struct IberiaOffshoreExposureInput {
    std::string exposure_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double net_amount{};
};

/// IberiaOffshoreExposureRater loads iberia offshore exposure for sanction screening.
class IberiaOffshoreExposureRater {
public:
    explicit IberiaOffshoreExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreExposureInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreExposureInput& in) const;
    double rateReserve(const IberiaOffshoreExposureInput& in) const;
    double rateExcess(const IberiaOffshoreExposureInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreExposureInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreExposureInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreExposureInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreExposureInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreExposureInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
