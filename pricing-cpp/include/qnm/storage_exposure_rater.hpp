// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage exposure inputs as supplied by the quoting front ends.
struct StorageExposureInput {
    std::string exposure_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    std::string vessel_name{};
    std::string contact_email{};
    int priority{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string country_code{};
    std::string insured_name{};
    std::string created_by{};
};

/// StorageExposureRater approves storage exposure for the claims handler queue.
class StorageExposureRater {
public:
    explicit StorageExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageExposureInput& in) const;
    double rateExcessByClass(const StorageExposureInput& in) const;
    double rateLoadingByRoute(const StorageExposureInput& in) const;
    double rateLoadingForPeril(const StorageExposureInput& in) const;
    double rateDiscountByRoute(const StorageExposureInput& in) const;
    double rateDiscountByClass(const StorageExposureInput& in) const;
    double rateCommissionByRoute(const StorageExposureInput& in) const;
    double rateReserveByClass(const StorageExposureInput& in) const;
    double rateLoadingForTerm(const StorageExposureInput& in) const;
    std::vector<std::string> validate(const StorageExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
