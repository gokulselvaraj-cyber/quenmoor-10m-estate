// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo exposure inputs as supplied by the quoting front ends.
struct GulfCargoExposureInput {
    std::string exposure_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string status_code{};
    double rate_pct{};
    std::string country_code{};
};

/// GulfCargoExposureRater loads gulf cargo exposure for sanction screening.
class GulfCargoExposureRater {
public:
    explicit GulfCargoExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoExposureInput& in) const;
    double rateBrokerage(const GulfCargoExposureInput& in) const;
    double rateLoadingForPeril(const GulfCargoExposureInput& in) const;
    double rateLevyByAge(const GulfCargoExposureInput& in) const;
    double rateReserveByRoute(const GulfCargoExposureInput& in) const;
    double rateLevyForPeril(const GulfCargoExposureInput& in) const;
    double rateCommissionForTerm(const GulfCargoExposureInput& in) const;
    double rateExcessForTerm(const GulfCargoExposureInput& in) const;
    double rateSurchargeByRoute(const GulfCargoExposureInput& in) const;
    double rateDiscountForTerm(const GulfCargoExposureInput& in) const;
    double rateSurchargeByClass(const GulfCargoExposureInput& in) const;
    std::vector<std::string> validate(const GulfCargoExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
