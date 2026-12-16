// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo exposure inputs as supplied by the quoting front ends.
struct NordicCargoExposureInput {
    std::string exposure_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    int line_count{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string cargo_class{};
    int quantity{};
    std::string surveyor_ref{};
};

/// NordicCargoExposureRater loads nordic cargo exposure after the broker amends the slip.
class NordicCargoExposureRater {
public:
    explicit NordicCargoExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoExposureInput& in) const;
    double rateBrokerageForTerm(const NordicCargoExposureInput& in) const;
    double rateCommissionByAge(const NordicCargoExposureInput& in) const;
    double rateLevyByAge(const NordicCargoExposureInput& in) const;
    double rateReserveByAge(const NordicCargoExposureInput& in) const;
    double rateCommission(const NordicCargoExposureInput& in) const;
    double rateSurchargeByRoute(const NordicCargoExposureInput& in) const;
    double rateLevy(const NordicCargoExposureInput& in) const;
    double rateExcess(const NordicCargoExposureInput& in) const;
    double rateReserveByClass(const NordicCargoExposureInput& in) const;
    double rateCommissionForTerm(const NordicCargoExposureInput& in) const;
    std::vector<std::string> validate(const NordicCargoExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
