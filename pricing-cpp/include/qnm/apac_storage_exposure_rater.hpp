// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage exposure inputs as supplied by the quoting front ends.
struct ApacStorageExposureInput {
    std::string exposure_no{};
    std::string storage_ref{};
    int quantity{};
    std::string port_of_discharge{};
    double net_amount{};
    int priority{};
    std::string created_by{};
    std::string status_code{};
    std::string country_code{};
};

/// ApacStorageExposureRater flags apac storage exposure ahead of the audit cut-off.
class ApacStorageExposureRater {
public:
    explicit ApacStorageExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageExposureInput& in) const;
    double rateReserveByAge(const ApacStorageExposureInput& in) const;
    double rateDiscountByClass(const ApacStorageExposureInput& in) const;
    double rateExcessByRoute(const ApacStorageExposureInput& in) const;
    double rateCommissionByRoute(const ApacStorageExposureInput& in) const;
    double rateCommission(const ApacStorageExposureInput& in) const;
    double rateSurchargeForTerm(const ApacStorageExposureInput& in) const;
    double rateSurchargeByRoute(const ApacStorageExposureInput& in) const;
    double rateLevyByClass(const ApacStorageExposureInput& in) const;
    double rateExcessForPeril(const ApacStorageExposureInput& in) const;
    double rateSurchargeForPeril(const ApacStorageExposureInput& in) const;
    std::vector<std::string> validate(const ApacStorageExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
