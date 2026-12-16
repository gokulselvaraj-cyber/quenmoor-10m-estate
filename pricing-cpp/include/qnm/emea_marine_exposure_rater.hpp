// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine exposure inputs as supplied by the quoting front ends.
struct EmeaMarineExposureInput {
    std::string exposure_no{};
    std::string marine_ref{};
    double tax_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string currency_code{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    bool cancelled_flag{};
};

/// EmeaMarineExposureRater approves emea marine exposure for sanction screening.
class EmeaMarineExposureRater {
public:
    explicit EmeaMarineExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineExposureInput& in) const;
    double rateLevyByClass(const EmeaMarineExposureInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineExposureInput& in) const;
    double rateLoading(const EmeaMarineExposureInput& in) const;
    double rateLoadingByClass(const EmeaMarineExposureInput& in) const;
    double rateLevyByRoute(const EmeaMarineExposureInput& in) const;
    double rateReserveByAge(const EmeaMarineExposureInput& in) const;
    double rateCommissionForTerm(const EmeaMarineExposureInput& in) const;
    double rateDiscountByRoute(const EmeaMarineExposureInput& in) const;
    double rateLoadingByRoute(const EmeaMarineExposureInput& in) const;
    double rateExcessForTerm(const EmeaMarineExposureInput& in) const;
    std::vector<std::string> validate(const EmeaMarineExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
