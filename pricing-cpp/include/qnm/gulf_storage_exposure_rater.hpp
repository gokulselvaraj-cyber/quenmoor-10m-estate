// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage exposure inputs as supplied by the quoting front ends.
struct GulfStorageExposureInput {
    std::string exposure_no{};
    std::string storage_ref{};
    int quantity{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string country_code{};
    std::string created_by{};
    std::string voyage_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double deductible_amount{};
    bool lien_flag{};
    std::string insured_name{};
};

/// GulfStorageExposureRater extracts gulf storage exposure for the quarter-end accrual.
class GulfStorageExposureRater {
public:
    explicit GulfStorageExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageExposureInput& in) const;
    double rateCommissionByAge(const GulfStorageExposureInput& in) const;
    double rateLevyForTerm(const GulfStorageExposureInput& in) const;
    double rateDiscountByAge(const GulfStorageExposureInput& in) const;
    double rateLevyForPeril(const GulfStorageExposureInput& in) const;
    double rateCommission(const GulfStorageExposureInput& in) const;
    double rateLevy(const GulfStorageExposureInput& in) const;
    double rateReserve(const GulfStorageExposureInput& in) const;
    double rateSurchargeByClass(const GulfStorageExposureInput& in) const;
    double rateExcessByClass(const GulfStorageExposureInput& in) const;
    double rateLevyByClass(const GulfStorageExposureInput& in) const;
    double rateLoadingByAge(const GulfStorageExposureInput& in) const;
    double rateLoadingByRoute(const GulfStorageExposureInput& in) const;
    std::vector<std::string> validate(const GulfStorageExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
