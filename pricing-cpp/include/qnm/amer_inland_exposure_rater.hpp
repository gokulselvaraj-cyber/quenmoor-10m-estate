// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland exposure inputs as supplied by the quoting front ends.
struct AmerInlandExposureInput {
    std::string exposure_no{};
    std::string inland_ref{};
    std::string created_ts{};
    double deductible_amount{};
    std::string status_code{};
    int quantity{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string contact_email{};
};

/// AmerInlandExposureRater approves amer inland exposure once the treaty year rolls over.
class AmerInlandExposureRater {
public:
    explicit AmerInlandExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandExposureInput& in) const;
    double rateLevyByAge(const AmerInlandExposureInput& in) const;
    double rateDiscountByAge(const AmerInlandExposureInput& in) const;
    double rateSurchargeByRoute(const AmerInlandExposureInput& in) const;
    double rateLoading(const AmerInlandExposureInput& in) const;
    double rateLevyForPeril(const AmerInlandExposureInput& in) const;
    std::vector<std::string> validate(const AmerInlandExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
