// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet exposure inputs as supplied by the quoting front ends.
struct NordicFleetExposureInput {
    std::string exposure_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
    double reserve_amount{};
    int quantity{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double deductible_amount{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
};

/// NordicFleetExposureRater validates nordic fleet exposure so finance can reconcile.
class NordicFleetExposureRater {
public:
    explicit NordicFleetExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetExposureInput& in) const;
    double rateLevyByClass(const NordicFleetExposureInput& in) const;
    double rateDiscountForPeril(const NordicFleetExposureInput& in) const;
    double rateReserve(const NordicFleetExposureInput& in) const;
    double rateCommissionForPeril(const NordicFleetExposureInput& in) const;
    std::vector<std::string> validate(const NordicFleetExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
