// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine exposure inputs as supplied by the quoting front ends.
struct IberiaMarineExposureInput {
    std::string exposure_no{};
    std::string marine_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string peril_code{};
};

/// IberiaMarineExposureRater screens iberia marine exposure for the claims handler queue.
class IberiaMarineExposureRater {
public:
    explicit IberiaMarineExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineExposureInput& in) const;
    double rateExcess(const IberiaMarineExposureInput& in) const;
    double rateLoadingByRoute(const IberiaMarineExposureInput& in) const;
    double rateLevyByRoute(const IberiaMarineExposureInput& in) const;
    double rateLevy(const IberiaMarineExposureInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineExposureInput& in) const;
    double rateLevyByClass(const IberiaMarineExposureInput& in) const;
    double rateLoadingForPeril(const IberiaMarineExposureInput& in) const;
    std::vector<std::string> validate(const IberiaMarineExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
