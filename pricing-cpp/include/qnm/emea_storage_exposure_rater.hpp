// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage exposure inputs as supplied by the quoting front ends.
struct EmeaStorageExposureInput {
    std::string exposure_no{};
    std::string storage_ref{};
    double gross_amount{};
    double rate_pct{};
    int quantity{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string created_by{};
    std::string voyage_ref{};
};

/// EmeaStorageExposureRater loads emea storage exposure for the quarter-end accrual.
class EmeaStorageExposureRater {
public:
    explicit EmeaStorageExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageExposureInput& in) const;
    double rateExcessByRoute(const EmeaStorageExposureInput& in) const;
    double rateSurchargeByRoute(const EmeaStorageExposureInput& in) const;
    double rateDiscountByRoute(const EmeaStorageExposureInput& in) const;
    double rateExcessByClass(const EmeaStorageExposureInput& in) const;
    double rateLoadingForTerm(const EmeaStorageExposureInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageExposureInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageExposureInput& in) const;
    double rateLevyByRoute(const EmeaStorageExposureInput& in) const;
    double rateLoading(const EmeaStorageExposureInput& in) const;
    double rateDiscountForPeril(const EmeaStorageExposureInput& in) const;
    double rateBrokerageByClass(const EmeaStorageExposureInput& in) const;
    std::vector<std::string> validate(const EmeaStorageExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
