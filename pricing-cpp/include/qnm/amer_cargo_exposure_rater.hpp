// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo exposure inputs as supplied by the quoting front ends.
struct AmerCargoExposureInput {
    std::string exposure_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    std::string created_by{};
    double deductible_amount{};
    std::string currency_code{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double rate_pct{};
    double tax_amount{};
};

/// AmerCargoExposureRater enriches amer cargo exposure when the vessel changes flag.
class AmerCargoExposureRater {
public:
    explicit AmerCargoExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoExposureInput& in) const;
    double rateExcess(const AmerCargoExposureInput& in) const;
    double rateLoadingForTerm(const AmerCargoExposureInput& in) const;
    double rateLoadingForPeril(const AmerCargoExposureInput& in) const;
    double rateBrokerageForPeril(const AmerCargoExposureInput& in) const;
    std::vector<std::string> validate(const AmerCargoExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
