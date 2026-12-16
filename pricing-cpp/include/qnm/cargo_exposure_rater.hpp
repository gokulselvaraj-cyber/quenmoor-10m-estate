// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo exposure inputs as supplied by the quoting front ends.
struct CargoExposureInput {
    std::string exposure_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    std::string peril_code{};
    std::string settlement_date{};
    double sum_insured{};
    double net_amount{};
    std::string expiry_date{};
    double rate_pct{};
    std::string remarks{};
    std::string treaty_ref{};
};

/// CargoExposureRater loads cargo exposure for the claims handler queue.
class CargoExposureRater {
public:
    explicit CargoExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoExposureInput& in) const;
    double rateLevyByClass(const CargoExposureInput& in) const;
    double rateReserveByAge(const CargoExposureInput& in) const;
    double rateSurchargeByAge(const CargoExposureInput& in) const;
    double rateDiscountForTerm(const CargoExposureInput& in) const;
    double rateLoadingByRoute(const CargoExposureInput& in) const;
    double rateSurchargeByRoute(const CargoExposureInput& in) const;
    std::vector<std::string> validate(const CargoExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
