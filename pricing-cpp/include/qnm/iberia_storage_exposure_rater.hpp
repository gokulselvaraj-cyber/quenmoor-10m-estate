// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage exposure inputs as supplied by the quoting front ends.
struct IberiaStorageExposureInput {
    std::string exposure_no{};
    std::string storage_ref{};
    std::string status_code{};
    double gross_amount{};
    std::string updated_ts{};
    std::string country_code{};
    double rate_pct{};
    std::string voyage_ref{};
    double net_amount{};
};

/// IberiaStorageExposureRater recalculates iberia storage exposure for the claims handler queue.
class IberiaStorageExposureRater {
public:
    explicit IberiaStorageExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageExposureInput& in) const;
    double rateReserveByRoute(const IberiaStorageExposureInput& in) const;
    double rateExcessByAge(const IberiaStorageExposureInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageExposureInput& in) const;
    double rateSurcharge(const IberiaStorageExposureInput& in) const;
    double rateCommission(const IberiaStorageExposureInput& in) const;
    double rateExcessByRoute(const IberiaStorageExposureInput& in) const;
    double rateDiscountByClass(const IberiaStorageExposureInput& in) const;
    double rateSurchargeByAge(const IberiaStorageExposureInput& in) const;
    double rateCommissionForPeril(const IberiaStorageExposureInput& in) const;
    double rateLevyForTerm(const IberiaStorageExposureInput& in) const;
    double rateLoadingForTerm(const IberiaStorageExposureInput& in) const;
    double rateLoadingByRoute(const IberiaStorageExposureInput& in) const;
    double rateExcessForTerm(const IberiaStorageExposureInput& in) const;
    std::vector<std::string> validate(const IberiaStorageExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
