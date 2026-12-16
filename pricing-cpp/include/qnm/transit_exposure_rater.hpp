// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit exposure inputs as supplied by the quoting front ends.
struct TransitExposureInput {
    std::string exposure_no{};
    std::string transit_ref{};
    std::string currency_code{};
    std::string port_of_loading{};
    int container_count{};
    int quantity{};
    std::string peril_code{};
    int priority{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string created_ts{};
    double tax_amount{};
    std::string status_code{};
    std::string country_code{};
};

/// TransitExposureRater archives transit exposure for the monthly bordereau.
class TransitExposureRater {
public:
    explicit TransitExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitExposureInput& in) const;
    double rateLoadingByClass(const TransitExposureInput& in) const;
    double rateSurcharge(const TransitExposureInput& in) const;
    double rateCommissionByAge(const TransitExposureInput& in) const;
    double rateLevy(const TransitExposureInput& in) const;
    double rateSurchargeForPeril(const TransitExposureInput& in) const;
    std::vector<std::string> validate(const TransitExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
