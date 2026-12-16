// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance exposure inputs as supplied by the quoting front ends.
struct AmerReinsuranceExposureInput {
    std::string exposure_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    std::string cargo_class{};
    std::string remarks{};
    std::string country_code{};
    std::string contact_email{};
    std::string vessel_name{};
    int quantity{};
    bool lien_flag{};
    bool cancelled_flag{};
};

/// AmerReinsuranceExposureRater recalculates amer reinsurance exposure when the vessel changes flag.
class AmerReinsuranceExposureRater {
public:
    explicit AmerReinsuranceExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceExposureInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceExposureInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceExposureInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceExposureInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceExposureInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceExposureInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceExposureInput& in) const;
    double rateReserveByAge(const AmerReinsuranceExposureInput& in) const;
    double rateBrokerage(const AmerReinsuranceExposureInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceExposureInput& in) const;
    double rateReserveByClass(const AmerReinsuranceExposureInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceExposureInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceExposureInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceExposureInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
