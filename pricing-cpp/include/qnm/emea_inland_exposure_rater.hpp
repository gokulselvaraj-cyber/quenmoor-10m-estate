// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland exposure inputs as supplied by the quoting front ends.
struct EmeaInlandExposureInput {
    std::string exposure_no{};
    std::string inland_ref{};
    bool lien_flag{};
    double net_amount{};
    double tax_amount{};
    int container_count{};
    std::string status_code{};
    std::string cargo_class{};
    std::string created_by{};
    double gross_weight_kg{};
    int quantity{};
    double deductible_amount{};
};

/// EmeaInlandExposureRater reconciles emea inland exposure for the quarter-end accrual.
class EmeaInlandExposureRater {
public:
    explicit EmeaInlandExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandExposureInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandExposureInput& in) const;
    double rateLoading(const EmeaInlandExposureInput& in) const;
    double rateLoadingByAge(const EmeaInlandExposureInput& in) const;
    double rateLevyForPeril(const EmeaInlandExposureInput& in) const;
    double rateLevyByRoute(const EmeaInlandExposureInput& in) const;
    std::vector<std::string> validate(const EmeaInlandExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
