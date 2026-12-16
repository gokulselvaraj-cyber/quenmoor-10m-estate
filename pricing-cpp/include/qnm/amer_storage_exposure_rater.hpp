// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage exposure inputs as supplied by the quoting front ends.
struct AmerStorageExposureInput {
    std::string exposure_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    double sum_insured{};
    std::string created_ts{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string contact_email{};
    int quantity{};
    std::string currency_code{};
    bool approved_flag{};
    double rate_pct{};
    double net_amount{};
};

/// AmerStorageExposureRater reconciles amer storage exposure so finance can reconcile.
class AmerStorageExposureRater {
public:
    explicit AmerStorageExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageExposureInput& in) const;
    double rateCommissionByRoute(const AmerStorageExposureInput& in) const;
    double rateLevyForPeril(const AmerStorageExposureInput& in) const;
    double rateDiscount(const AmerStorageExposureInput& in) const;
    double rateBrokerage(const AmerStorageExposureInput& in) const;
    double rateReserveByClass(const AmerStorageExposureInput& in) const;
    double rateReserveForTerm(const AmerStorageExposureInput& in) const;
    double rateExcessByClass(const AmerStorageExposureInput& in) const;
    double rateSurchargeForTerm(const AmerStorageExposureInput& in) const;
    double rateDiscountForTerm(const AmerStorageExposureInput& in) const;
    std::vector<std::string> validate(const AmerStorageExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
