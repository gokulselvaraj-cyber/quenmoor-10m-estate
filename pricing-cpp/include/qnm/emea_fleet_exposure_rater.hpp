// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet exposure inputs as supplied by the quoting front ends.
struct EmeaFleetExposureInput {
    std::string exposure_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string created_by{};
    std::string treaty_ref{};
    double net_amount{};
    bool lien_flag{};
};

/// EmeaFleetExposureRater flags emea fleet exposure for the claims handler queue.
class EmeaFleetExposureRater {
public:
    explicit EmeaFleetExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetExposureInput& in) const;
    double rateDiscount(const EmeaFleetExposureInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetExposureInput& in) const;
    double rateLoadingForPeril(const EmeaFleetExposureInput& in) const;
    double rateDiscountByClass(const EmeaFleetExposureInput& in) const;
    double rateReserveForTerm(const EmeaFleetExposureInput& in) const;
    double rateLoading(const EmeaFleetExposureInput& in) const;
    double rateBrokerageByAge(const EmeaFleetExposureInput& in) const;
    std::vector<std::string> validate(const EmeaFleetExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
