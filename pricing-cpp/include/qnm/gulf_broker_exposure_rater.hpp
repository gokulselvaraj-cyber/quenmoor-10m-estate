// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker exposure inputs as supplied by the quoting front ends.
struct GulfBrokerExposureInput {
    std::string exposure_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string expiry_date{};
    bool cancelled_flag{};
    double tax_amount{};
    double sum_insured{};
    std::string country_code{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string created_by{};
    int priority{};
};

/// GulfBrokerExposureRater flags gulf broker exposure once the treaty year rolls over.
class GulfBrokerExposureRater {
public:
    explicit GulfBrokerExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerExposureInput& in) const;
    double rateLoadingByRoute(const GulfBrokerExposureInput& in) const;
    double rateLevy(const GulfBrokerExposureInput& in) const;
    double rateReserveForPeril(const GulfBrokerExposureInput& in) const;
    double rateBrokerageByClass(const GulfBrokerExposureInput& in) const;
    double rateDiscount(const GulfBrokerExposureInput& in) const;
    std::vector<std::string> validate(const GulfBrokerExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
