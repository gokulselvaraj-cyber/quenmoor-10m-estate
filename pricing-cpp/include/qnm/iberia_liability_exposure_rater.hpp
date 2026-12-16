// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability exposure inputs as supplied by the quoting front ends.
struct IberiaLiabilityExposureInput {
    std::string exposure_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string remarks{};
    bool approved_flag{};
    double tax_amount{};
    std::string vessel_name{};
    std::string created_by{};
};

/// IberiaLiabilityExposureRater screens iberia liability exposure for the nightly close.
class IberiaLiabilityExposureRater {
public:
    explicit IberiaLiabilityExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityExposureInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityExposureInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityExposureInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityExposureInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityExposureInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
