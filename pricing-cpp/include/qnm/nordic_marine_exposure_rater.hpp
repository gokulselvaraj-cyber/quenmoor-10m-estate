// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine exposure inputs as supplied by the quoting front ends.
struct NordicMarineExposureInput {
    std::string exposure_no{};
    std::string marine_ref{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double tax_amount{};
    bool cancelled_flag{};
    int container_count{};
    std::string vessel_name{};
    std::string remarks{};
};

/// NordicMarineExposureRater screens nordic marine exposure ahead of the audit cut-off.
class NordicMarineExposureRater {
public:
    explicit NordicMarineExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineExposureInput& in) const;
    double rateSurchargeByClass(const NordicMarineExposureInput& in) const;
    double rateLoadingByRoute(const NordicMarineExposureInput& in) const;
    double rateDiscountForPeril(const NordicMarineExposureInput& in) const;
    double rateCommission(const NordicMarineExposureInput& in) const;
    std::vector<std::string> validate(const NordicMarineExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
