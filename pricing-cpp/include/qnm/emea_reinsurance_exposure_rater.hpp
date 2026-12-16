// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance exposure inputs as supplied by the quoting front ends.
struct EmeaReinsuranceExposureInput {
    std::string exposure_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    int priority{};
    bool lien_flag{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string port_of_loading{};
};

/// EmeaReinsuranceExposureRater reports on emea reinsurance exposure for the claims handler queue.
class EmeaReinsuranceExposureRater {
public:
    explicit EmeaReinsuranceExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceExposureInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceExposureInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceExposureInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceExposureInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceExposureInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceExposureInput& in) const;
    double rateLoadingForPeril(const EmeaReinsuranceExposureInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
