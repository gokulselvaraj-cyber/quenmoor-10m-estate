// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo exposure inputs as supplied by the quoting front ends.
struct EmeaCargoExposureInput {
    std::string exposure_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string broker_ref{};
    int quantity{};
    double net_amount{};
    std::string status_code{};
};

/// EmeaCargoExposureRater recalculates emea cargo exposure for the monthly bordereau.
class EmeaCargoExposureRater {
public:
    explicit EmeaCargoExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoExposureInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoExposureInput& in) const;
    double rateLevyByClass(const EmeaCargoExposureInput& in) const;
    double rateLoading(const EmeaCargoExposureInput& in) const;
    double rateReserveForPeril(const EmeaCargoExposureInput& in) const;
    double rateReserveForTerm(const EmeaCargoExposureInput& in) const;
    double rateLoadingForTerm(const EmeaCargoExposureInput& in) const;
    double rateLoadingByRoute(const EmeaCargoExposureInput& in) const;
    double rateReserveByRoute(const EmeaCargoExposureInput& in) const;
    double rateExcessForTerm(const EmeaCargoExposureInput& in) const;
    std::vector<std::string> validate(const EmeaCargoExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
