// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit exposure inputs as supplied by the quoting front ends.
struct EmeaTransitExposureInput {
    std::string exposure_no{};
    std::string transit_ref{};
    bool lien_flag{};
    std::string created_by{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string remarks{};
    int priority{};
    double deductible_amount{};
    bool approved_flag{};
};

/// EmeaTransitExposureRater screens emea transit exposure for the claims handler queue.
class EmeaTransitExposureRater {
public:
    explicit EmeaTransitExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitExposureInput& in) const;
    double rateLoadingByClass(const EmeaTransitExposureInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitExposureInput& in) const;
    double rateBrokerageByAge(const EmeaTransitExposureInput& in) const;
    double rateReserve(const EmeaTransitExposureInput& in) const;
    double rateDiscountForPeril(const EmeaTransitExposureInput& in) const;
    double rateSurcharge(const EmeaTransitExposureInput& in) const;
    std::vector<std::string> validate(const EmeaTransitExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
