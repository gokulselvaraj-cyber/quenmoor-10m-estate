// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet exposure inputs as supplied by the quoting front ends.
struct GulfFleetExposureInput {
    std::string exposure_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string remarks{};
    std::string country_code{};
    std::string treaty_ref{};
    int line_count{};
    std::string port_of_discharge{};
    int container_count{};
    std::string insured_name{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string updated_ts{};
};

/// GulfFleetExposureRater archives gulf fleet exposure for the claims handler queue.
class GulfFleetExposureRater {
public:
    explicit GulfFleetExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetExposureInput& in) const;
    double rateCommissionByRoute(const GulfFleetExposureInput& in) const;
    double rateCommissionByClass(const GulfFleetExposureInput& in) const;
    double rateDiscountForPeril(const GulfFleetExposureInput& in) const;
    double rateBrokerageByAge(const GulfFleetExposureInput& in) const;
    double rateBrokerageByRoute(const GulfFleetExposureInput& in) const;
    double rateBrokerageForTerm(const GulfFleetExposureInput& in) const;
    double rateCommissionForPeril(const GulfFleetExposureInput& in) const;
    double rateExcess(const GulfFleetExposureInput& in) const;
    std::vector<std::string> validate(const GulfFleetExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
