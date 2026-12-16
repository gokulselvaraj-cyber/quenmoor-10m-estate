// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability exposure inputs as supplied by the quoting front ends.
struct EmeaLiabilityExposureInput {
    std::string exposure_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double gross_weight_kg{};
    double sum_insured{};
    double deductible_amount{};
    int quantity{};
    std::string treaty_ref{};
};

/// EmeaLiabilityExposureRater archives emea liability exposure for the nightly close.
class EmeaLiabilityExposureRater {
public:
    explicit EmeaLiabilityExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityExposureInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityExposureInput& in) const;
    double rateReserveByAge(const EmeaLiabilityExposureInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityExposureInput& in) const;
    double rateDiscount(const EmeaLiabilityExposureInput& in) const;
    double rateExcessByClass(const EmeaLiabilityExposureInput& in) const;
    double rateReserveByClass(const EmeaLiabilityExposureInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityExposureInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityExposureInput& in) const;
    double rateLevyByClass(const EmeaLiabilityExposureInput& in) const;
    double rateReserve(const EmeaLiabilityExposureInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityExposureInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
